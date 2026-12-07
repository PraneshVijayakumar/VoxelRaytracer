export module Core.Commands.Command;

namespace forge
{
	export class Command
	{
	public:

		virtual ~Command() = default;
		virtual void execute() = 0;
		virtual void undo() = 0;
	};
}