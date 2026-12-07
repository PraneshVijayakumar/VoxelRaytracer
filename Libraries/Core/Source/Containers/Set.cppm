export module Core.Containers.Set;

import Core.Containers.BinarySearchTree;

namespace forge
{
	export template <typename KeyType, typename KeyTypeLessThanComparator = NullType>
	class Set final : public BinarySearchTree<KeyType, KeyTypeLessThanComparator, false>
	{
	};
}