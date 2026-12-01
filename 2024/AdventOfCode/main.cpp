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

void Day1(InputFile& input)
{
	auto parseStart = std::chrono::high_resolution_clock::now();
	std::cout << "Day 1" << std::endl;
	std::vector<int> parsedLeft;
	std::vector<int> parsedRight;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		parsedLeft.push_back(std::atoi(input.lines[i].substr(0, input.lines[i].find(' ')).c_str()));
		parsedRight.push_back(std::atoi(input.lines[i].substr(input.lines[i].find(' ')).c_str()));
	}
	auto parseEnd = std::chrono::high_resolution_clock::now();

	auto part1Start = std::chrono::high_resolution_clock::now();
	std::sort(parsedLeft.begin(), parsedLeft.end());
	std::sort(parsedRight.begin(), parsedRight.end());
	unsigned long long totalDistance = 0;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		totalDistance += abs(parsedLeft[i] - parsedRight[i]);
	}
	auto part1End = std::chrono::high_resolution_clock::now();

	auto part2Start = std::chrono::high_resolution_clock::now();
	std::map<int, unsigned int> rightOccurrences;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		if (rightOccurrences.find(parsedLeft[i]) == rightOccurrences.end())
		{
			unsigned int occurrences = 0;
			for (int j = 0; j < input.lines.size(); ++j)
			{
				if (parsedRight[j] == parsedLeft[i])
				{
					occurrences += parsedLeft[i];
				}
			}
			rightOccurrences[parsedLeft[i]] = occurrences;
		}
	}

	unsigned int totalSimilarity = 0;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		if (rightOccurrences.find(parsedLeft[i]) != rightOccurrences.end())
		{
			totalSimilarity += rightOccurrences[parsedLeft[i]];
		}
	}
	auto part2End = std::chrono::high_resolution_clock::now();

	std::cout << "\tTotal Distance: " << totalDistance << std::endl;
	std::cout << "\tTotal Similarity: " << totalSimilarity << std::endl;

	long long parseDuration = toMicroseconds(parseEnd - parseStart);
	long long part1Duration = toMicroseconds(part1End - part1Start);
	long long part2Duration = toMicroseconds(part2End - part2Start);

	std::cout << "\t\tParsing Duration: " << parseDuration << " us" << std::endl;
	std::cout << "\t\tPart 1 Duration: " << part1Duration << " us" << std::endl;
	std::cout << "\t\tPart 2 Duration: " << part2Duration << " us" << std::endl;
	std::cout << "\t\tTotal Duration: " << parseDuration + part1Duration + part2Duration << " us" << std::endl;
}

void Day2(InputFile& input)
{
	auto parseStart = std::chrono::high_resolution_clock::now();
	std::cout << "Day 2" << std::endl;
	std::vector<std::vector<int>> parsedReports;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::vector<int> parsedReport;
		for (int j = 0; j < input.lines[i].size();)
		{
			int nextJ = input.lines[i].find(' ', j + 1);
			parsedReport.push_back(std::atoi(input.lines[i].substr(j, nextJ).c_str()));
			j = nextJ;
		}
		parsedReports.push_back(parsedReport);
	}
	auto parseEnd = std::chrono::high_resolution_clock::now();

	auto part1Start = std::chrono::high_resolution_clock::now();
	std::vector<int> unsafeReports;
	for (int i = 0; i < parsedReports.size(); ++i)
	{
		bool increasing = false;
		for (int j = 0; j < parsedReports[i].size() - 1; ++j)
		{
			if (j == 0)
			{
				if (parsedReports[i][j] < parsedReports[i][j + 1])
				{
					increasing = true;
				}
			}
			if ((increasing != (parsedReports[i][j] < parsedReports[i][j + 1]))
				|| (abs(parsedReports[i][j] - parsedReports[i][j + 1]) > 3)
				|| (parsedReports[i][j] == parsedReports[i][j + 1]))
			{
				unsafeReports.push_back(i);
				break;
			}
		}
	}
	unsigned long long safeReports = parsedReports.size() - unsafeReports.size();
	auto part1End = std::chrono::high_resolution_clock::now();

	// Part 2 optimization: create map of redirection arrays which will hold the indices of the skipped versions. Then index into those rather than creating and populating all new arrays.
	// For example, parsedReports[unsafeReports[i]][redirectArray[j]]. redirectArray for this would look like [0, 1, 3, 4, 5, 6]. So you can use the normal indexing into it and it automatically skips.

	auto part2Start = std::chrono::high_resolution_clock::now();
	std::vector<int> dampenedUnsafeReports;
	for (int i = 0; i < unsafeReports.size();)
	{
		bool fixFound = false;
		for (int skipIndex = 0; skipIndex < parsedReports[unsafeReports[i]].size(); ++skipIndex)
		{
			std::vector<int> dampenedReport;
			for (int j = 0; j < parsedReports[unsafeReports[i]].size(); ++j)
			{
				if (j != skipIndex)
				{
					dampenedReport.push_back(parsedReports[unsafeReports[i]][j]);
				}
			}

			bool increasing = false;
			bool safe = true;
			for (int j = 0; j < dampenedReport.size() - 1; ++j)
			{
				if (j == 0)
				{
					if (dampenedReport[j] < dampenedReport[j + 1])
					{
						increasing = true;
					}
				}
				if ((increasing != (dampenedReport[j] < dampenedReport[j + 1]))
					|| (abs(dampenedReport[j] - dampenedReport[j + 1]) > 3)
					|| (dampenedReport[j] == dampenedReport[j + 1]))
				{
					safe = false;
					break;
				}
			}
			if (safe)
			{
				fixFound = true;
			}
		}
		if (fixFound)
		{
			unsafeReports.erase(unsafeReports.begin() + i);
		}
		else
		{
			++i;
		}
	}
	unsigned long long dampenedSafeReports = parsedReports.size() - unsafeReports.size();
	auto part2End = std::chrono::high_resolution_clock::now();

	std::cout << "\tSafe Reports: " << safeReports << std::endl;
	std::cout << "\tProblem Dampened Safe Reports: " << dampenedSafeReports << std::endl;

	long long parseDuration = toMicroseconds(parseEnd - parseStart);
	long long part1Duration = toMicroseconds(part1End - part1Start);
	long long part2Duration = toMicroseconds(part2End - part2Start);

	std::cout << "\t\tParsing Duration: " << parseDuration << " us" << std::endl;
	std::cout << "\t\tPart 1 Duration: " << part1Duration << " us" << std::endl;
	std::cout << "\t\tPart 2 Duration: " << part2Duration << " us" << std::endl;
	std::cout << "\t\tTotal Duration: " << parseDuration + part1Duration + part2Duration << " us" << std::endl;
}

void Day3(InputFile& input)
{
	auto parseStart = std::chrono::high_resolution_clock::now();
	std::cout << "Day 3" << std::endl;
	std::string allInput;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		allInput.append(input.lines[i]);
	}
	auto parseEnd = std::chrono::high_resolution_clock::now();

	auto part1Start = std::chrono::high_resolution_clock::now();
	std::regex mulWord("mul\\(\\d+,\\d+\\)|do\\(\\)|don't\\(\\)");
	auto mulWordsBegin = std::sregex_iterator(allInput.begin(), allInput.end(), mulWord);
	auto mulWordsEnd = std::sregex_iterator();
	unsigned long long summedAllProducts = 0;
	unsigned long long summedEnabledProducts = 0;
	bool enabled = true;
	for (auto iter = mulWordsBegin; iter != mulWordsEnd; ++iter)
	{
		const std::string& iterStr = iter->str();
		int commaIdx = iterStr.find(',');
		if (commaIdx != std::string::npos)
		{
			const int op1 = atoi(iterStr.substr(iterStr.find('(') + 1, commaIdx).c_str());
			const int op2 = atoi(iterStr.substr(commaIdx + 1, iterStr.find(')')).c_str());
			const int product = op1 * op2;
			summedAllProducts += product;
			if (enabled)
			{
				summedEnabledProducts += product;
			}
		}
		else
		{
			if (iterStr.find('\'') != std::string::npos)
			{
				enabled = false;
			}
			else
			{
				enabled = true;
			}
		}
	}
	auto part1End = std::chrono::high_resolution_clock::now();

	std::cout << "\tSummed All Products: " << summedAllProducts << std::endl;
	std::cout << "\tSummed Enabled Products: " << summedEnabledProducts << std::endl;

	long long parseDuration = toMicroseconds(parseEnd - parseStart);
	long long part1Duration = toMicroseconds(part1End - part1Start);

	std::cout << "\t\tParsing Duration: " << parseDuration << " us" << std::endl;
	std::cout << "\t\tProcessing Duration: " << part1Duration << " us" << std::endl;
	std::cout << "\t\tTotal Duration: " << parseDuration + part1Duration << " us" << std::endl;
}

void Day4(InputFile& input)
{
	auto parseStart = std::chrono::high_resolution_clock::now();
	std::cout << "Day 4" << std::endl;

	struct PotentialWord
	{
		int x = -1;
		int y = -1;
		int direction = 0;
		// 1 N, 2 E, 3 S, 4 W, 5 NE, 6 SE, 7 SW, 8 NW
	};

	std::vector<PotentialWord> potentialWords;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		for (int j = 0; j < input.lines[i].size(); ++j)
		{
			if (input.lines[i][j] == 'X')
			{
				for (int k = 0; k < 8; ++k)
				{
					PotentialWord word;
					word.x = j;
					word.y = i;
					word.direction = k + 1;
					potentialWords.push_back(word);
				}
			}
		}
	}
	auto parseEnd = std::chrono::high_resolution_clock::now();

	auto part1Start = std::chrono::high_resolution_clock::now();
	
	char remainingLetters[] = { 'M', 'A', 'S' };
	for (int letterIndex = 0; letterIndex < 3; ++letterIndex)
	{
		for (int i = 0; i < potentialWords.size();)
		{
			PotentialWord& word = potentialWords[i];
			bool valid = true;
			switch (word.direction)
			{
			case 0:
				valid = false;
				break;
			case 1:
				if (word.y - (3 - letterIndex) < 0
					|| input.lines[word.y - 1][word.x] != remainingLetters[letterIndex])
				{
					valid = false;
				}
				--word.y;
				break;
			case 2:
				if (word.x + (3 - letterIndex) >= input.lines[0].size()
					|| input.lines[word.y][word.x + 1] != remainingLetters[letterIndex])
				{
					valid = false;
				}
				++word.x;
				break;
			case 3:
				if (word.y + (3 - letterIndex) >= input.lines.size()
					|| input.lines[word.y + 1][word.x] != remainingLetters[letterIndex])
				{
					valid = false;
				}
				++word.y;
				break;
			case 4:
				if (word.x - (3 - letterIndex) < 0
					|| input.lines[word.y][word.x - 1] != remainingLetters[letterIndex])
				{
					valid = false;
				}
				--word.x;
				break;
			case 5:
				if (word.y - (3 - letterIndex) < 0
					|| word.x + (3 - letterIndex) >= input.lines[0].size()
					|| input.lines[word.y - 1][word.x + 1] != remainingLetters[letterIndex])
				{
					valid = false;
				}
				--word.y;
				++word.x;
				break;
			case 6:
				if (word.y + (3 - letterIndex) >= input.lines.size()
					|| word.x + (3 - letterIndex) >= input.lines[0].size()
					|| input.lines[word.y + 1][word.x + 1] != remainingLetters[letterIndex])
				{
					valid = false;
				}
				++word.y;
				++word.x;
				break;
			case 7:
				if (word.y + (3 - letterIndex) >= input.lines.size()
					|| word.x - (3 - letterIndex) < 0
					|| input.lines[word.y + 1][word.x - 1] != remainingLetters[letterIndex])
				{
					valid = false;
				}
				++word.y;
				--word.x;
				break;
			case 8:
				if (word.y - (3 - letterIndex) < 0
					|| word.x - (3 - letterIndex) < 0
					|| input.lines[word.y - 1][word.x - 1] != remainingLetters[letterIndex])
				{
					valid = false;
				}
				--word.y;
				--word.x;
				break;
			}

			if (!valid)
			{
				potentialWords.erase(potentialWords.begin() + i);
			}
			else
			{
				++i;
			}
		}
	}
	auto part1End = std::chrono::high_resolution_clock::now();

	auto part2Start = std::chrono::high_resolution_clock::now();
	auto part2End = std::chrono::high_resolution_clock::now();

	std::cout << "\tWords Found: " << potentialWords.size() << std::endl;
	//std::cout << "\tProblem Dampened Safe Reports: " << dampenedSafeReports << std::endl;

	long long parseDuration = toMicroseconds(parseEnd - parseStart);
	long long part1Duration = toMicroseconds(part1End - part1Start);
	long long part2Duration = toMicroseconds(part2End - part2Start);

	std::cout << "\t\tParsing Duration: " << parseDuration << " us" << std::endl;
	std::cout << "\t\tPart 1 Duration: " << part1Duration << " us" << std::endl;
	std::cout << "\t\tPart 2 Duration: " << part2Duration << " us" << std::endl;
	std::cout << "\t\tTotal Duration: " << parseDuration + part1Duration + part2Duration << " us" << std::endl;
}

void Day5(InputFile& input)
{
	auto parseStart = std::chrono::high_resolution_clock::now();
	std::cout << "Day 5" << std::endl;

	std::map<int, std::set<int>> rules;
	std::vector<std::vector<int>> manuals;
	bool parsingRules = true;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		if (input.lines[i].size() < 3)
		{
			parsingRules = false;
			continue;
		}

		if (parsingRules)
		{
			int barIdx = input.lines[i].find('|');
			int first = atoi(input.lines[i].substr(0, barIdx).c_str());
			const auto& rulesEntry = rules.find(first);
			if (rulesEntry == rules.end())
			{
				rules.emplace(first, std::set<int>());
			}
			rules[first].insert(atoi(input.lines[i].substr(barIdx + 1).c_str()));
		}
		else
		{
			std::vector<std::string> pageStrings;
			boost::split(pageStrings, input.lines[i], boost::is_any_of(","), boost::algorithm::token_compress_on);
			std::vector<int> pages;
			for (int j = 0; j < pageStrings.size(); ++j)
			{
				pages.push_back(atoi(pageStrings[j].c_str()));
			}
			manuals.push_back(pages);
		}
	}
	auto parseEnd = std::chrono::high_resolution_clock::now();

	auto part1Start = std::chrono::high_resolution_clock::now();
	unsigned long long validManualMiddlePageSum = 0;
	for (int i = 0; i < manuals.size(); ++i)
	{
		bool valid = true;
		for (int j = 0; j < manuals[i].size() - 1 && valid; ++j)
		{
			const int& first = manuals[i][j];
			for (int k = j + 1; k < manuals[i].size() && valid; ++k)
			{
				const int& second = manuals[i][k];
				const std::set<int>& secondRules = rules[second];
				if (secondRules.find(first) != secondRules.end())
				{
					valid = false;
					break;
				}
			}
		}
		if (valid)
		{
			int middlePageIdx = (manuals[i].size() / 2);
			validManualMiddlePageSum += manuals[i][middlePageIdx];
		}
	}
	auto part1End = std::chrono::high_resolution_clock::now();

	auto part2Start = std::chrono::high_resolution_clock::now();
	auto part2End = std::chrono::high_resolution_clock::now();

	std::cout << "\tValid Manuals Middle Page Sum: " << validManualMiddlePageSum << std::endl;
	//std::cout << "\tProblem Dampened Safe Reports: " << dampenedSafeReports << std::endl;

	long long parseDuration = toMicroseconds(parseEnd - parseStart);
	long long part1Duration = toMicroseconds(part1End - part1Start);
	long long part2Duration = toMicroseconds(part2End - part2Start);

	std::cout << "\t\tParsing Duration: " << parseDuration << " us" << std::endl;
	std::cout << "\t\tPart 1 Duration: " << part1Duration << " us" << std::endl;
	std::cout << "\t\tPart 2 Duration: " << part2Duration << " us" << std::endl;
	std::cout << "\t\tTotal Duration: " << parseDuration + part1Duration + part2Duration << " us" << std::endl;
}

void Day6(InputFile& input)
{
	
}

void Day7(InputFile& input)
{
	
}

void Day8(InputFile& input)
{
	
}

void Day9(InputFile& input)
{
	
}

void Day10(InputFile& input)
{
	
}

void Day11(InputFile& input)
{
	
}

void Day12(InputFile& input)
{
	
}

void Day13(InputFile& input)
{
	
}

void Day14(InputFile& input)
{
	
}

void Day15(InputFile& input)
{
	
}

void Day16(InputFile& input)
{
	
}

void Day17(InputFile& input)
{
	
}

void Day18(InputFile& input)
{

}

void Day19(InputFile& input)
{

}

void Day20(InputFile& input)
{

}

void Day21(InputFile& input)
{

}

void Day22(InputFile& input)
{

}

void Day23(InputFile& input)
{

}

void Day24(InputFile& input)
{

}

void Day25(InputFile& input)
{

}

int main(int argc, char* argv)
{
	auto readStart = std::chrono::high_resolution_clock::now();
	const int numDays = 25;
	InputFile inputFiles[numDays];
	for (int day = 0; day < numDays; ++day)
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

	auto processStart = std::chrono::high_resolution_clock::now();
	int fileIndex = 0;
	Day1(inputFiles[fileIndex++]);
	Day2(inputFiles[fileIndex++]);
	Day3(inputFiles[fileIndex++]);
	Day4(inputFiles[fileIndex++]);
	Day5(inputFiles[fileIndex++]);
	//Day6(inputFiles[fileIndex++]);
	//Day7(inputFiles[fileIndex++]);
	//Day8(inputFiles[fileIndex++]);
	//Day9(inputFiles[fileIndex++]);
	//Day10(inputFiles[fileIndex++]);
	//Day11(inputFiles[fileIndex++]);
	//Day12(inputFiles[fileIndex++]);
	//Day13(inputFiles[fileIndex++]);
	//Day14(inputFiles[fileIndex++]);
	//Day15(inputFiles[fileIndex++]);
	//Day16(inputFiles[fileIndex++]);
	//Day17(inputFiles[fileIndex++]);
	//Day18(inputFiles[fileIndex++]);
	//Day19(inputFiles[fileIndex++]);
	//Day20(inputFiles[fileIndex++]);
	//Day21(inputFiles[fileIndex++]);
	//Day22(inputFiles[fileIndex++]);
	//Day23(inputFiles[fileIndex++]);
	//Day24(inputFiles[fileIndex++]);
	//Day25(inputFiles[fileIndex++]);
	auto processEnd = std::chrono::high_resolution_clock::now();
	std::cout << "Total Processing Duration: " << toMilliseconds(processEnd - processStart) << " ms" << std::endl;

	std::system("pause");
	return 0;
}