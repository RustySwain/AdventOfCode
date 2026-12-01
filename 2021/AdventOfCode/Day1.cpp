#include "Day1.h"

std::string SonarSweep::Run()
{
	uint32_t numIncrease = 0;
	uint32_t numDecrease = 0;
	uint32_t numEqual = 0;
	for (auto i = Measurements.begin() + 1; i < Measurements.end(); ++i)
	{
		uint32_t prev = *(i - 1);
		uint32_t curr = *i;
		uint32_t diff = curr - prev;
		if (diff > 0)
			++numIncrease;
		else if (diff < 0)
			++numDecrease;
		else
			++numEqual;
	}
	return std::to_string(numIncrease);
}

Day1::Day1()
{
	Puzzles.push_back(SonarSweep());
}

void Day1::ParseInput(std::string sanitizedInput)
{
	while (true)
	{
		std::split
	}
}
