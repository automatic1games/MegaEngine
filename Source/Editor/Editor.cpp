#include "Mega.h"
#include "Core/EditorViewport.h"

class Editor : public Mega::Application
{
public:

	Editor()
	{
		PushLayer(new MegaEditor::EditorViewport());
	}

	~Editor()
	{

	}
};

Mega::Application* Mega::CreateApp()
{
	return new Editor;
}