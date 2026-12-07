export module Core.Containers.Array;

import std;
import Core.Assert;
import Core.Utility.ArrayUtility;
import Core.MemoryManagement.ConstexprMemoryUtility;

namespace forge
{
	export template <typename ElementType>
	class Array
	{
	public:

		constexpr
		Array<ElementType>() : Array<ElementType>(0)
		{
		}

		constexpr
		Array<ElementType>(const Array<ElementType> &arrayToCopy) :
		mElements(nullptr),
		mElementCount(0)
		{
			this->copyArray(arrayToCopy);
		}

		constexpr
		Array<ElementType>(std::size_t elementCount) :
		mElements(nullptr),
		mElementCount(0)
		{
			this->setElementCount(elementCount);
		}

		constexpr
		~Array<ElementType>()
		{
			this->clear();
		}

		constexpr
		Array<ElementType>& operator=(const Array<ElementType> &arrayToCopy)
		{
			this->copyArray(arrayToCopy);
			return *this;
		}

		constexpr
		ElementType& operator[](std::size_t index)
		{
			return this->getElementAtIndex(index);
		}

		constexpr
		const ElementType& operator[](std::size_t index) const
		{
			return this->getElementAtIndex(index);
		}

		constexpr
		std::size_t getElementCount() const
		{
			return mElementCount;
		}

		constexpr
		void setElementCount(std::size_t elementCount)
		{
			if (elementCount == mElementCount) {
				return;
			}
			this->clear();
			if (elementCount == 0) {
				return;
			}
			mElements = constexprGeneralMemoryAllocateArray<ElementType>(elementCount);
			mElementCount = elementCount;
		}

		constexpr
		bool isEmpty() const
		{
			return mElementCount == 0;
		}

		constexpr
		void clear()
		{
			constexprGeneralMemoryDeallocateArray(mElements);
			mElements = nullptr;
			mElementCount = 0;
		}

		template <typename Predicate>
		constexpr
		bool find(Predicate predicate, std::size_t searchStartIndex, std::size_t searchElementCount, std::size_t &elementIndexOut) const
		{
			return ArrayUtility::find<ElementType, Predicate>(mElements, predicate, searchStartIndex, searchElementCount, elementIndexOut);
		}

		constexpr
		bool find(const ElementType &element, std::size_t searchStartIndex, std::size_t searchElementCount, std::size_t &elementIndexOut) const
		{
			return ArrayUtility::find<ElementType>(mElements, element, searchStartIndex, searchElementCount, elementIndexOut);
		}

		template <typename Predicate>
		constexpr
		bool find(Predicate predicate, std::size_t &elementIndexOut) const
		{
			return ArrayUtility::find<ElementType, Predicate>(mElements, mElementCount, predicate, elementIndexOut);
		}

		constexpr
		bool find(const ElementType &element, std::size_t &elementIndexOut) const
		{
			return ArrayUtility::find<ElementType>(mElements, mElementCount, element, elementIndexOut);
		}

		template <typename Predicate>
		constexpr
		bool has(Predicate predicate, std::size_t searchStartIndex, std::size_t elementCount) const
		{
			return ArrayUtility::has<ElementType, Predicate>(mElements, predicate, searchStartIndex, elementCount);
		}

		constexpr
		bool has(const ElementType &element, std::size_t searchStartIndex, std::size_t elementCount) const
		{
			return ArrayUtility::has<ElementType>(mElements, element, searchStartIndex, elementCount);
		}

		template <typename Predicate>
		constexpr
		bool has(Predicate predicate) const
		{
			return ArrayUtility::has<ElementType, Predicate>(mElements, mElementCount, predicate);
		}

		constexpr
		bool has(const ElementType &element) const
		{
			return ArrayUtility::has<ElementType>(mElements, mElementCount, element);
		}

		constexpr
		std::size_t getElementAppearanceCount(const ElementType &element, std::size_t searchStartIndex, std::size_t searchElementCount) const
		{
			return ArrayUtility::getElementAppearanceCount(mElements, element, searchStartIndex, searchElementCount);
		}

		constexpr
		std::size_t getElementAppearanceCount(const ElementType &element) const
		{
			return ArrayUtility::getElementAppearanceCount(mElements, mElementCount, element);
		}

		template <typename Predicate>
		constexpr
		void forEach(Predicate predicate)
		{
			for (std::size_t elementIndex = 0; elementIndex < this->getElementCount(); ++elementIndex) {
				predicate(mElements[elementIndex]);
			}
		}

		template <typename Predicate>
		constexpr
		void forEach(Predicate predicate) const
		{
			for (std::size_t elementIndex = 0; elementIndex < this->getElementCount(); ++elementIndex) {
				predicate(mElements[elementIndex]);
			}
		}

		constexpr Array<ElementType> &concatenate(const Array<ElementType> &arrayToAdd)
		{
			if (arrayToAdd.getElementCount() == 0) {
				return *this;
			}

			const std::size_t totalElementCount = this->getElementCount() + arrayToAdd.getElementCount();

			// A new element array that is big enough to the elements from both strings
			ElementType *newElementArray = constexprCreateArray<ElementType>(totalElementCount);

			// Copy the elements in this array to the new array
			for (std::size_t currentElementIndex = 0; currentElementIndex < this->getElementCount(); ++currentElementIndex) {
				newElementArray[currentElementIndex] = mElements[currentElementIndex];
			}

			// Copy the elements in the other array to the new array
			for (std::size_t arrayCopyElementIndex = 0; arrayCopyElementIndex < arrayToAdd.getElementCount(); ++arrayCopyElementIndex) {
				newElementArray[this->getElementCount() + arrayCopyElementIndex] = arrayToAdd[arrayCopyElementIndex];
			}

			constexprDestroyArray(mElements);
			mElements = newElementArray;
			mElementCount = totalElementCount;
			return *this;
		}

	private:

		constexpr
		ElementType& getElementAtIndex(std::size_t index) const
		{
			return mElements[index];
		}

		constexpr
		void copyArray(const Array<ElementType> &arrayToCopy)
		{
			if (this == &arrayToCopy) {
				return;
			}

			constexprGeneralMemoryDeallocateArray(mElements);
			mElements = nullptr;
			mElementCount = 0;

			if (arrayToCopy.getElementCount() == 0) {
				return;
			}

			mElements = constexprGeneralMemoryAllocateArray<ElementType>(arrayToCopy.getElementCount());
			mElementCount = arrayToCopy.getElementCount();

			// Copy all of the elements from the given array into the newly allocated array
			for (std::size_t elementIndex = 0; elementIndex < arrayToCopy.getElementCount(); ++elementIndex) {
				mElements[elementIndex] = arrayToCopy.getElementAtIndex(elementIndex);
			}
		}

		ElementType *mElements;
		std::size_t mElementCount;
	};
}