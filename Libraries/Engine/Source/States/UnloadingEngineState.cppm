export module Engine.States.UnloadingEngineState;

import Core.MemoryManagement.GeneralMemoryManager;
import Engine.EngineData;
import Engine.StateMachine.EndState;
import Engine.StateMachine.StateMachine;
import Engine.States.EngineState;

namespace forge
{
	export class UnloadingEngineState : public EngineState
	{
	public:

		UnloadingEngineState(StateMachine &stateMachine, EngineData &engineData) :
		EngineState(stateMachine, engineData)
		{
		}

		void enter() override
		{
			mOwningStateMachine.queueStateChange<EndState>();
		}
	};
}