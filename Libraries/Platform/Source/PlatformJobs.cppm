export module Platform.PlatformJobs;

import std;
import Core.Containers.Array;
import Core.Functional.Function;
import Platform.PlatformJob;

namespace forge
{
	export class PlatformJobs
	{
	public:

		virtual ~PlatformJobs() = default;
		virtual void startup() = 0;
		virtual void shutdown() = 0;
		virtual std::size_t getRequiredPoolThreadCount() const = 0;
		virtual std::size_t getPoolThreadCount() const = 0;
		virtual PlatformJob* createJob(Function<void, void*> entryPoint, void *argument) = 0;
		virtual void destroyJob(PlatformJob *job) = 0;
		virtual void enqueueJob(PlatformJob *job) = 0;
		virtual void enqueueJobs(const Array<PlatformJob*> &jobs) = 0;
	};
}