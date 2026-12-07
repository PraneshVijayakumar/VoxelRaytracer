export module Engine.States.ExecutingEngineState.RunningEngineState.EditorEngineState.Editor.EditorTools.EditorTool;

import Core.Containers.ResizableArray;
import Engine.States.ExecutingEngineState.RunningEngineState.EditorEngineState.Editor.EditorToolData;

namespace forge
{
	// Base class for an editor tool
	export class EditorTool
	{
	public:

		EditorTool(EditorToolData &editorToolData) :
		mEditorToolData(editorToolData)
		{
		}

		virtual ~EditorTool() = default;

		// Called once when the tool is selected
		void activate()
		{
			this->activateImplementation();
			this->isActive = true;
		}

		// Called once during any situation in which the tool should stop being used, such as when another tool is selected
		void deactivate()
		{
			this->deactivateImplementation();
			this->isActive = false;
		}

		bool getIsActive() const
		{
			return this->isActive;
		}

		// Called once every frame while the tool is active
		virtual void update() {}

	protected:

		// Called once when the tool is selected
		virtual void activateImplementation() {}

		// Called once during any situation in which the tool should stop being used, such as when another tool is selected
		virtual void deactivateImplementation() {}

		EditorToolData &mEditorToolData;

	private:

		bool isActive = false;
	};
}