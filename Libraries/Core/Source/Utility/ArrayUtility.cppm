export module Core.Utility.ArrayUtility;

import std;

export namespace forge
{
	namespace ArrayUtility
	{
		template <typename ElementType, typename Predicate>
		constexpr
		bool find(const ElementType *array, Predicate predicate, std::size_t searchStartIndex, std::size_t searchElementCount, std::size_t &elementIndexOut)
		{
			for (std::size_t i = 0; i < searchElementCount; ++i) {
				if (predicate(array[searchStartIndex + i]) == true) {
					elementIndexOut = i;
					return true;
				}
			}

			return false;
		}
		
		template <typename ElementType>
		constexpr
		bool find(const ElementType *array, const ElementType &element, std::size_t searchStartIndex, std::size_t searchElementCount, std::size_t &elementIndexOut)
		{
			auto predicateLambda = [&element] (const ElementType &pElementInArray) { return pElementInArray == element; };
			return find<ElementType, decltype(predicateLambda)>(array, predicateLambda, searchStartIndex, searchElementCount, elementIndexOut);
		}
		
		template <typename ElementType, typename Predicate>
		constexpr
		bool find(const ElementType *array, std::size_t elementCount, Predicate predicate, std::size_t &elementIndexOut)
		{
			return find<ElementType, Predicate>(array, predicate, 0, elementCount, elementIndexOut);
		}
		
		template <typename ElementType>
		constexpr
		bool find(const ElementType *array, std::size_t elementCount, const ElementType &element, std::size_t &elementIndexOut)
		{
			return find<ElementType>(array, element, 0, elementCount, elementIndexOut);
		}
		
		template <typename ElementType, typename Predicate>
		constexpr
		bool has(const ElementType *array, Predicate predicate, std::size_t searchStartIndex, std::size_t searchElementCount)
		{
			std::size_t elementIndex;
			return find<ElementType, Predicate>(array, predicate, searchStartIndex, searchElementCount, elementIndex);
		}
		
		template <typename ElementType>
		constexpr
		bool has(const ElementType *array, const ElementType &element, std::size_t searchStartIndex, std::size_t searchElementCount)
		{
			std::size_t elementIndex;
			return find<ElementType>(array, element, searchStartIndex, searchElementCount, elementIndex);
		}
		
		template <typename ElementType, typename Predicate>
		constexpr
		bool has(const ElementType *array, std::size_t elementCount, Predicate predicate)
		{
			return has<ElementType, Predicate>(array, predicate, 0, elementCount);
		}
		
		template <typename ElementType>
		constexpr
		bool has(const ElementType *array, std::size_t elementCount, const ElementType &element)
		{
			return has<ElementType>(array, element, 0, elementCount);
		}
		
		template <typename ElementType>
		constexpr
		std::size_t getElementAppearanceCount(const ElementType *array, const ElementType &element, std::size_t searchStartIndex, std::size_t searchElementCount)
		{
			std::size_t elementCount = 0;
			for (std::size_t i = 0; i < searchElementCount; ++i) {
				if (array[searchStartIndex + i] == element) {
					++elementCount;
				}
			}
			return elementCount;
		}
		
		template <typename ElementType>
		constexpr
		std::size_t getElementAppearanceCount(const ElementType *array, std::size_t elementCount, const ElementType &element)
		{
			return getElementAppearanceCount(array, element, 0, elementCount);
		}
	};
}