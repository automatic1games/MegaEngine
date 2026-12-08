#include "Timer.h"

float Mega::Timer::s_TotalTime = 0.0f;

Mega::Timer::Timer() : m_LastTime(0), m_Frequency(0)
{
	m_LastTime = SDL_GetPerformanceCounter();
	m_Frequency = SDL_GetPerformanceFrequency();
}

Mega::Timer::~Timer()
{

}

void Mega::Timer::Tick()
{
	uint64 currentTime = SDL_GetPerformanceCounter();

	m_DeltaTime = (currentTime - m_LastTime) / (double)m_Frequency;
	m_LastTime = currentTime;
	s_TotalTime += m_DeltaTime;
}
