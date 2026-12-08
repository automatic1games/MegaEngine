#include "DebugTools.h"
#include "Core/Log.h"

std::deque<String> Mega::Console::s_Messages;
uint Mega::Console::s_DrawCalls;
size_t Mega::Console::s_VertexCount;
uint Mega::Console::s_IndexCount;

const std::deque<String>& Mega::Console::GetMessages()
{
	return s_Messages;
}

const uint Mega::Console::GetDrawCalls()
{
	return s_DrawCalls;
}

const size_t Mega::Console::GetVertexCount()
{
    return s_VertexCount;
}

const uint Mega::Console::GetIndexCount()
{
    return s_IndexCount;
}

void Mega::Console::AddDebugMessage(const String& message)
{
	s_Messages.push_front(message);
}

void Mega::Console::AddDrawCall()
{
	s_DrawCalls++;
}

void Mega::Console::SetDrawCalls(uint count)
{
	s_DrawCalls = count;
}

void Mega::Console::AddVertices(size_t count)
{
	s_VertexCount += count;
}

void Mega::Console::AddIndices(uint count)
{
	s_IndexCount += count;
}

void Mega::Console::ClearConsole()
{
	s_Messages.clear();
}
