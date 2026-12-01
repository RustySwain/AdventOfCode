#pragma once

#include "Core.h"

class SonarSweep : public BasePuzzle
{
public:
	std::vector<uint32_t> Measurements;

	std::string Run() override;
};

class Day1 : public BaseDay
{
public:
	Day1();
	void ParseInput(std::string sanitizedInput) override;
};
