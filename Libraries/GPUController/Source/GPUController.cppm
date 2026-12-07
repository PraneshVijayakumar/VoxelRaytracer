export module GPUController.GPUController;

import std;
import GPUController.GPUBuffer;
import GPUController.GPUShader;
import GPUController.GPUQueue;

namespace forge
{
    export class GPUController
    {
    public:

        virtual ~GPUController() = default;
        virtual GPUBuffer* allocateBuffer(std::size_t size) = 0;
        virtual GPUShader* createShader(const char8_t *shaderSourceAddress) = 0;
        virtual GPUQueue* createQueue() = 0;
        virtual GPUBuffer* getFrameImageBuffer() const = 0;
        virtual void presentFrameImage() = 0;
    };
}