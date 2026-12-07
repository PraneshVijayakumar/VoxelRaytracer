export module Core.MemoryManagement.StackMemoryManager;

import std;
import Core.Console;
import Core.MemoryManagement.MemoryUtility;

namespace forge
{
	export class StackMemoryManager
	{
	public:

		static StackMemoryManager& getInstance()
		{
			// TODO: Should this be made thread_local instead? Or maybe it's not necessary?
			//		 Each thread will need to be allocated a certain amount of stack memory, and if there are too many threads, too much memory might be needed.
			//		 It is prefereable for the application to require a fixed amount of memory, and for the memory requirement to not increase as the number of available threads increases
			static StackMemoryManager instance;
			return instance;
		}

		void startup(std::size_t memorySize)
		{
			void *memory = std::malloc(memorySize);
			mStartAddress = reinterpret_cast<std::uintptr_t>(memory);
			mEndAddress = mStartAddress + memorySize - 1;
			mNextAvailableAddress = mStartAddress;
		}

		void shutdown()
		{
			std::free(reinterpret_cast<void*>(mStartAddress));
			mStartAddress = reinterpret_cast<std::uintptr_t>(nullptr);
			mEndAddress = reinterpret_cast<std::uintptr_t>(nullptr);
			mNextAvailableAddress = reinterpret_cast<std::uintptr_t>(nullptr);
		}

		void* allocate(std::size_t size, std::size_t alignment)
		{
			const std::uintptr_t alignedAddress = alignAddress<std::uintptr_t>(mNextAvailableAddress, alignment);
			const std::uintptr_t newNextAvailableAddress = alignedAddress + size;
			if (newNextAvailableAddress > mEndAddress + 1) {
				consolePrintString(u8"StackMemoryManager : Could not allocate memory\n");
				return nullptr;
			}

			mNextAvailableAddress = newNextAvailableAddress;
			return reinterpret_cast<void*>(alignedAddress);
		}

		std::size_t getRemainingMemorySize() const
		{
			return mEndAddress - mNextAvailableAddress + 1;
		}

		std::uintptr_t getCurrentMarker()
		{
			return mNextAvailableAddress;
		}

		template <typename ObjectType>
		ObjectType* allocateObject()
		{
			return static_cast<ObjectType*>(this->allocate(sizeof(ObjectType), alignof(ObjectType)));
		}

		template <typename ElementType>
		ElementType* allocateArray(std::size_t elementCount)
		{
			return static_cast<ElementType*>(this->allocate(sizeof(ElementType) * elementCount, alignof(ElementType)));
		}

		void deallocateTo(std::uintptr_t marker)
		{
			mNextAvailableAddress = marker;
		}

	private:

		std::uintptr_t mStartAddress;
		std::uintptr_t mEndAddress;
		std::uintptr_t mNextAvailableAddress;
	};
}