export module GPUController.GPUQueue;

import std;
import GPUController.GPUBuffer;
import GPUController.GPUShader;

namespace forge
{
    export class GPUQueue
    {
    public:

        virtual ~GPUQueue() = default;
        virtual bool enqueueBufferRead(GPUBuffer *buffer, std::uint64_t bufferOffset, void *destinationAddress, std::uint64_t size) = 0;
        virtual bool enqueueBufferWrite(const void *sourceAddress, GPUBuffer *buffer, std::uint64_t bufferOffset, std::uint64_t size) = 0;
        virtual void enqueueShaderDispatch(const GPUShader *shaderAddress, unsigned int threadCountX, unsigned int threadCountY, unsigned int threadCountZ) = 0;
        virtual void enqueueBarrier() = 0;
        virtual void execute() = 0;
    };
}