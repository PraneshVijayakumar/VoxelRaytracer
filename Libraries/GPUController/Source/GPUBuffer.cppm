export module GPUController.GPUBuffer;

import std;

namespace forge
{
    export class GPUBuffer
    {
    public:

        GPUBuffer(std::size_t size) :
        mSize(size)
        {
        }

        virtual ~GPUBuffer() = default;

        std::size_t getSize() const
        {
            return mSize;
        }

    private:

        std::size_t mSize;
    };
}