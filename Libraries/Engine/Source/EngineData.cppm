export module Engine.EngineData;

import Platform.Platform;
import GPUController.GPUController;
import Engine.StateMachine.State;
import Engine.StateMachine.StateMachine;

namespace forge
{
    export struct EngineData
    {
        Platform *mPlatform;
        GPUController *mGPUController;
        StateMachine mStateMachine;
        StateMachine mExecutingStateMachine;
    };
}