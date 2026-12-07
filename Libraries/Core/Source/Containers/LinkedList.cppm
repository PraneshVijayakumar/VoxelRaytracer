export module Core.Containers.LinkedList;

import std;
import Core.Utility.ConstexprUtility;
import Core.MemoryManagement.ConstexprMemoryUtility;
import Core.Assert;

namespace forge
{
	export template <typename ElementType>
	class LinkedList
	{
	public:

		class Element
		{
		public:

			constexpr
			Element(const ElementType &value) :
			mValue(value)
			{
			}

			const ElementType mValue;
		};

		constexpr static
		Element* getNext(Element *element)
		{
			return getNextInternal(static_cast<Node*>(element));
		}

		constexpr static
		const Element* getNext(const Element *element)
		{
			return getNextInternal(static_cast<const Node*>(element));
		}

		constexpr static
		Element* getPrevious(Element *element)
		{
			return getPreviousInternal(static_cast<Node*>(element));
		}

		constexpr static
		const Element* getPrevious(const Element *element)
		{
			return getPreviousInternal(static_cast<const Node*>(element));
		}

		constexpr
		LinkedList() :
		mBeginNode(nullptr),
		mEndNode(nullptr),
		mNodeCount(0)
		{
		}

		constexpr
		~LinkedList()
		{
			this->clear();
		}

		constexpr
		std::size_t getElementCount() const
		{
			return mNodeCount;
		}

		constexpr
		Element* getBegin()
		{
			return mBeginNode;
		}

		constexpr
		const Element* getBegin() const
		{
			return mBeginNode;
		}

		constexpr
		Element* getEnd()
		{
			return mEndNode;
		}

		constexpr
		const Element* getEnd() const
		{
			return mEndNode;
		}

		constexpr
		Element* find(const ElementType &value)
		{
			return this->findInternal(value);
		}

		constexpr
		const Element* find(const ElementType &value) const
		{
			return this->findInternal(value);
		}

		constexpr
		Element* append(Element *element, const ElementType &value)
		{
			forgeAssert(mNodeCount > 0);

			if (element == mEndNode) {
				return this->append(value);
			} else {
				Node *node = static_cast<Node*>(element);
				Node *newNode = constexprCreate<Node>(value, node, node->mNextNode);
				node->mNextNode->mPreviousNode = newNode;
				node->mNextNode = newNode;
				++mNodeCount;
				return newNode;
			}
		}

		constexpr
		Element* append(const ElementType &value)
		{
			Node *newNode;
			if (mNodeCount == 0) {
				newNode = constexprGeneralMemoryCreateObject<Node>(value, nullptr, nullptr);
				mBeginNode = newNode;
				mEndNode = newNode;
			} else {
				newNode = constexprGeneralMemoryCreateObject<Node>(value, mEndNode, nullptr);
				mEndNode->mNextNode = newNode;
				mEndNode = newNode;
			}

			++mNodeCount;
			return newNode;
		}

		constexpr
		Element* prepend(Element *element, const ElementType &value)
		{
			forgeAssert(mNodeCount > 0);

			if (element == mBeginNode) {
				return this->prepend(value);
			} else {
				Node *node = static_cast<Node*>(element);
				Node *newNode = constexprCreate<Node>(value, node->mPreviousNode, node);
				node->mPreviousNode->mNextNode = newNode;
				node->mPreviousNode = newNode;
				++mNodeCount;
				return newNode;
			}
		}

		constexpr
		Element* prepend(const ElementType &value)
		{
			Node *newNode;
			if (mNodeCount == 0) {
				newNode = constexprCreate<Node>(value, nullptr, nullptr);
				mBeginNode = newNode;
				mEndNode = newNode;
			} else {
				newNode = constexprCreate<Node>(value, nullptr, mBeginNode);
				mBeginNode->mPreviousNode = newNode;
				mBeginNode = newNode;
			}

			++mNodeCount;
			return newNode;
		}

		constexpr
		bool remove(const Element *element)
		{
			forgeAssert(mNodeCount > 0);

			const Node *node = static_cast<const Node*>(element);
			if (node->mPreviousNode != nullptr) {
				node->mPreviousNode->mNextNode = node->mNextNode;
			}
			if (node->mNextNode != nullptr) {
				node->mNextNode->mPreviousNode = node->mPreviousNode;
			}
			if (node == mBeginNode) {
				mBeginNode = node->mNextNode;
			}
			if (node == mEndNode) {
				mEndNode = node->mPreviousNode;
			}

			constexprGeneralMemoryDestroyObject<const Node>(node);
			--mNodeCount;
			return true;
		}

		constexpr
		bool remove(const ElementType &value)
		{
			Node *node = this->findInternal(value);
			if (node == nullptr) {
				return false;
			}

			this->remove(node);
			return true;
		}

		constexpr
		void removeAll(const ElementType &value)
		{
			while (Node *node = this->findInternal(value)) {
				this->remove(node);
			}
		}

		constexpr
		void clear()
		{
			while (mNodeCount > 0) {
				this->remove(mEndNode);
			}
		}

	private:

		class Node : public Element
		{
		public:

			constexpr
			Node(const ElementType &value, Node *previousNode, Node *nextNode) :
			Element(value),
			mPreviousNode(previousNode),
			mNextNode(nextNode)
			{
			}

			Node *mPreviousNode;
			Node *mNextNode;
		};

		template<typename NodeType>
		constexpr static
		NodeType* getBeginInternal()
		{
			return mBeginNode;
		}

		template<typename NodeType>
		constexpr static
		NodeType* getEndInternal()
		{
			return mEndNode;
		}

		template<typename NodeType>
		constexpr static
		NodeType* getNextInternal(NodeType *node)
		{
			return node->mNextNode;
		}

		template<typename NodeType>
		constexpr static
		NodeType* getPreviousInternal(NodeType *node)
		{
			return node->mPreviousNode;
		}

		constexpr
		Node* findInternal(const ElementType &value) const
		{
			Node *currentNode = mBeginNode;
			while (currentNode != nullptr && currentNode->mValue != value) {
				currentNode = this->getNextInternal(currentNode);
			}
			return currentNode;
		}

		Node *mBeginNode;
		Node *mEndNode;
		std::size_t mNodeCount;
	};
}