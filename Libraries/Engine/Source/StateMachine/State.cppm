export module Engine.StateMachine.State;

import Engine.StateMachine.BaseState;
import Engine.StateMachine.StateMachine;

export namespace forge
{
	export class State : public BaseState
	{
	public:

		State(StateMachine &owningStateMachine) :
		mOwningStateMachine(owningStateMachine)
		{
		}

		StateMachine &mOwningStateMachine;
	};
}