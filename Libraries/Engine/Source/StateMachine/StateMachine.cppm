export module Engine.StateMachine.StateMachine;

import std;
import Core.Logging;
import Core.MemoryManagement.GeneralMemoryManager;
import Core.Containers.Dictionary;
import Engine.StateMachine.BaseState;
import Engine.StateMachine.EmptyState;
import Engine.StateMachine.EndState;

namespace forge
{
	export class StateMachine
	{
	public:

		StateMachine() :
		mCurrentState(nullptr),
		mQueuedState(nullptr)
		{
			mStates.add(typeid(EmptyState), GeneralMemoryManager::getInstance().createObject<EmptyState>());
			mStates.add(typeid(EndState), GeneralMemoryManager::getInstance().createObject<EndState>());
			this->queueStateChange<EmptyState>();
			this->update(0.0f);
		}

		~StateMachine()
		{
			for (Dictionary<std::type_index, BaseState*>::Element *element = mStates.getMin(); element != nullptr; element = mStates.getNext(element)) {
				GeneralMemoryManager::getInstance().destroyObject(element->mValue);
			}
		}

		template<typename StateType, typename... Parameters>
		bool registerState(Parameters&&... parameters)
		{
			const std::type_index stateTypeIndex(typeid(StateType));
			if (this->getRegisteredState<StateType>() != nullptr) {
				Logging::logError()(u8"Trying to register the state ", reinterpret_cast<const char8_t*>(stateTypeIndex.name()), u8" with a state machine more than once");
				return false;
			}

			mStates.add(stateTypeIndex, GeneralMemoryManager::getInstance().createObject<StateType>(*this, std::forward<Parameters>(parameters)...));
			return true;
		}

		void update(float deltaTime)
		{
			if (mQueuedState != nullptr && mCurrentState != mQueuedState) {
				if (mCurrentState != nullptr) {
					mCurrentState->exit();
				}
				
				mCurrentState = mQueuedState;
				mQueuedState = nullptr;
				mCurrentState->enter();
			}
			
			if (mCurrentState != nullptr) {
				mCurrentState->update(deltaTime);
			}
		}

		template<typename StateType>
		bool queueStateChange()
		{
			if (mCurrentState != nullptr && this->hasEnded()) {
				Logging::logError()(u8"Trying to queue a state change for a state machine that has already ended");
				return false;
			}

			mQueuedState = this->getRegisteredState<StateType>();
			if (mQueuedState == nullptr) {
				Logging::logError()(u8"Trying to queue a state change to the state ", reinterpret_cast<const char8_t*>(typeid(StateType).name()), u8", but it has not been registered");
				return false;
			}

			return true;
		}

		bool hasEnded()
		{
			return typeid(*mCurrentState) == typeid(EndState);
		}

	private:

		template<typename StateType>
		StateType* getRegisteredState()
		{
			const std::type_index stateTypeIndex(typeid(StateType));
			Dictionary<std::type_index, BaseState*>::Element *stateElement = mStates.find(stateTypeIndex);
			if (stateElement == nullptr) {
				return nullptr;
			}

			return static_cast<StateType*>(stateElement->mValue);
		}

		BaseState *mCurrentState;
		BaseState *mQueuedState;
		Dictionary<std::type_index, BaseState*> mStates;
	};
}