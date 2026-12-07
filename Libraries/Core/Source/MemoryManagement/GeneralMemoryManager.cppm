export module Core.MemoryManagement.GeneralMemoryManager;

import std;

namespace forge
{
	// TODO: This should be implemented using custom heap and pool memory managers
	export class GeneralMemoryManager
	{
	public:

		static GeneralMemoryManager& getInstance()
		{
			static GeneralMemoryManager instance;
			return instance;
		}

		void* allocate(std::size_t elementSize, std::size_t elementCount, std::size_t alignment)
		{
			return ::operator new(elementSize * elementCount);
		}

		void deallocate(const void *memory)
		{
			::operator delete(const_cast<void*>(memory));
		}

		template <typename ObjectType>
		ObjectType* allocateObject()
		{
			return static_cast<ObjectType*>(this->allocate(sizeof(ObjectType), 1, alignof(ObjectType)));
		}

		template <typename ElementType>
		ElementType* allocateArray(std::size_t elementCount)
		{
			return static_cast<ElementType*>(this->allocate(sizeof(ElementType), elementCount, alignof(ElementType)));
		}

		template <typename ObjectType, typename... ParameterTypes>
		ObjectType* createObject(ParameterTypes&&... parameters)
		{
			return new ObjectType(std::forward<ParameterTypes>(parameters)...);
		}

		template <typename ObjectType>
		void destroyObject(ObjectType *object)
		{
			delete object;
		}

		template <typename ElementType, typename... ParameterTypes>
		ElementType* createArray(std::size_t elementCount, ParameterTypes&&... parameters)
		{
			ElementType *array = this->allocateArray<ElementType>(elementCount);
			for (std::size_t i = 0; i < elementCount; ++i) {
				new (array + i) ElementType(std::forward<ParameterTypes>(parameters)...);
			}
			return array;
		}

		template <typename ObjectType>
		void destroyArray(ObjectType *array)
		{
			delete[] array;
		}

	private:

		GeneralMemoryManager() = default;
	};
}