export module Core.Containers.BinarySearchTree;

import std;
import Core.Assert;
import Core.Utility.TypeUtility;
import Core.MemoryManagement.ConstexprMemoryUtility;

namespace forge
{
	// TODO: This needs to be optimized. Most operations, including addition and removal, must have a time complexity of O(log n)
	export template <typename KeyType, typename KeyTypeLessThanComparator, bool pAreEqualKeysAllowed, typename... SatelliteDataTypes>
	class BinarySearchTree
	{
	private:

		static_assert((sizeof...(SatelliteDataTypes) == 0) || (sizeof...(SatelliteDataTypes) == 1), "There must be only zero or one satellite data parameters");

		template <typename MemberType>
		class SatelliteData
		{
		public:

			constexpr
			SatelliteData(const MemberType &value) :
			mValue(value)
			{
			}

			MemberType mValue;
		};

	public:

		class Element : public SatelliteData<SatelliteDataTypes>...
		{
		public:

			constexpr
			Element(const KeyType &key, const SatelliteDataTypes&... value) :
			SatelliteData<SatelliteDataTypes>(value)...,
			mKey(key)
			{
			}

			const KeyType mKey;
		};

	private:

		class Node : public Element
		{
		public:

			constexpr
			Node(const KeyType &key, Node *parent, Node *leftChild, Node *rightChild, const SatelliteDataTypes&... value) :
			Element(key, value...),
			mParent(parent),
			mLeftChild(leftChild),
			mRightChild(rightChild)
			{
			}

			Node *mParent;
			Node *mLeftChild;
			Node *mRightChild;
		};

	public:

		static constexpr
		Element* getNext(Element *element)
		{
			return BinarySearchTree::getNextInternal(static_cast<Node*>(element));
		}

		static constexpr
		const Element* getNext(const Element *element)
		{
			return BinarySearchTree::getNextInternal(static_cast<const Node*>(element));
		}

		static constexpr
		Element* getPrevious(Element *element)
		{
			return BinarySearchTree::getPreviousInternal(static_cast<Node*>(element));
		}

		static constexpr
		const Element* getPrevious(const Element *element)
		{
			return BinarySearchTree::getPreviousInternal(static_cast<const Node*>(element));
		}

		constexpr
		BinarySearchTree() :
		mRoot(nullptr),
		mNodeCount(0)
		{
		}

		constexpr
		~BinarySearchTree()
		{
			this->clear();
		}

		constexpr
		BinarySearchTree(const BinarySearchTree &bstToCopy) :
		BinarySearchTree()
		{
			for (const Element *elementToCopy = bstToCopy.getMin(); elementToCopy != nullptr; elementToCopy = bstToCopy.getNext(elementToCopy)) {
				if constexpr (sizeof...(SatelliteDataTypes) == 1) {
					this->add(elementToCopy->mKey, elementToCopy->mValue);
				} else {
					this->add(elementToCopy->mKey);
				}
			}
		}

		constexpr
		std::size_t getElementCount() const
		{
			return mNodeCount;
		}

		constexpr
		Element* getMin()
		{
			if (mRoot == nullptr) {
				return nullptr;
			}

			return this->getMin(mRoot);
		}

		constexpr
		const Element* getMin() const
		{
			if (mRoot == nullptr) {
				return nullptr;
			}

			return this->getMin(mRoot);
		}

		constexpr
		Element* getMax()
		{
			if (mRoot == nullptr) {
				return nullptr;
			}

			return this->getMax(mRoot);
		}

		constexpr
		const Element* getMax() const
		{
			if (mRoot == nullptr) {
				return nullptr;
			}

			return this->getMax(mRoot);
		}

		constexpr
		Element* find(const KeyType &key)
		{
			return this->findInternal(key);
		}

		constexpr
		const Element* find(const KeyType &key) const
		{
			return this->findInternal(key);
		}

		constexpr
		Element* add(const KeyType &key, const SatelliteDataTypes&... value)
		{
			Node *currentElementParent = nullptr;
			Node *currentElement = mRoot;
			while (currentElement != nullptr) {
				currentElementParent = currentElement;
				if (this->isKeyLessThan(key, currentElement->mKey)) {
					currentElement = currentElement->mLeftChild;
				} else {
					if constexpr (pAreEqualKeysAllowed == true) {
						currentElement = currentElement->mRightChild;
					} else {
						if (this->isKeyLessThan(currentElement->mKey, key)) {
							currentElement = currentElement->mRightChild;
						} else {
							return nullptr;
						}
					}
				}
			}

			Node *newElement = constexprGeneralMemoryCreateObject<Node>(key, currentElementParent, nullptr, nullptr, value...);
			if (currentElementParent == nullptr) {
				mRoot = newElement;
			} else if (this->isKeyLessThan(key, currentElementParent->mKey)) {
				currentElementParent->mLeftChild = newElement;
			} else {
				currentElementParent->mRightChild = newElement;
			}

			++mNodeCount;
			return newElement;
		}

		constexpr
		bool remove(Element *element)
		{
			// TODO: Add assertion here that the element must be a part of this BinarySearchTree instance

			Node *node = static_cast<Node*>(element);

			// If the element only has a right child or no children
			if (node->mLeftChild == nullptr) {
				// Replace the element with it's right child, if it exists. Keep the right child's children intact
				this->transplant(node, node->mRightChild);
			// If the element only has a left child
			} else if (node->mRightChild == nullptr) {
				// Replace the element with it's left child. Keep the left child's children intact
				this->transplant(node, node->mLeftChild);
			// If the element has two children
			} else {
				// Find the successor of the element in the right subtree
				Node *successor = this->getNextInternal(node);

				// If the successor is not the right child of the element
				if (successor != node->mRightChild) {
					// Rearrange the element's right subtree to have the successor as it's root
					this->transplant(successor, successor->mRightChild);
					successor->mRightChild = node->mRightChild;
					node->mRightChild->mParent = successor;
				}

				// Replace the element with the successor. The element's left child becomes the successor's left child
				this->transplant(node, successor);
				successor->mLeftChild = node->mLeftChild;
			}

			constexprGeneralMemoryDestroyObject<Node>(node);
			--mNodeCount;
			return true;
		}

		constexpr
		bool remove(const KeyType &key)
		{
			Element *element = this->find(key);
			if (element == nullptr) {
				return false;
			}

			this->remove(element);
			return true;
		}

		// TODO: Is a removeAll function needed if equal keys are allowed?
		constexpr
		void clear()
		{
			// TODO: Is there a faster, non-recursive way to delete all of the elements?
			while (mRoot != nullptr) {
				this->remove(mRoot);
			}
			mNodeCount = 0;
		}

	private:

		static constexpr
		bool isKeyLessThan(const KeyType &pFirstKey, const KeyType &pSecondKey)
		{
			if constexpr (std::same_as<KeyTypeLessThanComparator, NullType>) {
				return pFirstKey < pSecondKey;
			} else {
				return KeyTypeLessThanComparator::operator()(pFirstKey, pSecondKey);
			}
		}

		template <typename NodeType>
		static constexpr
		NodeType* getMin(NodeType *node)
		{
			forgeAssert(node != nullptr);

			while (node->mLeftChild != nullptr) {
				node = node->mLeftChild;
			}

			return node;
		}

		template <typename NodeType>
		static constexpr
		NodeType* getMax(NodeType *node)
		{
			forgeAssert(node != nullptr);

			while (node->mRightChild != nullptr) {
				node = node->mRightChild;
			}

			return node;
		}

		template <typename NodeType>
		static constexpr
		NodeType* getNextInternal(NodeType *node)
		{
			forgeAssert(node != nullptr);

			if (node->mRightChild != nullptr) {
				return BinarySearchTree::getMin(node->mRightChild);
			}

			NodeType *currentNode = node;
			NodeType *previousNode;
			do {
				previousNode = currentNode;
				currentNode = currentNode->mParent;
			} while (currentNode != nullptr && currentNode->mRightChild == previousNode);

			return currentNode;
		}

		template <typename NodeType>
		static constexpr
		NodeType* getPreviousInternal(NodeType *node)
		{
			forgeAssert(node != nullptr);

			if (node->mLeftChild != nullptr) {
				return BinarySearchTree::getMax(node->mLeftChild);
			}

			NodeType *currentNode = node;
			NodeType *previousNode;
			do {
				previousNode = currentNode;
				currentNode = currentNode->mParent;
			} while (currentNode != nullptr && currentNode->mLeftChild == previousNode);

			return currentNode;
		}

		constexpr
		Element* findInternal(const KeyType &key) const
		{
			Node *currentElement = mRoot;
			// TODO: This needs to be optimized because there are two less than comparisons here
			while (currentElement != nullptr && ((this->isKeyLessThan(key, currentElement->mKey) == true) || (this->isKeyLessThan(currentElement->mKey, key) == true))) {
				if (this->isKeyLessThan(key, currentElement->mKey)) {
					currentElement = currentElement->mLeftChild;
				} else {
					currentElement = currentElement->mRightChild;
				}
			}
			return currentElement;
		}

		constexpr
		void transplant(const Node *target, Node *source)
		{
			if (target == mRoot) {
				mRoot = source;
			} else if (target->mParent->mLeftChild == target) {
				target->mParent->mLeftChild = source;
			} else {
				target->mParent->mRightChild = source;
			}

			if (source != nullptr) {
				source->mParent = target->mParent;
			}
		}

		Node *mRoot;
		std::size_t mNodeCount;
	};
}