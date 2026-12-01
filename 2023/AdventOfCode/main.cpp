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

struct InputFile
{
	std::vector<std::string> lines;
};

void Day1(InputFile& input)
{
	std::cout << "Day 1:" << std::endl;
	int calibrationSumDigits = 0;
	int calibrationSumSpelledOut = 0;
	std::vector<std::string> spelledOutDigits = {"zero", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine"};
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		bool firstDigitFoundD = false;
		int calibrationValueD = 0;
		int lastDigitD = 0;
		bool firstDigitFoundSO = false;
		int calibrationValueSO = 0;
		int lastDigitSO = 0;
		for (int j = 0; j < currLine.size(); ++j)
		{
			if (currLine[j] >= '0' && currLine[j] <= '9')
			{
				if (!firstDigitFoundD)
				{
					firstDigitFoundD = true;
					calibrationValueD = (currLine[j] - '0') * 10;
				}
				lastDigitD = (currLine[j] - '0');
				if (!firstDigitFoundSO)
				{
					firstDigitFoundSO = true;
					calibrationValueSO = (currLine[j] - '0') * 10;
				}
				lastDigitSO = (currLine[j] - '0');
			}
			else
			{
				for (int k = 0; k < spelledOutDigits.size(); ++k)
				{
					if (currLine.find(spelledOutDigits[k].c_str(), j) == j)
					{
						if (!firstDigitFoundSO)
						{
							firstDigitFoundSO = true;
							calibrationValueSO = k * 10;
						}
						lastDigitSO = k;
					}
				}
			}
		}
		calibrationValueD += lastDigitD;
		calibrationSumDigits += calibrationValueD;
		calibrationValueSO += lastDigitSO;
		calibrationSumSpelledOut += calibrationValueSO;
	}

	std::cout << "\tCalibration Sum Digits: " << calibrationSumDigits << std::endl;
	std::cout << "\tCalibration Sum Spelled Out: " << calibrationSumSpelledOut << std::endl;
}

void Day2(InputFile& input)
{
	std::cout << "Day 2:" << std::endl;
	int possibleRed = 12;
	int possibleGreen = 13;
	int possibleBlue = 14;
	int totalIDs = 0;
	int totalPower = 0;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		size_t colonIndex = 0;
		colonIndex = currLine.find(':', colonIndex + 1) + 1;
		int id = std::atoi(currLine.substr(5, colonIndex - 6).c_str());
		bool lineEnd = false;
		bool possible = true;
		int minRed = 0;
		int minGreen = 0;
		int minBlue = 0;
		while (!lineEnd)
		{
			size_t nextColonIndex = currLine.find(';', colonIndex + 1);
			if (nextColonIndex == std::string::npos)
			{
				nextColonIndex = currLine.size() - 1;
				lineEnd = true;
			}
			else
			{
				++nextColonIndex;
			}
			std::string setStr = currLine.substr(colonIndex, nextColonIndex - colonIndex);
			bool setEnd = false;
			size_t commaIndex = 0;
			while (!setEnd)
			{
				size_t nextCommaIndex = setStr.find(',', commaIndex + 1);
				if (nextCommaIndex == std::string::npos)
				{
					nextCommaIndex = setStr.size() - 1;
					setEnd = true;
				}
				else
				{
					++nextCommaIndex;
				}
				size_t numStartIndex = commaIndex + 1;
				size_t numEndIndex = setStr.find(' ', numStartIndex);
				int numCubes = std::atoi(setStr.substr(numStartIndex, numEndIndex - numStartIndex).c_str());
				char cubeColor = setStr[numEndIndex + 1];
				switch (cubeColor)
				{
				case 'r':
					if (numCubes > possibleRed)
					{
						possible = false;
					}
					if (numCubes > minRed)
					{
						minRed = numCubes;
					}
					break;
				case 'g':
					if (numCubes > possibleGreen)
					{
						possible = false;
					}
					if (numCubes > minGreen)
					{
						minGreen = numCubes;
					}
					break;
				case 'b':
					if (numCubes > possibleBlue)
					{
						possible = false;
					}
					if (numCubes > minBlue)
					{
						minBlue = numCubes;
					}
					break;
				}
				commaIndex = nextCommaIndex;
			}
			colonIndex = nextColonIndex;
		}
		if (possible)
		{
			totalIDs += id;
		}
		int power = minRed * minGreen * minBlue;
		totalPower += power;
	}

	std::cout << "\tID Sums: " << totalIDs << std::endl;
	std::cout << "\tTotal Power: " << totalPower << std::endl;
}

void Day3(InputFile& input)
{
	std::cout << "Day 3:" << std::endl;
	int partNumberSum = 0;
	int gridWidth = input.lines[0].size();
	int gridHeight = input.lines.size();

	bool inNumber = false;
	int numberStart = 0;
	int numberEnd = 0;
	int gearRatiosSum = 0;

	std::map<std::pair<int, int>, std::vector<int>> gearCoords;

	auto parseNumber = [&inNumber, &numberStart, &numberEnd, &gridHeight, &gridWidth, &input, &partNumberSum, &gearCoords](int i, int j)
	{
		inNumber = false;
		numberEnd = j;
		bool partNumber = false;
		int parsedNumber = 0;
		for (int x = numberStart - 1; x < numberEnd + 1; ++x)
		{
			for (int y = i - 1; y < i + 2; ++y)
			{
				if (y != i || x < numberStart || x >= numberEnd)
				{
					if (y >= 0 && y < gridHeight && x >= 0 && x < gridWidth)
					{
						if (input.lines[y][x] != '.' && !(input.lines[y][x] >= '0' && input.lines[y][x] <= '9'))
						{
							if (!partNumber)
							{
								partNumber = true;
								parsedNumber = std::atoi(input.lines[i].substr(numberStart, numberEnd).c_str());
								partNumberSum += parsedNumber;
							}
							if (input.lines[y][x] == '*')
							{
								gearCoords[std::make_pair(x, y)].push_back(parsedNumber);
							}
						}
					}
				}
			}
		}
	};

	for (int i = 0; i < gridHeight; ++i)
	{
		std::string& currLine = input.lines[i];
		for (int j = 0; j < gridWidth; ++j)
		{
			if (input.lines[i][j] >= '0' && input.lines[i][j] <= '9')
			{
				if (!inNumber)
				{
					inNumber = true;
					numberStart = j;
				}
			}
			else if (inNumber)
			{
				parseNumber(i, j);
			}
		}
		if (inNumber)
		{
			parseNumber(i, gridWidth);
		}
	}

	for (auto& gear : gearCoords)
	{
		if (gear.second.size() == 2)
		{
			gearRatiosSum += gear.second[0] * gear.second[1];
		}
	}

	std::cout << "\tPart Number Sum: " << partNumberSum << std::endl;
	std::cout << "\tGear Ratio Sum: " << gearRatiosSum << std::endl;
}

void Day4(InputFile& input)
{
	std::cout << "Day 4:" << std::endl;
	int totalPoints = 0;
	int totalScratchCards = 0;
	std::vector<int> duplicates;
	duplicates.resize(input.lines.size(), 1);
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		size_t pipeIndex = currLine.find('|');
		size_t firstWinningNumStart = currLine.find(':') + 2;
		size_t firstCheckNumStart = pipeIndex + 2;
		std::vector<int> winningNumbers;
		std::vector<int> checkNumbers;
		for (int j = firstWinningNumStart; j < pipeIndex; j += 3) // all numbers are 2 digits.
		{
			winningNumbers.push_back(std::atoi(currLine.substr(j, 2).c_str()));
		}
		for (int j = firstCheckNumStart; j < currLine.size(); j += 3) // all numbers are 2 digits.
		{
			checkNumbers.push_back(std::atoi(currLine.substr(j, 2).c_str()));
		}
		int numMatches = 0;
		for (auto& win : winningNumbers)
		{
			for (auto& check : checkNumbers)
			{
				if (win == check)
				{
					++numMatches;
					break;
				}
			}
		}
		if (numMatches)
		{
			duplicates[i + numMatches] += duplicates[i];
			--numMatches;
			int points = 1;
			while (numMatches)
			{
				points *= 2;
				duplicates[i + numMatches] += duplicates[i];
				--numMatches;
			}
			totalPoints += points;
		}
		totalScratchCards += duplicates[i];
	}

	std::cout << "\tTotal Points: " << totalPoints << std::endl;
	std::cout << "\tTotal Scratch Cards: " << totalScratchCards << std::endl;
}

void Day5(InputFile& input)
{
	std::cout << "Day 5:" << std::endl;

	struct Conversion
	{
		unsigned long long destStart;
		unsigned long long sourceStart;
		unsigned long long numValues;
	};
	struct ValueRange
	{
		int lastIndexConverted;
		unsigned long long minVal;
		unsigned long long numValues;
		bool valid = true;
	};
	std::vector<unsigned long long> currVals;
	std::vector<ValueRange> currRanges;
	std::vector<std::vector<Conversion>> conversions;

	// Parse seeds
	for (int j = 7; j < input.lines[0].size();)
	{
		int nextSpace = std::min(input.lines[0].find(' ', j + 1), input.lines[0].size());
		currVals.push_back(std::atoll(input.lines[0].substr(j, nextSpace).c_str()));
		j = nextSpace;
	}
	for (int i = 0; i < currVals.size(); i += 2)
	{
		currRanges.push_back(ValueRange{-1, currVals[i], currVals[i + 1]});
	}

	// Parse coversions
	int conversionIndex = -1;
	for (int i = 1; i < input.lines.size(); ++i)
	{
		if (input.lines[i].size() <= 5)
		{
			++i;
			++conversionIndex;
			conversions.push_back(std::vector<Conversion>());
			continue;
		}

		std::string& currLine = input.lines[i];
		Conversion range;
		int currSpace = 0;
		int nextSpace = std::min(currLine.find(' ', currSpace + 1), currLine.size());
		range.destStart = std::atoll(currLine.substr(currSpace, nextSpace).c_str());
		currSpace = nextSpace;
		nextSpace = std::min(currLine.find(' ', currSpace + 1), currLine.size());
		range.sourceStart = std::atoll(currLine.substr(currSpace, nextSpace).c_str());
		range.numValues = std::atoll(currLine.substr(nextSpace).c_str());
		conversions[conversionIndex].push_back(range);
	}

	for (int i = 0; i < conversions.size(); ++i)
	{
		for (int j = 0; j < currVals.size(); ++j)
		{
			for (int k = 0; k < conversions[i].size(); ++k)
			{
				Conversion& range = conversions[i][k];
				if (currVals[j] >= range.sourceStart && currVals[j] <= range.sourceStart + range.numValues)
				{
					currVals[j] = currVals[j] - range.sourceStart + range.destStart;
					break;
				}
			}
		}
		for (auto& rangeVal : currRanges)
		{
			for (int k = 0; k < conversions[i].size(); ++k)
			{
				Conversion& conversionRange = conversions[i][k];
				if ((rangeVal.lastIndexConverted < i && rangeVal.valid) &&
					((rangeVal.minVal >= conversionRange.sourceStart && rangeVal.minVal <= conversionRange.sourceStart + conversionRange.numValues) ||
					(rangeVal.minVal + rangeVal.numValues >= conversionRange.sourceStart && rangeVal.minVal + rangeVal.numValues <= conversionRange.sourceStart + conversionRange.numValues)))
				{
					int underflowAmount = conversionRange.sourceStart - rangeVal.minVal;
					int overflowAmount = (rangeVal.minVal + rangeVal.numValues) - (conversionRange.sourceStart + conversionRange.numValues);
					if (underflowAmount > 0)
					{
						ValueRange underflowRange;
						underflowRange.minVal = rangeVal.minVal;
						underflowRange.numValues = underflowAmount;
						underflowRange.lastIndexConverted = i;
						currRanges.push_back(underflowRange);
						rangeVal.minVal += underflowAmount;
						rangeVal.numValues -= underflowAmount;
					}
					if (overflowAmount > 0)
					{
						ValueRange overflowRange;
						overflowRange.minVal = conversionRange.sourceStart + conversionRange.numValues - overflowAmount;
						overflowRange.numValues = overflowAmount;
						overflowRange.lastIndexConverted = i;
						currRanges.push_back(overflowRange);
						rangeVal.numValues -= overflowAmount;
					}
					rangeVal.minVal += conversionRange.destStart - conversionRange.sourceStart;
					rangeVal.lastIndexConverted = i;
					if (rangeVal.numValues == 0)
					{
						rangeVal.valid = false;
					}
					break;
				}
			}
		}
	}

	unsigned long long lowestLocationVal = currVals[0];
	for (unsigned long long& location : currVals)
	{
		if (location < lowestLocationVal)
		{
			lowestLocationVal = location;
		}
	}
	std::cout << "\tLowest Location Value: " << lowestLocationVal << std::endl;
	unsigned long long lowestLocationRange = currRanges.begin()->minVal;
	for (auto& location : currRanges)
	{
		if (location.valid && location.minVal < lowestLocationRange && location.minVal != 0)
		{
			lowestLocationRange = location.minVal;
		}
	}
	std::cout << "\tLowest Location Range (TODO): " << lowestLocationRange << std::endl;
}

void Day6(InputFile& input)
{
	std::cout << "Day 6:" << std::endl;

	std::vector<int> times;
	std::vector<int> distances;
	int nextSpace = 11;
	while (nextSpace < input.lines[0].size() && input.lines[0][nextSpace] == ' ') ++nextSpace;
	for (int i = nextSpace; i < input.lines[0].size();)
	{
		nextSpace = input.lines[0].find(' ', i + 1);
		times.push_back(std::atoi(input.lines[0].substr(i, nextSpace).c_str()));
		i = nextSpace;
		while (i < input.lines[0].size() && input.lines[0][i] == ' ') ++i;
	}
	nextSpace = 11;
	while (nextSpace < input.lines[1].size() && input.lines[1][nextSpace] == ' ') ++nextSpace;
	for (int i = nextSpace; i < input.lines[1].size();)
	{
		nextSpace = input.lines[1].find(' ', i + 1);
		distances.push_back(std::atoi(input.lines[1].substr(i, nextSpace).c_str()));
		i = nextSpace;
		while (i < input.lines[1].size() && input.lines[1][i] == ' ') ++i;
	}

	int winningStrategiesFactor = 1;
	for (int i = 0; i < times.size(); ++i)
	{
		int winningStrategies = 0;
		for (int j = 0; j < times[i]; ++j)
		{
			int msHeld = j;
			int msMove = times[i] - j;
			if (msMove * msHeld > distances[i])
			{
				++winningStrategies;
			}
		}
		winningStrategiesFactor *= winningStrategies;
	}

	std::cout << "\tWinning Strategies Factor: " << winningStrategiesFactor << std::endl;
	
	std::string combinedTimeStr = "";
	std::string combinedDistanceStr = "";
	for (int i = 0; i < times.size(); ++i)
	{
		combinedTimeStr.append(std::to_string(times[i]));
		combinedDistanceStr.append(std::to_string(distances[i]));
	}
	long long combinedTime = std::atoll(combinedTimeStr.c_str());
	long long combinedDistance = std::atoll(combinedDistanceStr.c_str());
	int winningStrategiesCombined = 0;
	for (int i = 0; i < combinedTime; ++i)
	{
		long long msHeld = i;
		long long msMove = combinedTime - i;
		if (msMove * msHeld > combinedDistance)
		{
			++winningStrategiesCombined;
		}
	}

	std::cout << "\tWinning Strategies Combined: " << winningStrategiesCombined << std::endl;
}

void Day7(InputFile& input)
{
	std::cout << "Day 7:" << std::endl;
	const int numCardsPerHand = 5;
	enum Card { c2 = 2, c3, c4, c5, c6, c7, c8, c9, cT, cJ, cQ, cK, cA };
	enum Type { HighCard, OnePair, TwoPair, ThreeofaKind, FullHouse, FourofaKind, FiveofaKind };
	struct Hand
	{
		Card cards[numCardsPerHand];
		int bid;
		Type type;
		bool jokers = false;
		void CalculateType()
		{
			std::map<Card, int> cardCounts;
			for (int i = 0; i < numCardsPerHand; ++i)
			{
				if (cardCounts.find(cards[i]) == cardCounts.end())
				{
					cardCounts.insert(std::make_pair(cards[i], 0));
				}
				++cardCounts[cards[i]];
			}
			if (jokers)
			{
				auto iter = cardCounts.find(Card(1));
				if (iter != cardCounts.end())
				{
					for (auto& cardCount : cardCounts)
					{
						if (cardCount.first != iter->first)
						{
							cardCount.second += iter->second;
						}
					}
				}
			}
			type = HighCard;
			bool hasThree = false;
			bool hasTwo = false;
			for (auto& cardCount : cardCounts)
			{
				if (cardCount.second == 5)
				{
					if (type < FiveofaKind)
					{
						type = FiveofaKind;
					}
				}
				else if (cardCount.second == 4)
				{
					if (type < FourofaKind)
					{
						type = FourofaKind;
					}
				}
				else if (cardCount.second == 3)
				{
					if (hasTwo)
					{
						if (type < FullHouse)
						{
							type = FullHouse;
						}
					}
					else
					{
						if (type < ThreeofaKind)
						{
							type = ThreeofaKind;
						}
					}
					hasThree = true;
				}
				else if (cardCount.second == 2)
				{
					if (hasThree)
					{
						if (type < FullHouse)
						{
							type = FullHouse;
						}
					}
					else if (hasTwo)
					{
						if (type < TwoPair)
						{
							type = TwoPair;
						}
					}
					else
					{
						if (type < OnePair)
						{
							type = OnePair;
						}
					}
					hasTwo = true;
				}
			}
		}

		void EnableJokers(bool _jokers)
		{
			jokers = _jokers;
			for (int i = 0; i < numCardsPerHand; ++i)
			{
				if (_jokers)
				{
					if (cards[i] == Card::cJ)
					{
						cards[i] = Card(1);
					}
				}
				else
				{
					if (cards[i] == 1)
					{
						cards[i] = Card::cJ;
					}
				}
			}
		}

		bool operator<(const Hand& a) const
		{
			if (a.type < type)
			{
				return true;
			}
			else if (a.type > type)
			{
				return false;
			}
			else
			{
				for (int i = 0; i < numCardsPerHand; ++i)
				{
					if (a.cards[i] < cards[i])
					{
						return true;
					}
					else if (a.cards[i] > cards[i])
					{
						return false;
					}
				}
			}
			return false;
		}
	};
	std::vector<Hand> hands;

	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		Hand hand;
		for (int j = 0; j < numCardsPerHand; ++j)
		{
			switch (currLine[j])
			{
			case '2':
			case '3':
			case '4':
			case '5':
			case '6':
			case '7':
			case '8':
			case '9':
				hand.cards[j] = Card(c2 + (currLine[j] - '2'));
				break;
			case 'T':
				hand.cards[j] = Card::cT;
				break;
			case 'J':
				hand.cards[j] = Card::cJ;
				break;
			case 'Q':
				hand.cards[j] = Card::cQ;
				break;
			case 'K':
				hand.cards[j] = Card::cK;
				break;
			case 'A':
				hand.cards[j] = Card::cA;
				break;
			}
		}
		hand.bid = std::atoi(currLine.substr(numCardsPerHand + 1).c_str());
		hand.CalculateType();
		hands.push_back(hand);
	}

	std::sort(hands.begin(), hands.end());

	unsigned long long totalWinnings = 0;
	for (int i = 0; i < hands.size(); ++i)
	{
		totalWinnings += hands[i].bid * (hands.size() - i);
	}

	std::cout << "\tTotal Winnings Jacks: " << totalWinnings << std::endl;

	for (int i = 0; i < hands.size(); ++i)
	{
		hands[i].EnableJokers(true);
		hands[i].CalculateType();
	}
	std::sort(hands.begin(), hands.end());

	totalWinnings = 0;
	for (int i = 0; i < hands.size(); ++i)
	{
		totalWinnings += hands[i].bid * (hands.size() - i);
	}

	std::cout << "\tTotal Winnings Jokers (TODO): " << totalWinnings << std::endl;
}

void Day8(InputFile& input)
{
	std::cout << "Day 8:" << std::endl;

	std::string instructions = input.lines[0];
	struct Node
	{
		std::string name;
		std::string left;
		std::string right;
	};

	std::map<std::string, Node> nodes;
	for (int i = 2; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		Node n;
		n.name = currLine.substr(0, 3);
		n.left = currLine.substr(7, 3);
		n.right = currLine.substr(12, 3);
		nodes.insert(std::make_pair(n.name, n));
	}

	int numSteps = 0;
	Node* currNode = &nodes["AAA"];
	int instructionIndex = 0;
	while (currNode->name != "ZZZ")
	{
		instructionIndex = instructionIndex % instructions.size();
		if (instructions[instructionIndex] == 'R')
		{
			currNode = &nodes[currNode->right];
		}
		else
		{
			currNode = &nodes[currNode->left];
		}
		++instructionIndex;
		++numSteps;
	}

	std::cout << "\tNum Steps Human: " << numSteps << std::endl;

	struct GhostPath
	{
		int distanceBetweenZs = 0;
		std::string startingNode;
		int initialDistance = 0;
		int endInstructionIndex;
	};
	std::vector<GhostPath> startingNodes;
	for (auto& n : nodes)
	{
		if (n.second.name[2] == 'A')
		{
			GhostPath gp;
			gp.startingNode = n.first;
			startingNodes.push_back(gp);
		}
	}

	for (auto& gp : startingNodes)
	{
		int numSteps = 0;
		Node* currNode = &nodes[gp.startingNode];
		int instructionIndex = 0;
		while (currNode->name[2] != 'Z' || gp.distanceBetweenZs == 0)
		{
			instructionIndex = instructionIndex % instructions.size();
			if (instructions[instructionIndex] == 'R')
			{
				currNode = &nodes[currNode->right];
			}
			else
			{
				currNode = &nodes[currNode->left];
			}
			++instructionIndex;
			++numSteps;
			if (currNode->name[2] == 'Z')
			{
				if (gp.initialDistance == 0)
				{
					gp.initialDistance = numSteps;
					gp.endInstructionIndex = instructionIndex;
					numSteps = 0;
				}
				else
				{
					gp.distanceBetweenZs = numSteps;
				}
			}
		}
	}

	long long lcm = instructions.size();
	for (auto& gp : startingNodes)
	{
		long long hcf = lcm;
		long long temp = gp.distanceBetweenZs;
		while (hcf != temp)
		{
			if (hcf > temp)
			{
				hcf -= temp;
			}
			else
			{
				temp -= hcf;
			}
		}
		lcm = (lcm * gp.distanceBetweenZs) / hcf;
	}

	std::cout << "\tNum Steps Ghost: " << lcm << std::endl;
}

void Day9(InputFile& input)
{
	std::cout << "Day 9:" << std::endl;

	std::vector<std::vector<long long>> sequences;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		std::vector<long long> sequence;
		int nextSpace = 0;
		while (nextSpace != std::string::npos)
		{
			int currentSpace = nextSpace;
			nextSpace = currLine.find(' ', currentSpace + 1);
			sequence.push_back(std::atoll(currLine.substr(currentSpace, nextSpace).c_str()));
		}
		sequences.push_back(sequence);
	}

	struct Extrapolate
	{
		static long long run(std::vector<long long>& sequence, bool forwards = true)
		{
			bool allZeroes = true;
			for (auto& val : sequence)
			{
				if (val != 0)
				{
					allZeroes = false;
					break;
				}
			}
			if (allZeroes)
			{
				return 0;
			}
			std::vector<long long> nextSequence;
			for (int i = 0; i < sequence.size() - 1; ++i)
			{
				nextSequence.push_back(sequence[i + 1] - sequence[i]);
			}
			if (forwards)
			{
				return run(nextSequence, forwards) + sequence[sequence.size() - 1];
			}
			else
			{
				return sequence[0] - run(nextSequence, forwards);
			}
		}
	};

	int extrapolatedSum = 0;
	for (auto& sequence : sequences)
	{
		extrapolatedSum += Extrapolate::run(sequence, true);
	}

	std::cout << "\tForward Extrapolated Sum: " << extrapolatedSum << std::endl;

	extrapolatedSum = 0;
	for (auto& sequence : sequences)
	{
		extrapolatedSum += Extrapolate::run(sequence, false);
	}

	std::cout << "\tBackwards Extrapolated Sum: " << extrapolatedSum << std::endl;
}

void Day10(InputFile& input)
{
	std::cout << "Day 10:" << std::endl;

	struct Node
	{
		char shape;
		int adj1X, adj1Y;
		int adj2X, adj2Y;
		int coordX;
		int coordY;
		bool verifiedConnected = false;
	};

	std::map<std::pair<int, int>, Node> nodes;
	int maxX = input.lines[0].size() - 1;
	int maxY = input.lines.size();
	int startX;
	int startY;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		for (int j = 0; j < currLine.size(); ++j)
		{
			if (currLine[j] == '.')
				continue;
			Node n;
			n.coordX = j;
			n.coordY = i;
			n.shape = currLine[j];
			switch (n.shape)
			{
			case '|':
				n.adj1X = j;
				n.adj1Y = i - 1;
				n.adj2X = j;
				n.adj2Y = i + 1;
				break;
			case '-':
				n.adj1X = j + 1;
				n.adj1Y = i;
				n.adj2X = j - 1;
				n.adj2Y = i;
				break;
			case 'L':
				n.adj1X = j;
				n.adj1Y = i - 1;
				n.adj2X = j + 1;
				n.adj2Y = i;
				break;
			case 'J':
				n.adj1X = j;
				n.adj1Y = i - 1;
				n.adj2X = j - 1;
				n.adj2Y = i;
				break;
			case '7':
				n.adj1X = j - 1;
				n.adj1Y = i;
				n.adj2X = j;
				n.adj2Y = i + 1;
				break;
			case 'F':
				n.adj1X = j + 1;
				n.adj1Y = i;
				n.adj2X = j;
				n.adj2Y = i + 1;
				break;
			case 'S':
				startX = j;
				startY = i;
				break;
			}
			nodes.emplace(std::make_pair(j, i), n);
		}
	}

	// Test adjacencies
	while (true)
	{
		bool nodeErased = false;
		for (auto& n : nodes)
		{
			if (n.second.shape != 'S')
			{
				auto pair1 = std::make_pair(n.second.adj1X, n.second.adj1Y);
				auto pair2 = std::make_pair(n.second.adj2X, n.second.adj2Y);
				const auto& node1 = nodes.find(pair1);
				const auto& node2 = nodes.find(pair2);
				if (node1 == nodes.end())
				{
					nodes.erase(n.first);
					nodeErased = true;
				}
				else if (node2 == nodes.end())
				{
					nodes.erase(n.first);
					nodeErased = true;
				}
				else if (node1->second.shape != 'S' && !(
					(node1->second.adj1X == n.first.first && node1->second.adj1Y == n.first.second) ||
					(node1->second.adj2X == n.first.first && node1->second.adj2Y == n.first.second)))
				{
					nodes.erase(n.first);
					nodeErased = true;
				}
				else if (node2->second.shape != 'S' && !(
					(node2->second.adj1X == n.first.first && node2->second.adj1Y == n.first.second) ||
					(node2->second.adj2X == n.first.first && node2->second.adj2Y == n.first.second)))
				{
					nodes.erase(n.first);
					nodeErased = true;
				}
			}
		}
		if (!nodeErased)
		{
			break;
		}
	}

	Node* startNode = &nodes[std::make_pair(startX, startY)];
	startNode->adj1X = -1;
	startNode->adj1Y = -1;
	startNode->adj2X = -1;
	startNode->adj2Y = -1;
	for (int i = -1; i < 2; ++i)
	{
		for (int j = -1; j < 2; ++j)
		{
			if (i == 0 && j == 0)
			{
				continue;
			}
			if (i == 0 || j == 0)
			{
				const auto& n = nodes.find(std::make_pair(startX + j, startY + i));
				if (n != nodes.end())
				{
					if ((n->second.adj1X == startX && n->second.adj1Y == startY) ||
						(n->second.adj2X == startX && n->second.adj2Y == startY))
					{
						if (startNode->adj1X == -1)
						{
							startNode->adj1X = startX + j;
							startNode->adj1Y = startY + i;
						}
						else
						{
							startNode->adj2X = startX + j;
							startNode->adj2Y = startY + i;
						}
					}
				}
			}
		}
	}
	if (
		(startNode->adj1X < startX && startNode->adj2X > startX) ||
		(startNode->adj2X < startX && startNode->adj1X > startX))
	{
		startNode->shape = '-';
	}
	else if (
		(startNode->adj1Y < startY && startNode->adj2Y > startY) ||
		(startNode->adj2Y < startY && startNode->adj1Y > startY))
	{
		startNode->shape = '|';
	}
	else if (
		(startNode->adj1Y < startY && startNode->adj2X > startX) ||
		(startNode->adj2Y < startY && startNode->adj1X > startX))
	{
		startNode->shape = 'L';
	}
	else if (
		(startNode->adj1Y > startY && startNode->adj2X > startX) ||
		(startNode->adj2Y > startY && startNode->adj1X > startX))
	{
		startNode->shape = 'F';
	}
	else if (
		(startNode->adj1Y > startY && startNode->adj2X < startX) ||
		(startNode->adj2Y > startY && startNode->adj1X < startX))
	{
		startNode->shape = '7';
	}
	else if (
		(startNode->adj1Y < startY && startNode->adj2X < startX) ||
		(startNode->adj2Y < startY && startNode->adj1X < startX))
	{
		startNode->shape = 'J';
	}

	std::set<std::pair<int, int>> traversedNodes;
	traversedNodes.insert(std::make_pair(startX, startY));
	int next1X = startNode->adj1X;
	int next1Y = startNode->adj1Y;
	int next2X = startNode->adj2X;
	int next2Y = startNode->adj2Y;
	int prev1X = startX;
	int prev1Y = startY;
	int prev2X = startX;
	int prev2Y = startY;
	while (traversedNodes.find(std::make_pair(next1X, next1Y)) == traversedNodes.end() || traversedNodes.find(std::make_pair(next2X, next2Y)) == traversedNodes.end())
	{
		auto pair1 = std::make_pair(next1X, next1Y);
		auto pair2 = std::make_pair(next2X, next2Y);
		traversedNodes.insert(pair1);
		traversedNodes.insert(pair2);
		if (nodes[pair1].adj1X == prev1X && nodes[pair1].adj1Y == prev1Y)
		{
			prev1X = next1X;
			prev1Y = next1Y;
			next1X = nodes[pair1].adj2X;
			next1Y = nodes[pair1].adj2Y;
		}
		else
		{
			prev1X = next1X;
			prev1Y = next1Y;
			next1X = nodes[pair1].adj1X;
			next1Y = nodes[pair1].adj1Y;
		}
		if (nodes[pair2].adj1X == prev1X && nodes[pair2].adj1Y == prev1Y)
		{
			prev2X = next2X;
			prev2Y = next2Y;
			next2X = nodes[pair2].adj2X;
			next2Y = nodes[pair2].adj2Y;
		}
		else
		{
			prev2X = next2X;
			prev2Y = next2Y;
			next2X = nodes[pair2].adj1X;
			next2Y = nodes[pair2].adj1Y;
		}
	}

	std::vector<std::string> updatedMap;
	for (int i = 0; i < maxY + 1; ++i)
	{
		updatedMap.push_back(std::string(maxX + 1, '.'));
	}

	for (auto& n : traversedNodes)
	{
		updatedMap[n.second][n.first] = nodes.find(n)->second.shape;
	}

	int numInLoop = 0;
	// Detect in/out of loop.
	for (int i = 0; i < updatedMap.size(); ++i)
	{
		for (int j = 0; j < updatedMap[i].size(); ++j)
		{
			if (updatedMap[i][j] == '.')
			{
				// Count the amount of crosses in one direction.
				int numCrosses = 0;
				for (int k = i; k >= 0; --k)
				{
					switch (updatedMap[k][j])
					{
					case '-':
						numCrosses += 2;
						break;
					case 'F':
					case 'J':
						numCrosses += 1;
						break;
					case '7':
					case 'L':
						numCrosses -= 1;
						break;
					}
				}
				if ((numCrosses / 2) % 2 != 0)
				{
					++numInLoop;
					updatedMap[i][j] = 'I';
				}
			}
		}
	}

	int numSteps = traversedNodes.size() / 2;
	std::cout << "\tMaximum Steps: " << numSteps << std::endl;
	std::cout << "\tSpaces Inside Loop: " << numInLoop << std::endl;
}

void Day11(InputFile& input)
{
	std::cout << "Day 11:" << std::endl;

	std::vector<int> emptyRows;
	std::vector<int> emptyColumns;
	std::vector<std::pair<int, int>> galaxies;

	int numRows = input.lines.size();
	int numColumns = input.lines[0].size();

	for (int i = 0; i < numRows; ++i)
	{
		emptyRows.push_back(i);
	}

	for (int i = 0; i < numColumns; ++i)
	{
		emptyColumns.push_back(i);
	}

	for (int i = 0; i < numRows; ++i)
	{
		std::string& currLine = input.lines[i];
		for (int j = 0; j < numColumns; ++j)
		{
			if (currLine[j] == '#')
			{
				galaxies.push_back(std::make_pair(j, i));
				for (auto iter = emptyRows.begin(); iter != emptyRows.end(); ++iter)
				{
					if (*iter == i)
					{
						emptyRows.erase(iter);
						break;
					}
				}
				for (auto iter = emptyColumns.begin(); iter != emptyColumns.end(); ++iter)
				{
					if (*iter == j)
					{
						emptyColumns.erase(iter);
						break;
					}
				}
			}
		}
	}

	int maxAddRows = 0;
	int maxAddColumns = 0;
	std::vector<std::pair<long long, long long>> galaxiesPt2;
	for (auto galaxyIter = galaxies.begin(); galaxyIter != galaxies.end(); ++galaxyIter)
	{
		int addRows = 0;
		int addColumns = 0;
		for (int i = 0; i < emptyRows.size(); ++i)
		{
			if (emptyRows[i] < galaxyIter->second)
			{
				++addRows;
			}
			else
			{
				break;
			}
		}
		for (int i = 0; i < emptyColumns.size(); ++i)
		{
			if (emptyColumns[i] < galaxyIter->first)
			{
				++addColumns;
			}
			else
			{
				break;
			}
		}
		galaxiesPt2.push_back(std::make_pair(galaxyIter->first + (addColumns * (1000000 - 1)), galaxyIter->second + (addRows * (1000000 - 1))));
		galaxyIter->first += addColumns;
		galaxyIter->second += addRows;
		maxAddColumns = std::max(addColumns, maxAddColumns);
		maxAddRows = std::max(addRows, maxAddRows);
	}
	numColumns += maxAddColumns;
	numRows += maxAddRows;

	long long totalDistance = 0;
	for (int i = 0; i < galaxies.size(); ++i)
	{
		for (int j = i + 1; j < galaxies.size(); ++j)
		{
			totalDistance += abs(galaxies[i].first - galaxies[j].first) + abs(galaxies[i].second - galaxies[j].second);
		}
	}
	std::cout << "\tTotal Distance 1: " << totalDistance << std::endl;

	totalDistance = 0;
	for (int i = 0; i < galaxiesPt2.size(); ++i)
	{
		for (int j = i + 1; j < galaxiesPt2.size(); ++j)
		{
			totalDistance += abs(galaxiesPt2[i].first - galaxiesPt2[j].first) + abs(galaxiesPt2[i].second - galaxiesPt2[j].second);
		}
	}
	std::cout << "\tTotal Distance 2: " << totalDistance << std::endl;
}

void Day12(InputFile& input)
{
	std::cout << "Day 12:" << std::endl;
	unsigned long long totalValidConfigs = 0;
	unsigned long long totalValidConfigsUnfolded = 0;

	std::unordered_map<std::string, unsigned long long> cache;

	struct memo
	{
		static unsigned long long countArrangements(std::string condition, std::vector<int> backup, std::unordered_map<std::string, unsigned long long>& cache)
		{
			std::string cacheLookup = condition;
			for (int i = 0; i < backup.size(); ++i)
			{
				cacheLookup += std::to_string(backup[i]) + ',';
			}
			if (cache.find(cacheLookup) != cache.end())
			{
				return cache[cacheLookup];
			}

			if (condition.size() == 0)
			{
				if (backup.size() == 0)
				{
					cache[cacheLookup] = 1;
					return 1;
				}
				else
				{
					cache[cacheLookup] = 0;
					return 0;
				}
			}
			if (backup.size() == 0)
			{
				if (condition.find('#') != std::string::npos)
				{
					cache[cacheLookup] = 0;
					return 0;
				}
				else
				{
					cache[cacheLookup] = 1;
					return 1;
				}
			}

			unsigned long long numArrangements = 0;
			if (condition[0] == '.' || condition[0] == '?')
			{
				numArrangements += countArrangements(condition.substr(1), backup, cache);
			}
			if (condition[0] == '#' || condition[0] == '?')
			{
				if (backup[0] <= condition.size() && condition.find('.') >= backup[0] && (backup[0] == condition.size() || condition[backup[0]] != '#'))
				{
					std::vector<int> nextBackup = backup;
					nextBackup.erase(nextBackup.begin());
					numArrangements += countArrangements(condition.substr(backup[0] + 1), nextBackup, cache);
				}
			}

			
			cache[cacheLookup] = numArrangements;
			return numArrangements;
		}
	};

	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		int spaceIndex = currLine.find(' ');
		std::string conditionRecord = currLine.substr(0, spaceIndex);
		std::vector<int> backupNumbers;
		int commaIndex = spaceIndex;
		while (commaIndex != std::string::npos)
		{
			spaceIndex = commaIndex + 1;
			commaIndex = currLine.find(',', spaceIndex);
			backupNumbers.push_back(std::atoi(currLine.substr(spaceIndex, commaIndex).c_str()));
		}
		totalValidConfigs += memo::countArrangements(conditionRecord + '.', backupNumbers, cache);
		std::string conditionRecordUnfolded = conditionRecord;
		std::vector<int> backupNumbersUnfolded = backupNumbers;
		for (int i = 0; i < 4; ++i)
		{
			conditionRecordUnfolded += '?' + conditionRecord;
			for (int j = 0; j < backupNumbers.size(); ++j)
			{
				backupNumbersUnfolded.push_back(backupNumbers[j]);
			}
		}
		totalValidConfigsUnfolded += memo::countArrangements(conditionRecordUnfolded + '.', backupNumbersUnfolded, cache);
	}

	std::cout << "\tTotal Arrangements: " << totalValidConfigs << std::endl;
	std::cout << "\tTotal Arrangements Unfolded: " << totalValidConfigsUnfolded << std::endl;
}

void Day13(InputFile& input)
{
	std::cout << "Day 13:" << std::endl;

	std::vector<std::vector<std::string>> patterns;
	patterns.push_back(std::vector<std::string>());

	int patternIndex = 0;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		if (currLine.size() < 2)
		{
			++patternIndex;
			patterns.push_back(std::vector<std::string>());
			continue;
		}
		patterns[patternIndex].push_back(currLine);
	}

	int numRows = 0;
	int numColumns = 0;
	int numRowsSmudged = 0;
	int numColumnsSmudged = 0;

	auto calculateReflection = [](const std::vector<std::string>& pattern, int& numRows, int& numColumns, bool exclude, bool& excludeHorizontal, int& excludeIndex) -> bool
		{
			for (int i = 0; i < pattern.size() - 1; ++i)
			{
				if (pattern[i] == pattern[i + 1] && (!exclude || !excludeHorizontal || excludeIndex != i))
				{
					bool validReflection = true;
					for (int j = 1; i - j >= 0 && i + j + 1 < pattern.size(); ++j)
					{
						if (pattern[i - j] != pattern[i + j + 1])
						{
							validReflection = false;
							break;
						}
					}
					if (validReflection)
					{
						numRows += i + 1;
						excludeHorizontal = true;
						excludeIndex = i;
						return true;
					}
				}
			}

			int patternWidth = pattern[0].size();
			std::vector<std::string> rotated;
			for (int i = 0; i < patternWidth; ++i)
			{
				rotated.push_back(std::string(pattern.size(), '.'));
				for (int j = 0; j < pattern.size(); ++j)
				{
					rotated[i][j] = pattern[j][i];
				}
			}
			for (int i = 0; i < rotated.size() - 1; ++i)
			{
				if (rotated[i] == rotated[i + 1] && (!exclude || excludeHorizontal || excludeIndex != i))
				{
					bool validReflection = true;
					for (int j = 1; i - j >= 0 && i + j + 1 < rotated.size(); ++j)
					{
						if (rotated[i - j] != rotated[i + j + 1])
						{
							validReflection = false;
							break;
						}
					}
					if (validReflection)
					{
						numColumns += i + 1;
						excludeHorizontal = false;
						excludeIndex = i;
						return true;
					}
				}
			}
			return false;
		};

	for (patternIndex = 0; patternIndex < patterns.size(); ++patternIndex)
	{
		int excludeIndex;
		bool excludeHorizontal;
		calculateReflection(patterns[patternIndex], numRows, numColumns, false, excludeHorizontal, excludeIndex);
		std::vector<std::string> patternCopy = patterns[patternIndex];
		bool smudged = false;
		for (int i = 0; i < patterns[patternIndex].size() && !smudged; ++i)
		{
			for (int j = 0; j < patterns[patternIndex][0].size() && !smudged; ++j)
			{
				if (patternCopy[i][j] == '.')
				{
					patternCopy[i][j] = '#';
				}
				else
				{
					patternCopy[i][j] = '.';
				}
				if (calculateReflection(patternCopy, numRowsSmudged, numColumnsSmudged, true, excludeHorizontal, excludeIndex))
				{
					smudged = true;
				}
				if (patternCopy[i][j] == '.')
				{
					patternCopy[i][j] = '#';
				}
				else
				{
					patternCopy[i][j] = '.';
				}
			}
		}
	}

	std::cout << "\tSummarized Notes: " << numRows * 100 + numColumns << std::endl;
	std::cout << "\tDesmudged: " << numRowsSmudged * 100 + numColumnsSmudged << std::endl;
}

void Day14(InputFile& input)
{
	std::cout << "Day 14:" << std::endl;

	std::vector<std::string> grid;

	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		grid.push_back(currLine);
	}

	auto RollNorth = [&grid]()
		{
			for (int i = 0; i < grid.size(); ++i)
			{
				for (int j = 0; j < grid[i].size(); ++j)
				{
					if (grid[i][j] == 'O')
					{
						for (int k = i - 1; k >= 0; --k)
						{
							if (grid[k][j] == '.')
							{
								grid[k][j] = 'O';
								grid[k + 1][j] = '.';
							}
							else
							{
								break;
							}
						}
					}
				}
			}
		};

	auto RollWest = [&grid]()
		{
			for (int i = 0; i < grid.size(); ++i)
			{
				for (int j = 0; j < grid[i].size(); ++j)
				{
					if (grid[i][j] == 'O')
					{
						for (int k = j - 1; k >= 0; --k)
						{
							if (grid[i][k] == '.')
							{
								grid[i][k] = 'O';
								grid[i][k + 1] = '.';
							}
							else
							{
								break;
							}
						}
					}
				}
			}
		};

	auto RollSouth = [&grid]()
		{
			for (int i = grid.size() - 1; i >= 0; --i)
			{
				for (int j = 0; j < grid[i].size(); ++j)
				{
					if (grid[i][j] == 'O')
					{
						for (int k = i + 1; k < grid.size(); ++k)
						{
							if (grid[k][j] == '.')
							{
								grid[k][j] = 'O';
								grid[k - 1][j] = '.';
							}
							else
							{
								break;
							}
						}
					}
				}
			}
		};

	auto RollEast = [&grid]()
		{
			for (int i = 0; i < grid.size(); ++i)
			{
				for (int j = grid[i].size() - 1; j >= 0; --j)
				{
					if (grid[i][j] == 'O')
					{
						for (int k = j + 1; k < grid[i].size(); ++k)
						{
							if (grid[i][k] == '.')
							{
								grid[i][k] = 'O';
								grid[i][k - 1] = '.';
							}
							else
							{
								break;
							}
						}
					}
				}
			}
		};

	std::map<unsigned long long, std::vector<std::string>> cache;
	unsigned long long numCycles = 0;
	auto CheckCache = [&cache, &grid, &numCycles]() -> unsigned long long
		{
			for (auto g : cache)
			{
				bool same = true;
				for (int i = 0; i < g.second.size() && same; ++i)
				{
					for (int j = 0; j < g.second[i].size() && same; ++j)
					{
						if (g.second[i][j] != grid[i][j])
						{
							same = false;
						}
					}
				}
				if (same)
				{
					return g.first;
				}
			}
			cache[numCycles] = grid;
			return 0;
		};

	CheckCache();
	RollNorth();
	unsigned long long totalLoad = 0;
	for (int i = 0; i < grid.size(); ++i)
	{
		for (int j = 0; j < grid[i].size(); ++j)
		{
			if (grid[i][j] == 'O')
			{
				totalLoad += (grid.size() - i);
			}
		}
	}

	std::cout << "\tTotal Load North: " << totalLoad << std::endl;
	RollWest();
	RollSouth();
	RollEast();
	++numCycles;
	unsigned long long repeatedCycle = 0;
	while (!(repeatedCycle = CheckCache()))
	{
		RollNorth();
		RollWest();
		RollSouth();
		RollEast();
		++numCycles;
	}

	unsigned long long totalCycles = 1000000000 - repeatedCycle;
	unsigned long long repeatInterval = numCycles - repeatedCycle;
	unsigned long long numRepeats = totalCycles / repeatInterval;
	unsigned long long numCyclesInRepeat = numRepeats * repeatInterval;
	unsigned long long remainder = totalCycles - numCyclesInRepeat + repeatedCycle;
	totalLoad = 0;
	for (int i = 0; i < grid.size(); ++i)
	{
		for (int j = 0; j < grid[i].size(); ++j)
		{
			if (cache[remainder][i][j] == 'O')
			{
				totalLoad += (grid.size() - i);
			}
		}
	}
	std::cout << "\tTotal Load After Spin Cycle: " << totalLoad << std::endl;
}

void Day15(InputFile& input)
{
	std::cout << "Day 15:" << std::endl;

	struct Lens
	{
		std::string label;
		int focalLength;
	};

	struct Box
	{
		std::vector<Lens> lenses;
	};

	std::vector<Box> boxes(256, Box());

	std::string line = input.lines[0] + ',';
	int currComma = 0;
	int nextComma = line.find(',');
	unsigned long long totalVals = 0;
	for (; nextComma < line.size(); currComma = nextComma + 1, nextComma = line.find(',', currComma))
	{
		unsigned long long currVal = 0;
		unsigned long long boxID = 0;
		int opIdx = 0;
		std::string label = "";
		for (int i = currComma; i < nextComma; ++i)
		{
			if (line[i] == '-' || line[i] == '=')
			{
				opIdx = i;
				boxID = currVal;
				label = line.substr(currComma, opIdx - currComma);
			}
			currVal += line[i];
			currVal *= 17;
			currVal %= 256;
		}
		totalVals += currVal;
		if (line[opIdx] == '-')
		{
			for (auto iter = boxes[boxID].lenses.begin(); iter != boxes[boxID].lenses.end(); ++iter)
			{
				if (iter->label == label)
				{
					boxes[boxID].lenses.erase(iter);
					break;
				}
			}
		}
		else if (line[opIdx] == '=')
		{
			bool swapped = false;
			for (int i = 0; i < boxes[boxID].lenses.size(); ++i)
			{
				if (boxes[boxID].lenses[i].label == label)
				{
					swapped = true;
					boxes[boxID].lenses[i].focalLength = line[opIdx + 1] - '0';
				}
			}
			if (!swapped)
			{
				Lens lens;
				lens.label = label;
				lens.focalLength = line[opIdx + 1] - '0';
				boxes[boxID].lenses.push_back(lens);
			}
		}
	}

	std::cout << "\tResults Sum: " << totalVals << std::endl;

	unsigned long long totalFocusingPower = 0;
	for (int i = 0; i < boxes.size(); ++i)
	{
		for (int j = 0; j < boxes[i].lenses.size(); ++j)
		{
			unsigned long long focusingPower = i + 1;
			focusingPower *= j + 1;
			focusingPower *= boxes[i].lenses[j].focalLength;
			totalFocusingPower += focusingPower;
		}
	}
	std::cout << "\tTotal Focusing Power: " << totalFocusingPower << std::endl;
}

void Day16(InputFile& input)
{
	std::cout << "Day 16:" << std::endl;

	struct Cell
	{
		char type = '.';
		bool energized = false;
		bool travelled[4] = { false };
	};

	std::vector<std::vector<Cell>> grid;

	for (int i = 0; i < input.lines.size(); ++i)
	{
		grid.push_back(std::vector<Cell>());
		std::string& currLine = input.lines[i];
		for (int j = 0; j < currLine.size(); ++j)
		{
			Cell c;
			c.type = currLine[j];
			grid[i].push_back(c);
		}
	}

	struct Beam
	{
		int x;
		int y;
		int direction; // right = 0, down = 1, left = 2, up = 3
	};

	auto FireBeam = [](Beam& startingBeam, std::vector<std::vector<Cell>> grid) -> int
		{
			std::vector<Beam> beams;
			beams.push_back(startingBeam);
			while (!beams.empty())
			{
				Beam& b = *beams.begin();
				switch (b.direction)
				{
				case 0:
					++b.x;
					break;
				case 1:
					++b.y;
					break;
				case 2:
					--b.x;
					break;
				case 3:
					--b.y;
					break;
				}
				if ((b.x < 0 || b.y < 0 || b.x >= grid[0].size() || b.y >= grid.size()) ||
					(grid[b.y][b.x].energized && grid[b.y][b.x].travelled[b.direction]))
				{
					beams.erase(beams.begin());
					continue;
				}
				grid[b.y][b.x].energized = true;
				grid[b.y][b.x].travelled[b.direction] = true;
				switch (grid[b.y][b.x].type)
				{
				case '/':
					switch (b.direction)
					{
					case 0:
						b.direction = 3;
						break;
					case 1:
						b.direction = 2;
						break;
					case 2:
						b.direction = 1;
						break;
					case 3:
						b.direction = 0;
						break;
					}
					break;
				case '\\':
					switch (b.direction)
					{
					case 0:
						b.direction = 1;
						break;
					case 1:
						b.direction = 0;
						break;
					case 2:
						b.direction = 3;
						break;
					case 3:
						b.direction = 2;
						break;
					}
					break;
				case '-':
					if (b.direction % 2 == 1)
					{
						b.direction = 0;
						Beam nb = {};
						nb.direction = 2;
						nb.x = b.x;
						nb.y = b.y;
						beams.push_back(nb);
					}
					break;
				case '|':
					if (b.direction % 2 == 0)
					{
						b.direction = 1;
						Beam nb = {};
						nb.direction = 3;
						nb.x = b.x;
						nb.y = b.y;
						beams.push_back(nb);
					}
					break;
				default:
					break;
				}
			}

			int totalEnergized = 0;
			for (int i = 0; i < grid.size(); ++i)
			{
				for (int j = 0; j < grid[i].size(); ++j)
				{
					if (grid[i][j].energized)
					{
						++totalEnergized;
					}
				}
			}
			return totalEnergized;
		};

	Beam startingBeam;
	startingBeam.x = -1;
	startingBeam.y = 0;
	startingBeam.direction = 0;
	int maxEnergized = FireBeam(startingBeam, grid);

	std::cout << "\tEnergized Cells: " << maxEnergized << std::endl;

	startingBeam.x = grid[0].size();
	startingBeam.y = 0;
	startingBeam.direction = 2;
	maxEnergized = std::max(maxEnergized, FireBeam(startingBeam, grid));

	for (int i = 1; i < grid.size(); ++i)
	{
		startingBeam.x = -1;
		startingBeam.y = i;
		startingBeam.direction = 0;
		maxEnergized = std::max(maxEnergized, FireBeam(startingBeam, grid));

		startingBeam.x = grid[0].size();
		startingBeam.direction = 2;
		maxEnergized = std::max(maxEnergized, FireBeam(startingBeam, grid));
	}

	for (int i = 1; i < grid[0].size(); ++i)
	{
		startingBeam.x = i;
		startingBeam.y = 0;
		startingBeam.direction = 1;
		maxEnergized = std::max(maxEnergized, FireBeam(startingBeam, grid));

		startingBeam.y = grid[0].size();
		startingBeam.direction = 3;
		maxEnergized = std::max(maxEnergized, FireBeam(startingBeam, grid));
	}

	std::cout << "\tMaximum Energized Cells: " << maxEnergized << std::endl;
}
//#pragma optimize("", off)
void Day17(InputFile& input)
{
	std::cout << "Day 17:" << std::endl;

	struct Cell
	{
		int heatLoss = 0;
		int visitedCount = 0;
		int leastHeatLoss = INT_MAX;
	};

	std::vector<std::vector<Cell>> cells;

	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		cells.push_back(std::vector<Cell>());
		for (int j = 0; j < currLine.size(); ++j)
		{
			Cell c = {};
			c.heatLoss = currLine[j] - '0';
			cells[i].push_back(c);
		}
	}

	struct Path
	{
		unsigned long long totalHeatLoss = 0;
		int x = 0;
		int y = 0;
		int currentLine = 1;
		int currentDirection = 0; // right = 0, down = 1, left = 2, up = 3
		//std::vector<int> losses;
	};

	std::vector<Path> openPaths;
	openPaths.push_back(Path());

	while (!openPaths.empty())
	{
		Path& p = openPaths[0];
		if (p.x < 0 || p.x >= cells[0].size() || p.y < 0 || p.y >= cells.size() || p.currentLine > 3)
		{
			openPaths.erase(openPaths.begin());
			continue;
		}
		if (p.x != 0 || p.y != 0)
		{
			p.totalHeatLoss += cells[p.y][p.x].heatLoss;
			//p.losses.push_back(cells[p.y][p.x].heatLoss);
		}
		if (cells[p.y][p.x].leastHeatLoss < p.totalHeatLoss && cells[p.y][p.x].leastHeatLoss + 2 > p.totalHeatLoss)
		{
			openPaths.push_back(p);
			openPaths.erase(openPaths.begin());
			continue;
		}
		if (cells[p.y][p.x].leastHeatLoss + 2 < p.totalHeatLoss)
		{
			openPaths.erase(openPaths.begin());
			continue;
		}
		if (cells[p.y][p.x].leastHeatLoss > p.totalHeatLoss)
		{
			cells[p.y][p.x].leastHeatLoss = p.totalHeatLoss;
		}

		if (p.x == cells[0].size() - 1 && p.y == cells.size() - 1)
		{
			int x = 5;
		}

		++p.currentLine;
		Path left;
		left.currentDirection = (p.currentDirection + 3) % 4;
		left.x = p.x;
		left.y = p.y;
		left.totalHeatLoss = p.totalHeatLoss;
		left.currentLine = 1;
		//left.losses = p.losses;
		Path right;
		right.currentDirection = (p.currentDirection + 1) % 4;
		right.x = p.x;
		right.y = p.y;
		right.totalHeatLoss = p.totalHeatLoss;
		right.currentLine = 1;
		//right.losses = p.losses;
		switch (p.currentDirection)
		{
		case 0:
			++p.x;
			--left.y;
			++right.y;
			break;
		case 1:
			++p.y;
			++left.x;
			--right.x;
			break;
		case 2:
			--p.x;
			++left.y;
			--right.y;
			break;
		case 3:
			--p.y;
			--left.x;
			++right.x;
			break;
		}
		openPaths[0] = p;
		openPaths.push_back(left);
		openPaths.push_back(right);
	}

	std::cout << "\tLowest Heat Loss: " << cells[cells.size() - 1][cells[0].size() - 1].leastHeatLoss << std::endl;
}
//#pragma optimize("", on)
int main(int argc, char* argv)
{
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

	int fileIndex = 0;
	Day1(inputFiles[fileIndex++]);
	Day2(inputFiles[fileIndex++]);
	Day3(inputFiles[fileIndex++]);
	Day4(inputFiles[fileIndex++]);
	Day5(inputFiles[fileIndex++]);
	Day6(inputFiles[fileIndex++]);
	Day7(inputFiles[fileIndex++]);
	Day8(inputFiles[fileIndex++]);
	Day9(inputFiles[fileIndex++]);
	Day10(inputFiles[fileIndex++]);
	Day11(inputFiles[fileIndex++]);
	Day12(inputFiles[fileIndex++]);
	Day13(inputFiles[fileIndex++]);
	Day14(inputFiles[fileIndex++]);
	Day15(inputFiles[fileIndex++]);
	Day16(inputFiles[fileIndex++]);
	Day17(inputFiles[fileIndex++]);
	//Day18(inputFiles[fileIndex++]);
	//Day19(inputFiles[fileIndex++]);
	//Day20(inputFiles[fileIndex++]);
	//Day21(inputFiles[fileIndex++]);
	//Day22(inputFiles[fileIndex++]);
	//Day23(inputFiles[fileIndex++]);
	//Day24(inputFiles[fileIndex++]);
	//Day25(inputFiles[fileIndex++]);

	std::system("pause");
	return 0;
}