export module Core.Commands.CommandManager;

import std;
import Core.Commands.Command;
import Core.Containers.Array;
import Core.MemoryManagement.GeneralMemoryManager;

namespace forge
{
	// Responsible for creating, destroying, executing, undoing and redoing commands
	export class CommandManager
	{
	public:

		CommandManager()
		{
			// Allocate the commands array
			this->commands.setElementCount(this->maxNumberOfCommands);
			for (std::size_t i = 0; i < this->maxNumberOfCommands; ++i) {
				this->commands[i] = nullptr;
			}
		}

		~CommandManager()
		{
			// Delete any commands that exist
			this->deleteAllCommandsStartingFromIndex(0);
		}

		/// @brief Create and execute a command of the given type, and record it for potentially undoing and/or redoing it later
		/// @tparam CommandType The type of the command to create and execute
		/// @tparam ...CommandConstructorParams The types of the parameters that will get passed to the command's constructor
		/// @param ...pCommandConstructorParams The parameters that will get passed to the command's constructor
		template <typename CommandType, typename... CommandConstructorParams>
		void execute(CommandConstructorParams&&... pCommandConstructorParams)
		{
			// If the commands array is already full
			if (this->nextCommandIndex == this->maxNumberOfCommands) {
				// Delete the oldest command
				delete this->commands[0];

				// Move all the other commands one step back in the array
				for (std::size_t i = 0; i < this->maxNumberOfCommands - 1; ++i) {
					this->commands[i] = this->commands[i + 1];
				}

				// Set the last command to nullptr
				this->commands[this->maxNumberOfCommands - 1] = nullptr;

				// Decrement the next command index
				--this->nextCommandIndex;
			} else {
				// Delete all existing commands starting from the next command index
				this->deleteAllCommandsStartingFromIndex(this->nextCommandIndex);
			}

			// Create and execute the new command
			this->commands[this->nextCommandIndex] = GeneralMemoryManager::getInstance().createObject<CommandType>(std::forward<CommandConstructorParams>(pCommandConstructorParams)...);
			this->commands[this->nextCommandIndex]->execute();

			// Increment the next command index
			++this->nextCommandIndex;
		}

		// Undo the last command that was executed or redone
		void undo()
		{
			if (this->nextCommandIndex > 0) {
				this->commands[this->nextCommandIndex - 1]->undo();
				--this->nextCommandIndex;
			}
		}
		
		// Redo the last command that was undone
		void redo()
		{
			if (this->nextCommandIndex < this->maxNumberOfCommands && this->commands[this->nextCommandIndex]) {
				this->commands[this->nextCommandIndex]->execute();
				++this->nextCommandIndex;
			}
		}

		void clear()
		{
			this->deleteAllCommandsStartingFromIndex(0);
			this->nextCommandIndex = 0;
		}

	private:

		/// @brief Deletes any commands that exist, starting from the given index
		/// @param index The index of the command to start deleting the commands from
		void deleteAllCommandsStartingFromIndex(std::size_t index)
		{
			// Delete all the existing commands starting from the next command index
			for (std::size_t i = index; i < this->maxNumberOfCommands; ++i) {
				if (this->commands[i]) { // If the command exists, delete the command
					GeneralMemoryManager::getInstance().destroyObject(this->commands[i]);
					this->commands[i] = nullptr;
				} else { // If the command does not exist, then none of the subsequent commands can exist, so the loop can be exited
					break;
				}
			}
		}

		const std::size_t maxNumberOfCommands = 1000;
		Array<Command*> commands;

		// The index of the next command. The command at this index,
		// if it exists, will get redone when the redo function is called.
		// The index before this is the current command index,
		// and the current command is the one that will get undone when the undo function is called
		std::size_t nextCommandIndex = 0;
	};
}