export module Core.Containers.Dictionary;

import Core.Containers.BinarySearchTree;
import Core.Utility.TypeUtility;

namespace forge
{
	export template <typename KeyType, typename ValueType, typename KeyTypeLessThanComparator = NullType>
	class Dictionary final : public BinarySearchTree<KeyType, KeyTypeLessThanComparator, false, ValueType>
	{
	};
}