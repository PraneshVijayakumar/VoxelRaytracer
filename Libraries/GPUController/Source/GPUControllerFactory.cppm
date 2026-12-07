export module GPUController.GPUControllerFactory;

import std;
import Core.MemoryManagement.GeneralMemoryManager;
import GPUController.GPUController;
import GPUController.OpenCLGPUController.OpenCLGPUController;

namespace forge
{
    export class GPUControllerFactory
    {
    public:

        template <typename... ParameterTypes>
        static GPUController* createOpenCLGPUController(ParameterTypes&&... parameters)
        {
            OpenCLGPUController *openCLGPUController = GeneralMemoryManager::getInstance().createObject<OpenCLGPUController>(std::forward<ParameterTypes>(parameters)...);
			return openCLGPUController;
        }
    };
}