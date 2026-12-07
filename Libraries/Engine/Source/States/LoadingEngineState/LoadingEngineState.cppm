export module Engine.States.LoadingEngineState.LoadingEngineState;

import std;
import Core.Functional.Function;
import Core.MemoryManagement.GeneralMemoryManager;
import Platform.PlatformJob;
import Platform.PlatformJobs;
import Platform.PlatformFiles;
import Engine.EngineData;
import Engine.StateMachine.StateMachine;
import Engine.States.EngineState;
import Engine.States.ExecutingEngineState.RunningEngineState.RunningEngineState;
import Engine.States.ExecutingEngineState.ExecutingEngineState;
import Engine.States.UnloadingEngineState;
import Engine.States.LoadingEngineState.LoadingScreenRenderer;

namespace forge
{
	export class LoadingEngineState : public EngineState
	{
	public:

		LoadingEngineState(StateMachine &stateMachine, EngineData &engineData) :
		EngineState(stateMachine, engineData),
		mTimePassed(0.0f)
		{
			mLoadingScreenRenderer = GeneralMemoryManager::getInstance().createObject<LoadingScreenRenderer>(mEngineData.mPlatform->getPlatformFiles(),
																											 mEngineData.mGPUController,
																				   							 mEngineData.mPlatform->getPlatformWindow()->getResolution());
		}

		~LoadingEngineState() override
		{
			GeneralMemoryManager::getInstance().destroyObject(mLoadingScreenRenderer);
		}

		void enter() override
		{
			mLoadEngineJob = mEngineData.mPlatform->getPlatformJobs()->createJob(Function<void, void*>::create<LoadingEngineState, &LoadingEngineState::loadEngineJob>(this), nullptr);
			mEngineData.mPlatform->getPlatformJobs()->enqueueJob(mLoadEngineJob);
		}

		void exit() override
		{
			mEngineData.mPlatform->getPlatformJobs()->destroyJob(mLoadEngineJob);
		}

		void update(float deltaTime) override
		{
			mEngineData.mPlatform->getPlatformInput()->update();
			mTimePassed += deltaTime;
			mLoadingScreenRenderer->setTimePassed(mTimePassed);
			mLoadingScreenRenderer->render();
			if (mLoadEngineJob->isDone() == true) {
				mOwningStateMachine.queueStateChange<ExecutingEngineState>();
			}
		}

	private:

		void loadEngineJob(void *jobData)
		{
			mEngineData.mExecutingStateMachine.registerState<RunningEngineState>(mEngineData);
		}

		PlatformJob *mLoadEngineJob;
		LoadingScreenRenderer *mLoadingScreenRenderer;
		float mTimePassed;
	};
}