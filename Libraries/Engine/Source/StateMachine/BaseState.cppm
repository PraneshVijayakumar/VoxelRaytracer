export module Engine.StateMachine.BaseState;

export namespace forge
{
	export class BaseState
	{
	public:

		virtual ~BaseState() = default;

		virtual void enter()
		{
		}

		virtual void exit()
		{
		}

		virtual void update(float deltaTime)
		{
		}
	};
}