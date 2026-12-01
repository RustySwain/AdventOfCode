#pragma once

#include <stdint.h>
#include <string>
#include <vector>

class BasePuzzle
{
public:
	// Pure virtuals
	virtual std::string Run() = 0;
};

class BaseDay
{
protected:
	std::vector<BasePuzzle> Puzzles;

public:
	void RunTests(uint32_t numLoops);

	// Pure virtuals
	virtual void ParseInput(std::string sanitizedInput) = 0;
};

std::vector<std::string> Split(std::string input, char delim)
{
	int currIndex = 0, i = 0;
	int startIndex = 0, endIndex = 0;
	while (i <= input.find_first_of(delim))
	{
		if (str[i] == seperator || i == len(str))
		{
			endIndex = i;
			string subStr = "";
			subStr.append(str, startIndex, endIndex - startIndex);
			strings[currIndex] = subStr;
			currIndex += 1;
			startIndex = endIndex + 1;
		}
		i++;
	}
}