export module Core.Containers.MultiDictionary;

import Core.Containers.BinarySearchTree;

namespace forge
{
	export template <typename KeyType, typename ValueType, typename KeyTypeLessThanComparator = NullType>
	class MultiDictionary final : public BinarySearchTree<KeyType, KeyTypeLessThanComparator, true, ValueType>
	{
	};
}