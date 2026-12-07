export module Platform.PlatformJob;

namespace forge
{
	export class PlatformJob
	{
	public:
	
		virtual ~PlatformJob() = default;
		virtual void wait() = 0;
		virtual bool isDone() = 0;
		virtual void execute() = 0;
		virtual void signal() = 0;
		virtual void reset() = 0;
	};
}