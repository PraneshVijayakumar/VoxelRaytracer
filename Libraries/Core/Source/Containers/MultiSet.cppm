export module Core.Containers.MultiSet;

import Core.Containers.BinarySearchTree;

namespace forge
{
	export template <typename KeyType, typename KeyTypeLessThanComparator = NullType>
	class MultiSet final : public BinarySearchTree<KeyType, KeyTypeLessThanComparator, true>
	{
	};
}