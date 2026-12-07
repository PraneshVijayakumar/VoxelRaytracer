module;
#include <SDL3/SDL.h>
#include <SDL3/SDL_cpuinfo.h>

export module Platform.PlatformSDL3.PlatformJobsSDL3;

import std;
import Core.Containers.Array;
import Core.Logging;
import Core.Math.CommonMathUtility;
import Core.Functional.Function;
import Core.MemoryManagement.MemoryUtility;
import Core.MemoryManagement.StackMemoryManager;
import Core.MemoryManagement.StackMemoryJanitor;
import Core.MemoryManagement.GeneralMemoryManager;
import Core.String;
import Core.String.StringStackMemoryUtility;
import Platform.PlatformJobs;
import Platform.PlatformSDL3.PlatformJobSDL3;

namespace forge
{
	export class PlatformJobsSDL3 : public PlatformJobs
	{
	public:

		void startup() override
		{
			mMutex = SDL_CreateMutex();
			mCondition = SDL_CreateCondition();
			// TODO: What is a good maximum number of jobs?
			mJobQueue.setElementCount(1000);
			mNextJobIndex = 0;
			mShouldWorkerThreadsExit = false;

			const std::size_t workerThreadCount = max<std::size_t>(this->getRequiredPoolThreadCount(), 1);
			mWorkerThreads.setElementCount(workerThreadCount);
			for (std::size_t workerThreadIndex = 0; workerThreadIndex < mWorkerThreads.getElementCount(); ++workerThreadIndex) {
				mWorkerThreads[workerThreadIndex].mWorkerThreadArgument = GeneralMemoryManager::getInstance().allocateObject<WorkerThreadArgument>();
				new (mWorkerThreads[workerThreadIndex].mWorkerThreadArgument) WorkerThreadArgument(workerThreadIndex + 2, workerThreadCount, this);
				// TODO: Should probably give every worker thread a different name
				mWorkerThreads[workerThreadIndex].mWorkerThread = SDL_CreateThread(workerThread, "WorkerThread", mWorkerThreads[workerThreadIndex].mWorkerThreadArgument);
			}
		}

		void shutdown() override
		{
			SDL_LockMutex(mMutex);
			mShouldWorkerThreadsExit = true;
			SDL_BroadcastCondition(mCondition);
			SDL_UnlockMutex(mMutex);

			for (std::size_t workerThreadIndex = 0; workerThreadIndex < mWorkerThreads.getElementCount(); ++workerThreadIndex) {
				SDL_WaitThread(mWorkerThreads[workerThreadIndex].mWorkerThread, nullptr);
				GeneralMemoryManager::getInstance().deallocate(mWorkerThreads[workerThreadIndex].mWorkerThreadArgument);
			}

			SDL_DestroyMutex(mMutex);
			SDL_DestroyCondition(mCondition);
		}

		PlatformJob* createJob(Function<void, void*> entryPoint, void *argument) override
		{
			PlatformJobSDL3 *platformJobSDL3 = GeneralMemoryManager::getInstance().createObject<PlatformJobSDL3>(entryPoint, argument);
			return platformJobSDL3;
		}

		void destroyJob(PlatformJob *job) override
		{
			GeneralMemoryManager::getInstance().destroyObject(job);
		}

		void enqueueJob(PlatformJob *job) override
		{
			SDL_LockMutex(mMutex);
			if (mNextJobIndex >= mJobQueue.getElementCount()) {
				Logging::logError()(u8"The job queue is full. Cannot enqueue a new job");
				SDL_UnlockMutex(mMutex);
				return;
			}
			job->reset();
			// TODO: Can this dynamic cast be avoided?
			mJobQueue[mNextJobIndex++] = dynamic_cast<PlatformJobSDL3*>(job);
			SDL_SignalCondition(mCondition);
			SDL_UnlockMutex(mMutex);
		}

		void enqueueJobs(const Array<PlatformJob*> &jobs) override
		{
			const StackMemoryJanitor stackMemoryJanitor;
			SDL_LockMutex(mMutex);
			if ((mNextJobIndex + jobs.getElementCount()) > mJobQueue.getElementCount()) {
				Logging::logError()(u8"The job queue is full. Cannot enqueue ", jobs.getElementCount(), u8" new jobs");
				SDL_UnlockMutex(mMutex);
				return;
			}
			for (std::size_t jobIndex = 0; jobIndex < jobs.getElementCount(); ++jobIndex) {
				// TODO: Can this dynamic cast be avoided?
				PlatformJobSDL3 *job = dynamic_cast<PlatformJobSDL3*>(jobs[jobIndex]);
				job->reset();
				mJobQueue[mNextJobIndex++] = job;
			}
			SDL_BroadcastCondition(mCondition);
			SDL_UnlockMutex(mMutex);
		}

		std::size_t getRequiredPoolThreadCount() const override
		{
			return SDL_GetNumLogicalCPUCores();
		}

		std::size_t getPoolThreadCount() const override
		{
			return mWorkerThreads.getElementCount();
		}

	private:

		class WorkerThreadArgument
		{
		public:

			WorkerThreadArgument(std::size_t threadID, std::size_t poolThreadCount, PlatformJobsSDL3 *platformJobsSDL3) :
			mThreadID(threadID),
			mPoolThreadCount(poolThreadCount),
			mPlatformJobsSDL3(platformJobsSDL3)
			{
			}

			const std::size_t mThreadID;
			const std::size_t mPoolThreadCount;
			PlatformJobsSDL3 *const mPlatformJobsSDL3;
		};

		struct WorkerThreadDatum
		{
			SDL_Thread *mWorkerThread;
			WorkerThreadArgument *mWorkerThreadArgument;
		};

		static int workerThread(void *workerThreadData)
		{
			SDL_SetCurrentThreadPriority(SDL_THREAD_PRIORITY_TIME_CRITICAL);
			const WorkerThreadArgument *workerThreadArgument = static_cast<const WorkerThreadArgument*>(workerThreadData);
			PlatformJobsSDL3 *platformJobs = workerThreadArgument->mPlatformJobsSDL3;;

			while (true) {
				SDL_LockMutex(platformJobs->mMutex);
				if (platformJobs->mShouldWorkerThreadsExit == true) {
					SDL_UnlockMutex(platformJobs->mMutex);
					break;
				} else if (platformJobs->mNextJobIndex > 0) {
					PlatformJobSDL3 *job = platformJobs->mJobQueue[0];
					--platformJobs->mNextJobIndex;
					platformJobs->mJobQueue[0] = platformJobs->mJobQueue[platformJobs->mNextJobIndex];
					SDL_UnlockMutex(platformJobs->mMutex);
					job->execute();
					job->signal();
				} else {
					SDL_WaitCondition(platformJobs->mCondition, platformJobs->mMutex);
					SDL_UnlockMutex(platformJobs->mMutex);
				}
			}

			return 0;
		}

		Array<WorkerThreadDatum> mWorkerThreads;
		SDL_Mutex *mMutex;
		SDL_Condition *mCondition;
		Array<PlatformJobSDL3*> mJobQueue;
		std::size_t mNextJobIndex;
		bool mShouldWorkerThreadsExit;
	};
}