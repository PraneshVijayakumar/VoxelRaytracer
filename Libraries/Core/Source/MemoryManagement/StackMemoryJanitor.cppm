export module Core.MemoryManagement.StackMemoryJanitor;

import std;
import Core.MemoryManagement.StackMemoryManager;

namespace forge
{
	export class StackMemoryJanitor
	{
	public:

		StackMemoryJanitor(const StackMemoryJanitor &stackMemoryJanitor) = delete;
		StackMemoryJanitor &operator=(const StackMemoryJanitor &stackMemoryJanitor) = delete;

		StackMemoryJanitor()
		{
			mMemoryMarker = StackMemoryManager::getInstance().getCurrentMarker();
		}

		~StackMemoryJanitor()
		{
			StackMemoryManager::getInstance().deallocateTo(mMemoryMarker);
		}

	private:

		std::uintptr_t mMemoryMarker;
	};
}