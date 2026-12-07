export module Engine.Engine;

import std;
import Core.Math.CommonMathUtility;
import Core.Math.Vector2Int;
import Core.MemoryManagement.GeneralMemoryManager;
import Platform.Platform;
import Platform.PlatformFactory;
import Platform.PlatformTime;
import Engine.Config.CompileTimeConfig;
import Engine.Profiler.Profiler;
import Engine.EngineData;
import Engine.StateMachine.State;
import Engine.StateMachine.StateMachine;
import Engine.States.LoadingEngineState.LoadingEngineState;
import Engine.States.ExecutingEngineState.ExecutingEngineState;
import Engine.States.UnloadingEngineState;
import GPUController.GPUController;
import GPUController.GPUControllerFactory;

namespace forge
{
    export class Engine
    {
    public:

        Engine()
        {
            mEngineData.mPlatform = PlatformFactory::createPlatformSDL3();
            Profiler::getInstance().startup(mEngineData.mPlatform->getPlatformTime());
            mEngineData.mGPUController = GPUControllerFactory::createOpenCLGPUController(mEngineData.mPlatform->getPlatformWindow(), mEngineData.mPlatform->getPlatformSynchronization());

            mEngineData.mStateMachine.registerState<LoadingEngineState>(mEngineData);
            mEngineData.mStateMachine.registerState<ExecutingEngineState>(mEngineData);
            mEngineData.mStateMachine.registerState<UnloadingEngineState>(mEngineData);
            mEngineData.mStateMachine.queueStateChange<LoadingEngineState>();
        }

        ~Engine()
        {
            GeneralMemoryManager::getInstance().destroyObject(mEngineData.mGPUController);
            Profiler::getInstance().shutdown();
            GeneralMemoryManager::getInstance().destroyObject(mEngineData.mPlatform);
        }

        void run()
        {
            std::uint64_t previousTimePassed = mEngineData.mPlatform->getPlatformTime()->getTimePassed();
            while (!mEngineData.mStateMachine.hasEnded()) {
                const std::uint64_t timePassed = mEngineData.mPlatform->getPlatformTime()->getTimePassed();
                const std::uint64_t deltaTimeInMilliseconds = timePassed - previousTimePassed;
                const float deltaTime = static_cast<float>(deltaTimeInMilliseconds) / 1000.0f;
                const float clampedDeltaTime = min(deltaTime, CompileTimeConfig::maxSimulationDeltaTime);
                mEngineData.mStateMachine.update(clampedDeltaTime);
                previousTimePassed = timePassed;
            }
        }

    private:

        EngineData mEngineData;
    };
}