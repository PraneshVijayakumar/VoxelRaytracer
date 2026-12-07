export module Engine.States.ExecutingEngineState.ExecutingEngineState;

import Engine.EngineData;
import Engine.StateMachine.StateMachine;
import Engine.States.EngineState;
import Engine.States.UnloadingEngineState;
import Engine.States.ExecutingEngineState.RunningEngineState.Renderer;
import Engine.States.ExecutingEngineState.RunningEngineState.RunningEngineState;

namespace forge
{
	export class ExecutingEngineState : public EngineState
	{
	public:

		ExecutingEngineState(StateMachine &stateMachine, EngineData &engineData) :
		EngineState(stateMachine, engineData)
		{
		}

		void enter() override
		{
			mEngineData.mExecutingStateMachine.queueStateChange<RunningEngineState>();
		}

		void update(float deltaTime) override
		{
			this->handleInput();
			mEngineData.mExecutingStateMachine.update(deltaTime);
		}

	private:

		void handleInput()
		{
			mEngineData.mPlatform->getPlatformInput()->update();
			if (mEngineData.mPlatform->getPlatformInput()->hasEvent(PlatformInput::EventType::QuitApplication)) {
				mOwningStateMachine.queueStateChange<UnloadingEngineState>();
				return;
			}
		}
	};
}