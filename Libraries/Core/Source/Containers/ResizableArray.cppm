export module Core.Containers.ResizableArray;

import std;
import Core.Containers.Array;
import Core.Utility.ArrayUtility;
import Core.Math.CommonMathUtility;
import Core.MemoryManagement.GeneralMemoryManager;

namespace forge
{
	export template <typename ElementType>
	class ResizableArray
	{
	public:

		constexpr
		ResizableArray<ElementType>() :
		mElements(nullptr),
		mElementCount(0),
		mCapacity(0)
		{
		}

		constexpr
		ResizableArray<ElementType>(const Array<ElementType> &elements)
		{
			this->resize(elements.getElementCount());
			for (std::size_t i = 0; i < elements.getElementCount(); ++i) {
				(*this)[i] = elements[i];
			}
		}

		constexpr
		~ResizableArray<ElementType>()
		{
			this->clear();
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
		bool isEmpty() const
		{
			return mElementCount == 0;
		}

		constexpr
		ElementType& getLast()
		{
			return (*this)[this->getElementCount() - 1];
		}

		constexpr
		const ElementType& getLast() const
		{
			return (*this)[this->getElementCount() - 1];
		}

		constexpr
		ElementType& append(const ElementType &element)
		{
			if (this->getCapacity() <= this->getElementCount()) {
				std::size_t newCapacity = 0;
				if (this->getCapacity() == 0) {
					newCapacity = 1;
				} else {
					newCapacity = this->getCapacity() * 2;
				}
				this->resizeElementArray(newCapacity);
			}

			ElementType *newElement = new (mElements + this->getElementCount()) ElementType(element);
			++mElementCount;
			return *newElement;
		}

		constexpr
		bool removeLast()
		{
			return this->removeAtIndex(this->getElementCount() - 1);
		}

		constexpr
		bool removeAtIndex(std::size_t index)
		{
			if (index >= mElementCount) {
				return false;
			}

			// Move all of the elements to the right of the element to be removed one spot to the left
			for (std::size_t elementIndex = index; elementIndex < mElementCount - 1; ++elementIndex) {
				mElements[elementIndex] = mElements[elementIndex + 1];
			}

			--mElementCount;
			return true;
		}

		template <typename Predicate>
		constexpr
		bool remove(Predicate predicate)
		{
			std::size_t elementIndex;
			if (this->find<Predicate>(predicate, elementIndex) == false) {
				return false;
			}

			return this->removeAtIndex(elementIndex);
		}

		constexpr
		bool remove(const ElementType &element)
		{
			auto equalityPredicate = [&element] (const ElementType &pElementInArray) { return pElementInArray == element; };
			return this->remove<decltype(equalityPredicate)>(equalityPredicate);
		}

		constexpr
		void resize(std::size_t newElementCount)
		{
			this->resizeElementArray(this->getCapacityForElementCount(newElementCount));
			mElementCount = newElementCount;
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
		bool hasPredicate(Predicate predicate) const
		{
			return ArrayUtility::has<ElementType, Predicate>(mElements, mElementCount, predicate);
		}

		constexpr
		bool has(const ElementType &element) const
		{
			return ArrayUtility::has<ElementType>(mElements, mElementCount, element);
		}

		template <typename Predicate>
		constexpr
		void forEach(Predicate predicate)
		{
			for (std::size_t elementIndex = 0; elementIndex < mElementCount; ++elementIndex) {
				predicate(mElements[elementIndex]);
			}
		}

		template <typename Predicate>
		constexpr
		void forEach(Predicate predicate) const
		{
			for (std::size_t elementIndex = 0; elementIndex < mElementCount; ++elementIndex) {
				predicate(mElements[elementIndex]);
			}
		}

		constexpr
		void clear()
		{
			this->resizeElementArray(0);
		}

		constexpr
		Array<ElementType> getCopyAsArray() const
		{
			Array<ElementType> array(this->getElementCount());
			for (std::size_t i = 0; i < this->getElementCount(); ++i) {
				array[i] = mElements[i];
			}
			return array;
		}
		
	private:

		constexpr
		ElementType& getElementAtIndex(std::size_t index) const
		{
			return mElements[index];
		}

		constexpr
		std::size_t getCapacityForElementCount(std::size_t elementCount)
		{
			std::size_t capacity = 0;
			while (capacity < elementCount) {
				if (capacity == 0) {
					capacity = 1;
				} else {
					capacity *= 2;
				}
			}
			return capacity;
		}

		constexpr
		std::size_t getCapacity() const
		{
			return mCapacity;
		}

		constexpr
		void resizeElementArray(std::size_t newCapacity)
		{
			// If the capacity was reduced, destroy some elements if needed
			for (std::size_t elementIndex = newCapacity; elementIndex < mElementCount; ++elementIndex) {
				mElements[elementIndex].~ElementType();
			}

			if (newCapacity == 0) {
				if (mElements != nullptr) {
					GeneralMemoryManager::getInstance().deallocate(mElements);
					mElements = nullptr;
					mElementCount = 0;
					mCapacity = 0;
				}
				return;
			}

			ElementType *newElementArray = GeneralMemoryManager::getInstance().allocateArray<ElementType>(newCapacity);
			const std::size_t newElementCount = min<std::size_t>(mElementCount, newCapacity);
			// Copy the elements from the current array to the new array
			for (std::size_t elementIndex = 0; elementIndex < newElementCount; ++elementIndex) {
				new (newElementArray + elementIndex) ElementType(mElements[elementIndex]);
			}

			GeneralMemoryManager::getInstance().deallocate(mElements);
			mElements = newElementArray;
			mElementCount = newElementCount;
			mCapacity = newCapacity;
		}

		ElementType *mElements;
		std::size_t mElementCount;
		std::size_t mCapacity;
	};
}