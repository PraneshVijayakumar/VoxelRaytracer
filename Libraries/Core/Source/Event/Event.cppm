export module Core.Event.Event;

import Core.Containers.ResizableArray;
import Core.Functional.Function;

namespace forge
{
	export template <typename... ParameterTypes>
	class Event
	{
	public:

		bool addListener(Function<void, ParameterTypes...> listener)
		{
			if (mListeners.has(listener) == true) {
				return false;
			}

			mListeners.append(listener);
			return true;
		}

		bool removeListener(Function<void, ParameterTypes...> listener)
		{
			return mListeners.remove(listener);
		}

		void invoke(ParameterTypes... pParameters) const
		{
			mListeners.forEach([&] (Function<void, ParameterTypes...> listener) { listener(pParameters...); });
		}

	private:

		ResizableArray<Function<void, ParameterTypes...>> mListeners;
	};
}