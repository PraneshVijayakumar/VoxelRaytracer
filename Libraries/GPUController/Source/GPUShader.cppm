export module GPUController.GPUShader;

import std;
import Core.Math.Vector2Int;
import Core.Math.Vector3;
import GPUController.GPUBuffer;

namespace forge
{
    export class GPUShader
    {
    public:

        virtual ~GPUShader() = default;
        virtual bool setArgumentBufferAddress(std::size_t index, const GPUBuffer *buffer) = 0;
        virtual bool setArgumentFloat(std::size_t index, float value) = 0;
        virtual bool setArgumentFloat3(std::size_t index, const Vector3 &value) = 0;
        virtual bool setArgumentInt(std::size_t index, std::int32_t value) = 0;
        virtual bool setArgumentUint(std::size_t index, std::uint32_t value) = 0;
        virtual bool setArgumentUint2(std::size_t index, const Vector2Int<std::uint32_t> &value) = 0;

    protected:

        virtual bool setArgumentWithSize(std::size_t argumentIndex, const void *argumentAddress, std::size_t argumentSize) = 0;
    };
}