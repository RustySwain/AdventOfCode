#include <iostream>
#include <cstdlib>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>
#include <set>
#include <stack>
#include <map>
#include <queue>
#include <sstream>
#include <tuple>
#include <list>
#include <functional>
#include <numeric>
#include <unordered_map>
#include <chrono>
#include <regex>
#include <boost/algorithm/string/split.hpp>
#include <boost/algorithm/string/classification.hpp>

struct InputFile
{
	std::vector<std::string> lines;
};

long long toMicroseconds(std::chrono::nanoseconds duration)
{
	return std::chrono::duration_cast<std::chrono::microseconds>(duration).count();
}

long long toMilliseconds(std::chrono::nanoseconds duration)
{
	return std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
}

class Day
{
public:
	InputFile* input = nullptr;
	std::string output1;
	std::string output2;
	std::chrono::nanoseconds parseTime;
	std::chrono::nanoseconds part1Time;
	std::chrono::nanoseconds part2Time;

	Day(InputFile* _input)
	{
		input = _input;
	}

protected:
	virtual void Parse() = 0;
	virtual void Part1() = 0;
	virtual void Part2() = 0;

	bool useMs = true;

public:
	void RunParse()
	{
		auto parseStart = std::chrono::high_resolution_clock::now();
		Parse();
		auto parseEnd = std::chrono::high_resolution_clock::now();
		parseTime = parseEnd - parseStart;
	}

	void RunPart1()
	{
		auto runStart = std::chrono::high_resolution_clock::now();
		Part1();
		auto runEnd = std::chrono::high_resolution_clock::now();
		part1Time = runEnd - runStart;
	}

	void RunPart2()
	{
		auto runStart = std::chrono::high_resolution_clock::now();
		Part2();
		auto runEnd = std::chrono::high_resolution_clock::now();
		part2Time = runEnd - runStart;
	}

	std::string GetParseTime()
	{
		if (useMs)
		{
			return std::string(std::to_string(toMilliseconds(parseTime))).append("ms");
		}
		else
		{
			return std::string(std::to_string(toMicroseconds(parseTime))).append("us");
		}
	}

	std::string GetPart1Time()
	{
		if (useMs)
		{
			return std::string(std::to_string(toMilliseconds(part1Time))).append("ms");
		}
		else
		{
			return std::string(std::to_string(toMicroseconds(part1Time))).append("us");
		}
	}

	std::string GetPart2Time()
	{
		if (useMs)
		{
			return std::string(std::to_string(toMilliseconds(part2Time))).append("ms");
		}
		else
		{
			return std::string(std::to_string(toMicroseconds(part2Time))).append("us");
		}
	}
};

class Day1 : public Day
{
	std::vector<unsigned int> rotations;
	std::vector<bool> directions;
	std::vector<unsigned int> rawAmount;

public:
	Day1(InputFile* _input) : Day(_input)
	{
		useMs = false;
	};
protected:
	void Parse() override
	{
		for (unsigned int i = 0; i < input->lines.size(); ++i)
		{
			unsigned int rotation = std::atoi(input->lines[i].substr(1).c_str());
			rawAmount.push_back(rotation);
			rotation = rotation % 100;
			if (input->lines[i][0] == 'L')
			{
				rotation = 100 - rotation;
				directions.push_back(false);
			}
			else
			{
				directions.push_back(true);
			}
			rotations.push_back(rotation);
		}
	}

	void Part1() override
	{
		unsigned long long timesZero = 0;
		unsigned int currPos = 50;
		for (unsigned int i = 0; i < rotations.size(); ++i)
		{
			currPos += rotations[i];
			currPos = currPos % 100;
			if (currPos == 0)
			{
				++timesZero;
			}
		}
		output1 = std::to_string(timesZero);
	}

	void Part2() override
	{
		unsigned long long timesZero = 0;
		int currPos = 50;
		for (unsigned int i = 0; i < rawAmount.size(); ++i)
		{
			timesZero += rawAmount[i] / 100;
			int remainder = rawAmount[i] % 100;
			if (directions[i])
			{
				currPos += remainder;
				if (currPos >= 100)
				{
					currPos -= 100;
					++timesZero;
				}
			}
			else
			{
				if (remainder >= currPos)
				{
					if (currPos != 0)
					{
						++timesZero;
					}
					currPos += (100 - remainder);
					currPos = currPos % 100;
				}
				else
				{
					currPos -= remainder;
				}
			}
		}
		output2 = std::to_string(timesZero);
	}
};

class Day2 : public Day
{
	std::vector<std::pair<unsigned long long, unsigned long long>> ranges;

public:
	Day2(InputFile* _input) : Day(_input)
	{
		useMs = false;
	};
protected:
	void Parse() override
	{
		size_t readIdx = 0;
		while (readIdx < input->lines[0].size())
		{
			size_t dashIdx = input->lines[0].find('-', readIdx);
			size_t commaIdx = input->lines[0].find(',', dashIdx);
			if (commaIdx == std::string::npos)
			{
				commaIdx = input->lines[0].size();
			}
			ranges.push_back(std::make_pair(atoll(input->lines[0].substr(readIdx, dashIdx - readIdx).c_str()), atoll(input->lines[0].substr(dashIdx + 1, commaIdx - dashIdx - 1).c_str())));

			readIdx = commaIdx + 1;
		}
	}

	void Part1() override
	{
		unsigned long long invalidTotal = 0;
		for (int i = 0; i < ranges.size(); ++i)
		{
			// If the min and max of the range are both odd numbered lengths, skip the range.
			std::string minString = std::to_string(ranges[i].first);
			std::string maxString = std::to_string(ranges[i].second);
			size_t strSizeMin = minString.size();
			size_t strSizeMax = maxString.size();
			if (strSizeMin == strSizeMax && (strSizeMin % 2))
			{
				continue;
			}

			// If the min is an odd number of digits, set it to the lowest number in the max's digit category.
			// Vice versa for the max string.
			if (strSizeMin % 2)
			{
				minString = "1";
				minString.append(strSizeMax - 1, '0');
				strSizeMin = strSizeMax;
			}
			if (strSizeMax % 2)
			{
				maxString = "";
				maxString.append(strSizeMin, '9');
				strSizeMax = strSizeMin;
			}

			// Split up the numbers into halves.
			unsigned long long minFirstHalf = atoll(minString.substr(0, strSizeMin / 2).c_str());
			unsigned long long maxFirstHalf = atoll(maxString.substr(0, strSizeMax / 2).c_str());
			unsigned long long minSecondHalf = atoll(minString.substr(strSizeMin / 2).c_str());
			unsigned long long maxSecondHalf = atoll(maxString.substr(strSizeMax / 2).c_str());

			// Narrow the range to only what could be invalid.
			if (maxSecondHalf < maxFirstHalf)
			{
				--maxFirstHalf;
			}
			if (minSecondHalf > minFirstHalf)
			{
				++minFirstHalf;
			}

			// Add all of the invalid IDs.
			for (unsigned long long j = minFirstHalf; j <= maxFirstHalf; ++j)
			{
				unsigned long long invalidID = atoll(std::to_string(j).append(std::to_string(j)).c_str());
				invalidTotal += invalidID;
			}
		}
		output1 = std::to_string(invalidTotal);
	}

	void Part2() override
	{
		output2 = "";
	}
};

int main(int argc, char* argv)
{
	// Read in all of the files.
	auto readStart = std::chrono::high_resolution_clock::now();
	const int totalDays = 25;
	InputFile inputFiles[totalDays];
	for (int day = 0; day < totalDays; ++day)
	{
		std::fstream inputFile;
		char filename[32];
		sprintf_s(filename, "Day%u.input", day + 1);
		inputFile.open(filename, std::ios::in);
		if (inputFile.is_open())
		{
			while (!inputFile.eof())
			{
				std::string line;
				std::getline(inputFile, line);
				inputFiles[day].lines.push_back(line);
			}
			inputFiles[day].lines.erase(inputFiles[day].lines.end() - 1); // last line is always empty.
			inputFile.close();
		}
	}
	auto readEnd = std::chrono::high_resolution_clock::now();
	std::cout << "Reading Duration: " << toMicroseconds(readEnd - readStart) << " us" << std::endl;

	// Construct all of the classes and structures.
	auto buildStart = std::chrono::high_resolution_clock::now();
	unsigned int fileIndex = 0;
	Day* days[] = {
		new Day1(&inputFiles[fileIndex++]),
		new Day2(&inputFiles[fileIndex++]),
	//	new Day3(&inputFiles[fileIndex++]),
	//	new Day4(&inputFiles[fileIndex++]),
	//	new Day5(&inputFiles[fileIndex++]),
	//	new Day6(&inputFiles[fileIndex++]),
	//	new Day7(&inputFiles[fileIndex++]),
	//	new Day8(&inputFiles[fileIndex++]),
	//	new Day9(&inputFiles[fileIndex++]),
	//	new Day10(&inputFiles[fileIndex++]),
	//	new Day11(&inputFiles[fileIndex++]),
	//	new Day12(&inputFiles[fileIndex++])
	};
	auto buildEnd = std::chrono::high_resolution_clock::now();
	std::cout << "Total Building Duration: " << toMilliseconds(buildEnd - buildStart) << " ms" << std::endl;

	// Send all of the files to be parsed by the days.
	auto parseStart = std::chrono::high_resolution_clock::now();
	unsigned int numDays = fileIndex;
	for (unsigned int i = 0; i < numDays; ++i)
	{
		days[i]->RunParse();
	}
	auto parseEnd = std::chrono::high_resolution_clock::now();
	std::cout << "Total Parsing Duration: " << toMilliseconds(parseEnd - parseStart) << " ms" << std::endl;

	// Run all solutions.
	auto runStart = std::chrono::high_resolution_clock::now();
	for (unsigned int i = 0; i < numDays; ++i)
	{
		days[i]->RunPart1();
		days[i]->RunPart2();
		std::cout << "Day " << i + 1 << std::endl;
		std::cout << "\tParse: " << days[i]->GetParseTime() << std::endl;
		std::cout << "\tPart 1: " << days[i]->output1 << std::endl << "\t\t" << days[i]->GetPart1Time() << std::endl;
		std::cout << "\tPart 2: " << days[i]->output2 << std::endl << "\t\t" << days[i]->GetPart2Time() << std::endl;
	}
	auto runEnd = std::chrono::high_resolution_clock::now();
	std::cout << "Total Run Duration: " << toMilliseconds(runEnd - runStart) << " ms" << std::endl;

	// Cleanup.
	for (unsigned int i = 0; i < numDays; ++i)
	{
		delete days[i];
	}

	std::system("pause");
	return 0;
}