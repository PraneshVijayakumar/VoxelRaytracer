export module Core.MemoryManagement.ConstexprMemoryUtility;

import std;
import Core.MemoryManagement.GeneralMemoryManager;

export namespace forge
{
	template <typename ObjectType>
	constexpr
	ObjectType* constexprGeneralMemoryAllocateObject()
	{
		if consteval {
			return new ObjectType;
		} else {
			return GeneralMemoryManager::getInstance().allocateObject<ObjectType>();
		}
	}

	template <typename ObjectType>
	constexpr
	void constexprGeneralMemoryDeallocateObject(ObjectType *object)
	{
		if consteval {
			delete object;
		} else {
			GeneralMemoryManager::getInstance().deallocate(object);
		}
	}

	template <typename ElementType>
	constexpr
	ElementType* constexprGeneralMemoryAllocateArray(std::size_t elementCount)
	{
		if consteval {
			return new ElementType[elementCount];
		} else {
			return GeneralMemoryManager::getInstance().allocateArray<ElementType>(elementCount);
		}
	}

	template <typename ObjectType>
	constexpr
	void constexprGeneralMemoryDeallocateArray(ObjectType *array)
	{
		if consteval {
			delete[] array;
		} else {
			GeneralMemoryManager::getInstance().deallocate(array);
		}
	}

    template <typename ObjectType, typename... ParameterTypes>
	constexpr
	ObjectType* constexprGeneralMemoryCreateObject(ParameterTypes&&... parameters)
	{
		if consteval {
			return new ObjectType(std::forward<ParameterTypes>(parameters)...);
		} else {
			return GeneralMemoryManager::getInstance().createObject<ObjectType>(std::forward<ParameterTypes>(parameters)...);
		}
	}

	template <typename ObjectType>
	constexpr
	void constexprGeneralMemoryDestroyObject(ObjectType *object)
	{
		if consteval {
			delete object;
		} else {
			GeneralMemoryManager::getInstance().destroyObject(object);
		}
	}

	template <typename ObjectType, typename... ParameterTypes>
	constexpr
	ObjectType* constexprGeneralMemoryCreateArray(std::size_t elementCount, ParameterTypes&&... parameters)
	{
		if consteval {
			ObjectType *array = new ObjectType[elementCount];
			// TODO: Is there a way to call the right constructor directly here?
			//		 Only the default constructor can be called when arrays are created using the new expression,
			//		 so the creation of a temporary object by calling the right constructor, and then an assignment is needed here for every element
			for (std::size_t elementIndex = 0; elementIndex < elementCount; ++elementIndex) {
				array[elementIndex] = ObjectType(std::forward<ParameterTypes>(parameters)...);
			}
			return array;
		} else {
			return GeneralMemoryManager::getInstance().createArray<ObjectType>(elementCount, std::forward<ParameterTypes>(parameters)...);
		}
	}

	template <typename ObjectType>
	constexpr
	void constexprGeneralMemoryDestroyArray(ObjectType *array)
	{
		if consteval {
			delete[] array;
		} else {
			GeneralMemoryManager::getInstance().destroyArray(array);
		}
	}
}