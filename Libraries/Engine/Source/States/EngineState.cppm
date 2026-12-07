export module Engine.States.EngineState;

import Engine.StateMachine.State;
import Engine.StateMachine.StateMachine;
import Engine.EngineData;

namespace forge
{
	export class EngineState : public State
	{
	public:

		EngineState(StateMachine &stateMachine, EngineData &engineData) :
		State(stateMachine),
		mEngineData(engineData)
		{
		}

	protected:

		EngineData &mEngineData;
	};
}