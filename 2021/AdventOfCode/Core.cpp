#include "Core.h"

void BaseDay::RunTests(uint32_t numLoops)
{
	for (auto i = Puzzles.begin(); i < Puzzles.end(); ++i)
	{
		i->Run();
	}
}
