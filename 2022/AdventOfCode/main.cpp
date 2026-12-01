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

struct InputFile
{
	std::vector<std::string> lines;
};

void Day1(InputFile& input)
{
	std::cout << "Day 1:" << std::endl;
	std::vector<int> allValues;
	int currVal = 0;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		if (currLine.size() > 2)
		{
			char* end;
			long lineVal = std::strtol(currLine.c_str(), &end, 0);
			currVal += lineVal;
		}
		else
		{
			allValues.push_back(currVal);
			currVal = 0;
		}
	}

	std::sort(allValues.begin(), allValues.end(), std::greater<int>());
	std::cout << "\tHighest value: " << allValues[0] << std::endl;
	std::cout << "\tTop 3 Total: " << allValues[0] + allValues[1] + allValues[2] << std::endl;
}

void Day2(InputFile& input)
{
	std::cout << "Day 2:" << std::endl;
	int totalVal = 0;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		char opponentMove = currLine[0];
		char myMove = currLine[2];
		char winIfOpponentChose = 0;
		char drawIfOpponentChose = 0;
		switch (myMove)
		{
		case 'X':
			totalVal += 1;
			winIfOpponentChose = 'C';
			drawIfOpponentChose = 'A';
			break;
		case 'Y':
			totalVal += 2;
			winIfOpponentChose = 'A';
			drawIfOpponentChose = 'B';
			break;
		case 'Z':
			totalVal += 3;
			winIfOpponentChose = 'B';
			drawIfOpponentChose = 'C';
			break;
		}
		if (opponentMove == winIfOpponentChose)
		{
			totalVal += 6;
		}
		else if (opponentMove == drawIfOpponentChose)
		{
			totalVal += 3;
		}
	}
	std::cout << "\tTotal Score: " << totalVal << std::endl;
	totalVal = 0;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		char opponentMove = currLine[0];
		char myMove = currLine[2];
		switch (myMove)
		{
		case 'X':
			totalVal += (((opponentMove - 'A') + 2) % 3) + 1;
			break;
		case 'Y':
			totalVal += (opponentMove - 'A') + 4;
			break;
		case 'Z':
			totalVal += (((opponentMove - 'A') + 1) % 3) + 7;
			break;
		}
	}
	std::cout << "\tTotal Score: " << totalVal << std::endl;
}

void Day3(InputFile& input)
{
	std::cout << "Day 3:" << std::endl;
	int sumPriorities = 0;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		int totalBagSize = currLine.size();
		int compartmentSize = totalBagSize / 2;
		std::set<char> encounteredChars;
		for (int j = 0; j < compartmentSize; ++j)
		{
			encounteredChars.insert(currLine[j]);
		}
		for (int j = compartmentSize; j < totalBagSize; ++j)
		{
			auto findIter = encounteredChars.find(currLine[j]);
			if (findIter != encounteredChars.end())
			{
				encounteredChars.erase(findIter);
				if (currLine[j] >= 'a')
				{
					sumPriorities += (currLine[j] - 'a' + 1);
				}
				else
				{
					sumPriorities += (currLine[j] - 'A' + 27);
				}
			}
		}
	}
	std::cout << "\tPriority Sum: " << sumPriorities << std::endl;
	sumPriorities = 0;
	std::set<char> potentialBadges[2];
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		int indexWithinGroup = i % 3;
		if (indexWithinGroup == 0)
		{
			for (int j = 0; j < 2; ++j)
			{
				potentialBadges[j].clear();
			}

			for (int j = 0; j < currLine.size(); ++j)
			{
				potentialBadges[indexWithinGroup].insert(currLine[j]);
			}
		}
		else
		{
			for (int j = 0; j < currLine.size(); ++j)
			{
				auto findIter = potentialBadges[indexWithinGroup - 1].find(currLine[j]);
				if (findIter != potentialBadges[indexWithinGroup - 1].end())
				{
					if (indexWithinGroup == 2)
					{
						if (currLine[j] >= 'a')
						{
							sumPriorities += (currLine[j] - 'a' + 1);
						}
						else
						{
							sumPriorities += (currLine[j] - 'A' + 27);
						}
						break;
					}
					else
					{
						potentialBadges[indexWithinGroup].insert(currLine[j]);
					}
				}
			}
		}
	}
	std::cout << "\tGroup Sum: " << sumPriorities << std::endl;
}

void Day4(InputFile& input)
{
	std::cout << "Day 4:" << std::endl;
	int numFullyOverlapping = 0;
	int numPartiallyOverlapping = 0;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		auto commaIndex = currLine.find(',');
		std::string assignmentA = currLine.substr(0, commaIndex);
		std::string assignmentB = currLine.substr(commaIndex + 1);

		auto dashIndex = assignmentA.find('-');
		std::string minAStr = assignmentA.substr(0, dashIndex);
		std::string maxAStr = assignmentA.substr(dashIndex + 1);
		dashIndex = assignmentB.find('-');
		std::string minBStr = assignmentB.substr(0, dashIndex);
		std::string maxBStr = assignmentB.substr(dashIndex + 1);

		char* end;
		int minA = std::strtol(minAStr.c_str(), &end, 0);
		int maxA = std::strtol(maxAStr.c_str(), &end, 0);
		int minB = std::strtol(minBStr.c_str(), &end, 0);
		int maxB = std::strtol(maxBStr.c_str(), &end, 0);

		if ((minA <= minB && maxA >= maxB) || (minB <= minA && maxB >= maxA))
		{
			++numFullyOverlapping;
			++numPartiallyOverlapping;
		}
		else if ((minB >= minA && minB <= maxA) || (maxB >= minA && maxB <= maxA) || (minA >= minB && minA <= maxB) || (maxA >= minB && maxA <= maxB))
		{
			++numPartiallyOverlapping;
		}
	}
	std::cout << "\tTotal Full Overlaps: " << numFullyOverlapping << std::endl;
	std::cout << "\tTotal Partial Overlaps: " << numPartiallyOverlapping << std::endl;
}

void Day5(InputFile& input)
{
	std::cout << "Day 5" << std::endl;
	std::vector<std::stack<char>> stacksP1;
	std::vector<std::stack<char>> stacksP2;

	int diagramEndLine = 0;
	int procedureStartLine = 0;

	// how many lines does the ASCII diagram take?
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		if (currLine.size() == 0)
		{
			diagramEndLine = i - 2;
			procedureStartLine = i + 1;
			break;
		}
	}

	int numCharsPerDiagramRow = input.lines[diagramEndLine].size();
	int numStacks = std::count(input.lines[diagramEndLine].begin(), input.lines[diagramEndLine].end(), '[');

	// populate stacks column-wise and bottom-up.
	for (int j = 1; j < numCharsPerDiagramRow; j += 4)
	{
		std::stack<char> currStack;
		for (int i = diagramEndLine; i >= 0; --i)
		{
			char currChar = input.lines[i][j];
			if (currChar != ' ')
			{
				currStack.push(currChar);
			}
		}
		stacksP1.push_back(currStack);
		stacksP2.push_back(currStack);
	}

	// Run the procedure now
	for (int i = procedureStartLine; i < input.lines.size(); ++i)
	{
		std::string currLine = input.lines[i].substr(5);	// leave out the "move" at the beginning of every line.
		int space1 = currLine.find(' ');					// between first number and "from"
		int space2 = currLine.find(' ', space1 + 1);		// between "from" and second number
		int space3 = currLine.find(' ', space2 + 1);		// between second number and "to"
		int space4 = currLine.find(' ', space3 + 1);		// between "to" and last number

		char* end;
		int numCratesToMove = std::strtol(currLine.substr(0, space1).c_str(), &end, 0);
		int stackFrom = std::strtol(currLine.substr(space2 + 1, space3 - space2).c_str(), &end, 0) - 1;
		int stackTo = std::strtol(currLine.substr(space4 + 1).c_str(), &end, 0) - 1;

		std::stack<char> tempStack;
		for (int j = 0; j < numCratesToMove; ++j)
		{
			stacksP1[stackTo].push(stacksP1[stackFrom].top());
			tempStack.push(stacksP2[stackFrom].top());
			stacksP1[stackFrom].pop();
			stacksP2[stackFrom].pop();
		}
		while (!tempStack.empty())
		{
			stacksP2[stackTo].push(tempStack.top());
			tempStack.pop();
		}
	}

	std::string allTopsP1;
	for (int i = 0; i < stacksP1.size(); ++i)
	{
		allTopsP1.push_back(stacksP1[i].top());
	}
	std::string allTopsP2;
	for (int i = 0; i < stacksP2.size(); ++i)
	{
		allTopsP2.push_back(stacksP2[i].top());
	}
	std::cout << "\tPart 1 Stack Tops: " << allTopsP1 << std::endl;
	std::cout << "\tPart 2 Stack Tops: " << allTopsP2 << std::endl;
}

void Day6(InputFile& input)
{
	std::cout << "Day 6" << std::endl;
	std::string dataBuffer = input.lines[0];
	int sizeMarker = 4;
	int firstPacketMarkerIndex = 0;
	for (int i = sizeMarker - 1; i < dataBuffer.size(); ++i)
	{
		std::set<char> markerChars;
		for (int j = 0; j < sizeMarker; ++j)
		{
			markerChars.insert(dataBuffer[i - j]);
		}
		if (markerChars.size() == sizeMarker)
		{
			firstPacketMarkerIndex = i;
			break;
		}
	}
	std::cout << "\tFirst Packet Marker Index: " << firstPacketMarkerIndex + 1 << std::endl;

	sizeMarker = 14;
	int firstMessageMarkerIndex = 0;
	for (int i = firstPacketMarkerIndex; i < dataBuffer.size(); ++i)
	{
		std::set<char> markerChars;
		for (int j = 0; j < sizeMarker; ++j)
		{
			markerChars.insert(dataBuffer[i - j]);
		}
		if (markerChars.size() == sizeMarker)
		{
			firstMessageMarkerIndex = i;
			break;
		}
	}
	std::cout << "\tFirst Message Marker Index: " << firstMessageMarkerIndex + 1 << std::endl;
}

void Day7(InputFile& input)
{
	std::cout << "Day 7" << std::endl;

	struct File
	{
		std::string name;
		bool isDir = false;
		int size = 0;
		std::map<std::string, File> children;
		File* parent = nullptr;

		int GetSize(int minThreshold, int maxThreshold, std::vector<File*>& qualifiedFiles)
		{
			if (isDir)
			{
				bool addToSize = size == 0;
				for (auto iter = children.begin(); iter != children.end(); ++iter)
				{
					int childSize = iter->second.GetSize(minThreshold, maxThreshold, qualifiedFiles);
					if (addToSize)
					{
						size += childSize;
					}
				}
				if (size >= minThreshold && size <= maxThreshold)
				{
					qualifiedFiles.push_back(this);
				}
				return size;
			}
			else
			{
				return size;
			}
		}
	};

	File root;
	root.name = "/";
	root.isDir = true;

	File* currentDir = &root;

	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		if (currLine[0] == '$')
		{
			std::string command = currLine.substr(2, 2);
			if (command == "cd")
			{
				std::string param = currLine.substr(5);
				File* nextDir;
				if (param == "..")
				{
					nextDir = currentDir->parent;
				}
				else
				{
					nextDir = &currentDir->children[param];
				}
				if (nextDir->isDir)
				{
					currentDir = nextDir;
				}
			}
			//else if (command == "ls")
			//{
				// do nothing
			//}
		}
		else
		{
			// read $ ls results
			File nextFile;
			int spaceIndex = currLine.find(' ');
			std::string beforeSpace = currLine.substr(0, spaceIndex);
			std::string afterSpace = currLine.substr(spaceIndex + 1);
			if (beforeSpace == "dir")
			{
				nextFile.isDir = true;
			}
			else
			{
				char* end;
				nextFile.size = std::strtol(currLine.c_str(), &end, 0);
			}
			nextFile.name = afterSpace;
			nextFile.parent = currentDir;
			currentDir->children[nextFile.name] = nextFile;
		}
	}
	std::vector<File*> filesUnder100k;
	root.GetSize(0, 100000, filesUnder100k);
	int under100kTotalSize = 0;
	for (int i = 0; i < filesUnder100k.size(); ++i)
	{
		under100kTotalSize += filesUnder100k[i]->size;
	}
	std::cout << "\tTotal Under 100k: " << under100kTotalSize << std::endl;

	int totalDiskSize = 70000000;
	int spaceNeededForUpdate = 30000000;
	int freeSpace = totalDiskSize - root.size;
	int spaceToFree = spaceNeededForUpdate - freeSpace;
	std::vector<File*> allFiles;
	root.GetSize(spaceToFree, INT_MAX, allFiles);
	std::sort(allFiles.begin(), allFiles.end(), [](File* a, File* b) { return a->size < b->size; });
	std::cout << "\tSmallest Deletable Size: " << allFiles[0]->size << std::endl;
}

void Day8(InputFile& input)
{
	std::cout << "Day 8" << std::endl;
	std::set<int> visibleCoords;
	int gridHeight = input.lines.size();
	int gridWidth = input.lines[0].size();

	// Test from left and then from right.
	for (int i = 0; i < gridHeight; ++i)
	{
		int tallestInSight = -1;
		for (int j = 0; j < gridWidth && tallestInSight < 9; ++j)
		{
			int treeHeight = input.lines[i][j] - '0';
			if (treeHeight > tallestInSight)
			{
				tallestInSight = treeHeight;
				int currCoordinate = (gridWidth * i) + j;
				visibleCoords.insert(currCoordinate);
			}
		}
		tallestInSight = -1;
		for (int j = gridWidth - 1; j >= 0 && tallestInSight < 9; --j)
		{
			int treeHeight = input.lines[i][j] - '0';
			if (treeHeight > tallestInSight)
			{
				tallestInSight = treeHeight;
				int currCoordinate = (gridWidth * i) + j;
				visibleCoords.insert(currCoordinate);
			}
		}
	}

	// Test from top and then from bottom.
	for (int j = 0; j < gridWidth; ++j)
	{
		int tallestInSight = -1;
		for (int i = 0; i < gridHeight && tallestInSight < 9; ++i)
		{
			int treeHeight = input.lines[i][j] - '0';
			if (treeHeight > tallestInSight)
			{
				tallestInSight = treeHeight;
				int currCoordinate = (gridWidth * i) + j;
				visibleCoords.insert(currCoordinate);
			}
		}
		tallestInSight = -1;
		for (int i = gridHeight - 1; i >= 0 && tallestInSight < 9; --i)
		{
			int treeHeight = input.lines[i][j] - '0';
			if (treeHeight > tallestInSight)
			{
				tallestInSight = treeHeight;
				int currCoordinate = (gridWidth * i) + j;
				visibleCoords.insert(currCoordinate);
			}
		}
	}
	std::cout << "\tTrees Visible From Outside: " << visibleCoords.size() << std::endl;

	int highestScenicScore = 0;
	for (int i = 1; i < gridWidth - 1; ++i)
	{
		for (int j = 1; j < gridHeight - 1; ++j)
		{
			int candidateTreeHeight = input.lines[i][j] - '0';
			// look left
			int leftDistance = 0;
			for (int k = j - 1; k >= 0; --k)
			{
				int testTreeHeight = input.lines[i][k] - '0';
				if (testTreeHeight >= candidateTreeHeight)
				{
					leftDistance = j - k;
					break;
				}
			}
			if (leftDistance == 0)
			{
				leftDistance = j;
			}
			// look right
			int rightDistance = 0;
			for (int k = j + 1; k < gridWidth; ++k)
			{
				int testTreeHeight = input.lines[i][k] - '0';
				if (testTreeHeight >= candidateTreeHeight)
				{
					rightDistance = k - j;
					break;
				}
			}
			if (rightDistance == 0)
			{
				rightDistance = gridWidth - j - 1;
			}

			// look up
			int upDistance = 0;
			for (int k = i - 1; k >= 0; --k)
			{
				int testTreeHeight = input.lines[k][j] - '0';
				if (testTreeHeight >= candidateTreeHeight)
				{
					upDistance = i - k;
					break;
				}
			}
			if (upDistance == 0)
			{
				upDistance = i;
			}
			// look down
			int downDistance = 0;
			for (int k = i + 1; k < gridHeight; ++k)
			{
				int testTreeHeight = input.lines[k][j] - '0';
				if (testTreeHeight >= candidateTreeHeight)
				{
					downDistance = k - i;
					break;
				}
			}
			if (downDistance == 0)
			{
				downDistance = gridHeight - i - 1;
			}
			int scenicScore = leftDistance * rightDistance * upDistance * downDistance;
			if (scenicScore > highestScenicScore)
			{
				highestScenicScore = scenicScore;
			}
		}
	}
	std::cout << "\tHighest Scenic Score: " << highestScenicScore << std::endl;
}

void Day9(InputFile& input)
{
	std::cout << "Day 9" << std::endl;
	const int numKnots = 10;
	std::set<std::pair<int, int>> tailPositions[numKnots];
	int posX[numKnots] = {};
	int posY[numKnots] = {};
	for (int i = 0; i < numKnots; ++i)
	{
		tailPositions[i].insert(std::make_pair(posX[i], posY[i]));
	}
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		char directionLetter = currLine[0];
		char* end;
		int numMoves = std::strtol(currLine.substr(2).c_str(), &end, 0);

		while (numMoves > 0)
		{
			--numMoves;
			switch (directionLetter)
			{
			case 'U':
				++posY[0];
				break;
			case 'D':
				--posY[0];
				break;
			case 'R':
				++posX[0];
				break;
			case 'L':
				--posX[0];
				break;
			}
			for (int j = 0; j < numKnots; ++j)
			{
				if (j > 0)
				{
					int diffX = posX[j - 1] - posX[j];
					int diffY = posY[j - 1] - posY[j];
					int* majorAxis = nullptr;
					int* minorAxis = nullptr;
					int majorDiff;
					int minorDiff;
					if (std::abs(diffX) > std::abs(diffY))
					{
						majorAxis = &posX[j];
						minorAxis = &posY[j];
						majorDiff = diffX;
						minorDiff = diffY;
					}
					else
					{
						majorAxis = &posY[j];
						minorAxis = &posX[j];
						majorDiff = diffY;
						minorDiff = diffX;
					}
					if (std::abs(majorDiff) > 1)
					{
						*majorAxis += majorDiff > 0 ? 1 : -1;
						if (minorDiff != 0)
						{
							*minorAxis += minorDiff > 0 ? 1 : -1;
						}
					}
				}
				tailPositions[j].insert(std::make_pair(posX[j], posY[j]));
			}
		}
	}
	std::cout << "\tSingle Knot Unique Tail Positions: " << tailPositions[1].size() << std::endl;
	std::cout << "\tTen Knot Unique Tail Positions: " << tailPositions[9].size() << std::endl;
}

void Day10(InputFile& input)
{
	std::cout << "Day 10" << std::endl;
	std::map<int, int> signalStrengths;
	int currCycle = 0;
	int registerX = 1;
	const int CRTWidth = 40;
	const int CRTHeight = 6;
	char CRT[CRTHeight][CRTWidth + 1] = {}; // Width + 1 to account for null terminator.

	auto DoCycle = [&](){
		int pixelRow = currCycle / CRTWidth;
		int pixelCol = currCycle % CRTWidth;
		if (std::abs(pixelCol - registerX) > 1)
		{
			CRT[pixelRow][pixelCol] = ' ';// '.'; // Using '.' makes it impossible to see. I find ' ' much more visible.
		}
		else
		{
			CRT[pixelRow][pixelCol] = '#';
		}
		signalStrengths[++currCycle] = registerX * currCycle;
	};

	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		std::string command = currLine.substr(0, 4);
		if (command == "noop")
		{
			// 1 cycle
			DoCycle();
		}
		else if (command == "addx")
		{
			// 2 cycles
			DoCycle();
			DoCycle();

			char* end;
			registerX += std::strtol(currLine.substr(5).c_str(), &end, 0);
		}
	}
	int signalSum = signalStrengths[20] + signalStrengths[60] + signalStrengths[100] + signalStrengths[140] + signalStrengths[180] + signalStrengths[220];
	std::cout << "\tSignal Strength Sums: " << signalSum << std::endl;
	std::cout << "\tCRT Image: " << std::endl;
	for (int i = 0; i < CRTHeight; ++i)
	{
		std::cout << "\t" << CRT[i] << std::endl;
	}
}

void Day11(InputFile& input)
{
	std::cout << "Day 11" << std::endl;

	struct Monkey
	{
		std::queue<unsigned long long> items;

		bool opMul = false;
		bool opAdd = false;
		bool opWithLiteral = false;
		unsigned long long opLiteral = 0;
		unsigned long long worryDivisor = 3;
		unsigned long long divisor = 0;
		unsigned long long commonDivisor = 0;
		int throwIfTrue = 0;
		int throwIfFalse = 0;
		unsigned long long totalInspections = 0;
		
		void TestAndThrow(unsigned long long numToTest, Monkey* monkeyList)
		{
			if (numToTest % divisor)
			{
				monkeyList[throwIfFalse].items.push(numToTest);
			}
			else
			{
				monkeyList[throwIfTrue].items.push(numToTest);
			}
		}

		unsigned long long Operate(unsigned long long input)
		{
			unsigned long long operand = opWithLiteral ? opLiteral : input;
			if (opAdd)
			{
				input += operand;
			}
			else if (opMul)
			{
				input *= operand;
			}
			
			input /= worryDivisor;
			input %= commonDivisor;
			return input;
		}

		void TakeTurn(Monkey* monkeyList)
		{
			while (!items.empty())
			{
				unsigned long long nextItem = items.front();
				items.pop();
				nextItem = Operate(nextItem);
				TestAndThrow(nextItem, monkeyList);
				++totalInspections;
			}
		}
	};

	const int numLinesForMonkeyDefinition = 7;
	int numMonkeys = (input.lines.size() + 1) / numLinesForMonkeyDefinition;
	Monkey* pristineMonkeys = new Monkey[numMonkeys];

	for (int i = 0; i < input.lines.size(); i += numLinesForMonkeyDefinition)
	{
		// line 0 just gives monkey an index, not useful to parse.
		int monkeyIndex = i / numLinesForMonkeyDefinition;
		Monkey& monkey = pristineMonkeys[monkeyIndex];

		// parse starting numbers
		std::stringstream startingItemsStr(input.lines[i + 1].substr(input.lines[i + 1].find(':') + 1));
		while (startingItemsStr.good())
		{
			std::string temp;
			std::getline(startingItemsStr, temp, ',');
			char* end;
			monkey.items.push(std::strtol(temp.c_str(), &end, 0));
		}

		// parse operation
		monkey.opAdd = input.lines[i + 2][23] == '+';
		monkey.opMul = input.lines[i + 2][23] == '*';
		monkey.opWithLiteral = input.lines[i + 2][25] != 'o';
		if (monkey.opWithLiteral)
		{
			char* end;
			monkey.opLiteral = std::strtol(input.lines[i + 2].substr(25).c_str(), &end, 0);
		}

		// parse test
		{
			char* end;
			monkey.divisor = std::strtol(input.lines[i + 3].substr(21).c_str(), &end, 0);
			monkey.throwIfTrue = std::strtol(input.lines[i + 4].substr(29).c_str(), &end, 0);
			monkey.throwIfFalse = std::strtol(input.lines[i + 5].substr(30).c_str(), &end, 0);
		}
	}

	unsigned long long ACM = 1;
	for (int i = 0; i < numMonkeys; ++i)
	{
		ACM *= pristineMonkeys[i].divisor;
	}
	for (int i = 0; i < numMonkeys; ++i)
	{
		pristineMonkeys[i].commonDivisor = ACM;
	}

	Monkey* monkeys = new Monkey[numMonkeys];
	for (int i = 0; i < numMonkeys; ++i)
	{
		monkeys[i] = pristineMonkeys[i];
	}

	// simulate.
	int numRounds = 20;
	for (int i = 0; i < numRounds; ++i)
	{
		for (int j = 0; j < numMonkeys; ++j)
		{
			monkeys[j].TakeTurn(monkeys);
		}
	}

	std::vector<unsigned long long> inspections;
	for (int i = 0; i < numMonkeys; ++i)
	{
		inspections.push_back(monkeys[i].totalInspections);
	}

	std::sort(inspections.begin(), inspections.end(), std::greater<unsigned long long>());

	unsigned long long monkeyBusiness = inspections[0] * inspections[1];
	std::cout << "\tMonkey Business After 20 Rounds: " << monkeyBusiness << std::endl;

	for (int i = 0; i < numMonkeys; ++i)
	{
		monkeys[i] = pristineMonkeys[i];
		monkeys[i].worryDivisor = 1;
	}
	numRounds = 10000;
	for (int i = 0; i < numRounds; ++i)
	{
		for (int j = 0; j < numMonkeys; ++j)
		{
			monkeys[j].TakeTurn(monkeys);
		}
	}

	inspections.clear();
	for (int i = 0; i < numMonkeys; ++i)
	{
		inspections.push_back(monkeys[i].totalInspections);
	}

	std::sort(inspections.begin(), inspections.end(), std::greater<unsigned long long>());

	monkeyBusiness = inspections[0] * inspections[1];
	std::cout << "\tMonkey Business After 10000 Rounds: " << monkeyBusiness << std::endl;
	delete[] monkeys;
	delete[] pristineMonkeys;
}

void Day12(InputFile& input)
{
	std::cout << "Day 12" << std::endl;

	int gridHeight = input.lines.size();
	int gridWidth = input.lines[0].size();

	struct MapNode
	{
		std::vector<MapNode*> adjacent;
		int height = 0;
		int posX = 0;
		int posY = 0;
		int tentativeDistanceValue = INT_MAX;
	};

	std::map<std::pair<int, int>, MapNode> nodes;
	MapNode* start = nullptr;
	MapNode* end = nullptr;

	// populate nodes
	for (int i = 0; i < gridHeight; ++i)
	{
		for (int j = 0; j < gridWidth; ++j)
		{
			MapNode& node = nodes[std::make_pair(j, i)];
			node.posX = j;
			node.posY = i;
			if (input.lines[i][j] == 'S')
			{
				node.height = 0;
				start = &node;
			}
			else if (input.lines[i][j] == 'E')
			{
				node.height = 'z' - 'a';
				end = &node;
			}
			else
			{
				node.height = input.lines[i][j] - 'a';
			}
		}
	}

	// populate adjacency
	for (int i = 0; i < gridHeight; ++i)
	{
		for (int j = 0; j < gridWidth; ++j)
		{
			MapNode& node = nodes[std::make_pair(j, i)];
			if (i > 0)
			{
				MapNode* up = &nodes[std::make_pair(j, i - 1)];
				if (up->height - node.height <= 1)
				{
					node.adjacent.push_back(up);
				}
			}
			if (i < gridHeight - 1)
			{
				MapNode* down = &nodes[std::make_pair(j, i + 1)];
				if (down->height - node.height <= 1)
				{
					node.adjacent.push_back(down);
				}
			}
			if (j > 0)
			{
				MapNode* left = &nodes[std::make_pair(j - 1, i)];
				if (left->height - node.height <= 1)
				{
					node.adjacent.push_back(left);
				}
			}
			if (j < gridWidth - 1)
			{
				MapNode* right = &nodes[std::make_pair(j + 1, i)];
				if (right->height - node.height <= 1)
				{
					node.adjacent.push_back(right);
				}
			}
		}
	}

	// run
	std::queue<MapNode*> toVisit;
	start->tentativeDistanceValue = 0;
	toVisit.push(start);
	while (!toVisit.empty())
	{
		MapNode* currNode = toVisit.front();
		toVisit.pop();
		int distanceThroughCurrNode = currNode->tentativeDistanceValue + 1;
		for (auto iter = currNode->adjacent.begin(); iter != currNode->adjacent.end(); ++iter)
		{
			if ((*iter)->tentativeDistanceValue > distanceThroughCurrNode)
			{
				(*iter)->tentativeDistanceValue = distanceThroughCurrNode;
				toVisit.push(*iter);
			}
		}
	}
	std::cout << "\tShortest Distance to Exit From S: " << end->tentativeDistanceValue << std::endl;

	for (auto startIter = nodes.begin(); startIter != nodes.end(); ++startIter)
	{
		if (startIter->second.height != 0)
		{
			continue;
		}
		startIter->second.tentativeDistanceValue = 0;
		toVisit.push(&startIter->second);
		while (!toVisit.empty())
		{
			MapNode* currNode = toVisit.front();
			toVisit.pop();
			int distanceThroughCurrNode = currNode->tentativeDistanceValue + 1;
			for (auto iter = currNode->adjacent.begin(); iter != currNode->adjacent.end(); ++iter)
			{
				if ((*iter)->tentativeDistanceValue > distanceThroughCurrNode)
				{
					(*iter)->tentativeDistanceValue = distanceThroughCurrNode;
					toVisit.push(*iter);
				}
			}
		}
	}
	std::cout << "\tShortest Distance to Exit From any a: " << end->tentativeDistanceValue << std::endl;
}

void Day13(InputFile& input)
{
	std::cout << "Day 13" << std::endl;

	struct PacketValue
	{
		bool manualInsert = false;
		int value = -1;
		std::vector<PacketValue> list;

		void Parse(std::string& input)
		{
			int startingCharIndex = 0;
			Parse(input, startingCharIndex);
		}

		bool Compare(PacketValue& other)
		{
			bool succeed = false;
			bool fail = false;
			Compare(*this, other, succeed, fail);
			return succeed || !fail;
		}

	private:
		void MovePastComma(std::string& input, int& startingCharIndex)
		{
			if (input[startingCharIndex] == ',')
			{
				++startingCharIndex;
			}
		}

		void Parse(std::string& input, int& startingCharIndex)
		{
			MovePastComma(input, startingCharIndex);
			if (input[startingCharIndex] == '[')
			{
				// I am a list.
				++startingCharIndex; // +1 to move to the first list value.
				while (input[startingCharIndex] != ']')
				{
					PacketValue child;
					child.Parse(input, startingCharIndex);
					list.push_back(child);
					MovePastComma(input, startingCharIndex);
				}
				++startingCharIndex; // +1 to move past the closing bracket.
			}
			else
			{
				// I am an int.
				char* end;
				value = std::strtol(input.c_str() + startingCharIndex, &end, 0);
				startingCharIndex = end - input.c_str();
			}
		}

		static void Compare(PacketValue left, PacketValue right, bool& succeed, bool& fail)
		{
			if (succeed || fail) return;

			if (left.value == -1 && right.value != -1) // left list, right int
			{
				// convert right int into single value list.
				PacketValue child;
				child.value = right.value;
				right.list.push_back(child);
				right.value = -1;
			}
			else if (left.value != -1 && right.value == -1) // left int, right list
			{
				// convert left int into single value list.
				PacketValue child;
				child.value = left.value;
				left.list.push_back(child);
				left.value = -1;
			}

			if (left.value != -1 && right.value != -1) // both ints.
			{
				if (left.value < right.value)
				{
					succeed = true;
					return;
				}
				else if (left.value > right.value)
				{
					fail = true;
					return;
				}
			}
			else if (left.value == -1 && right.value == -1) // both lists.
			{
				for (int i = 0; i < left.list.size(); ++i)
				{
					if (i < right.list.size())
					{
						Compare(left.list[i], right.list[i], succeed, fail);
					}
					else if (!succeed && !fail)
					{
						// right list ran out of items first, fail.
						fail = true;
						return;
					}
				}
				if (!succeed && !fail && left.list.size() < right.list.size())
				{
					// left ran out of items first, success.
					succeed = true;
					return;
				}
			}
		}
	};

	std::vector<PacketValue> allPackets;
	int correctOrderPairIndexSum = 0;
	for (int i = 0; i * 3 < input.lines.size(); ++i)
	{
		// parse recursively
		PacketValue left, right;
		left.Parse(input.lines[i * 3]);
		right.Parse(input.lines[i * 3 + 1]);
		if (left.Compare(right))
		{
			int oneBasedIndex = i + 1;
			correctOrderPairIndexSum += oneBasedIndex;
		}
		allPackets.push_back(left);
		allPackets.push_back(right);
	}
	std::cout << "\tSum of Correct Order Pair Indices: " << correctOrderPairIndexSum << std::endl;

	std::string divider1Str("[[2]]");
	PacketValue divider1;
	divider1.Parse(divider1Str);
	divider1.manualInsert = true;
	std::string divider2Str("[[6]]");
	PacketValue divider2;
	divider2.Parse(divider2Str);
	divider2.manualInsert = true;
	allPackets.push_back(divider1);
	allPackets.push_back(divider2);

	std::sort(allPackets.begin(), allPackets.end(), [](PacketValue a, PacketValue b) { return a.Compare(b); });
	int manualInsertIndexProduct = 1;
	for (int i = 0; i < allPackets.size(); ++i)
	{
		if (allPackets[i].manualInsert)
		{
			manualInsertIndexProduct *= i + 1;
		}
	}
	std::cout << "\tDivider Index Product: " << manualInsertIndexProduct << std::endl;
}

void Day14(InputFile& input)
{
	std::cout << "Day 14" << std::endl;
	std::set<std::pair<int, int>> occupiedSpaces;
	int highestYCoord = 0;

	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		
		int startCharIndex = 0;
		int startX = -1;
		int startY = -1;
		while (startCharIndex != -1)
		{
			int commaInPairCharIndex = currLine.find(',', startCharIndex);
			int spaceAfterPairCharIndex = currLine.find(' ', commaInPairCharIndex);
			char* end;
			int posX = std::strtol(currLine.substr(startCharIndex, commaInPairCharIndex - startCharIndex).c_str(), &end, 0);
			int posY = std::strtol(currLine.substr(commaInPairCharIndex + 1, spaceAfterPairCharIndex - commaInPairCharIndex + 1).c_str(), &end, 0);
			highestYCoord = std::max(posY, highestYCoord);
			startCharIndex = currLine.find(' ', spaceAfterPairCharIndex + 1) + 1;
			if (spaceAfterPairCharIndex == -1)
			{
				startCharIndex = -1;
			}
			if (startX != -1)
			{
				if (posX == startX)
				{
					// add all the Y vals.
					while (startY != posY)
					{
						if (startY < posY) ++startY;
						else --startY;
						occupiedSpaces.insert(std::make_pair(startX, startY));
					}
				}
				else
				{
					// add all the X vals.
					while (startX != posX)
					{
						if (startX < posX) ++startX;
						else --startX;
						occupiedSpaces.insert(std::make_pair(startX, startY));
					}
				}
			}
			else
			{
				occupiedSpaces.insert(std::make_pair(posX, posY));
				startX = posX;
				startY = posY;
			}
		}
	}

	int sandX = 500;
	int sandY = 0;
	int numSandAtRest = 0;
	bool fellToVoid = false;
	while (!fellToVoid)
	{
		// simulate sand.
		int posX = sandX;
		int posY = sandY;
		while (!fellToVoid)
		{
			if (occupiedSpaces.find(std::make_pair(posX, posY + 1)) == occupiedSpaces.end())
			{
				// straight down.
				++posY;
				if (posY > highestYCoord)
				{
					fellToVoid = true;
					break;
				}
			}
			else if (occupiedSpaces.find(std::make_pair(posX - 1, posY + 1)) == occupiedSpaces.end())
			{
				// down and left.
				++posY;
				--posX;
			}
			else if (occupiedSpaces.find(std::make_pair(posX + 1, posY + 1)) == occupiedSpaces.end())
			{
				// down and right.
				++posY;
				++posX;
			}
			else
			{
				// rest.
				++numSandAtRest;
				occupiedSpaces.insert(std::make_pair(posX, posY));
				break;
			}
		}
	}
	std::cout << "\tTotal Sand at Rest Before Falling to Void: " << numSandAtRest << std::endl;

	int floorHeight = highestYCoord + 2;
	while (occupiedSpaces.find(std::make_pair(sandX, sandY)) == occupiedSpaces.end())
	{
		// simulate sand.
		int posX = sandX;
		int posY = sandY;
		while (true)
		{
			int nextY = posY + 1;
			if (nextY < floorHeight && occupiedSpaces.find(std::make_pair(posX, nextY)) == occupiedSpaces.end())
			{
				// straight down.
				++posY;
			}
			else if (nextY < floorHeight && occupiedSpaces.find(std::make_pair(posX - 1, nextY)) == occupiedSpaces.end())
			{
				// down and left.
				++posY;
				--posX;
			}
			else if (nextY < floorHeight && occupiedSpaces.find(std::make_pair(posX + 1, nextY)) == occupiedSpaces.end())
			{
				// down and right.
				++posY;
				++posX;
			}
			else
			{
				// rest.
				++numSandAtRest;
				occupiedSpaces.insert(std::make_pair(posX, posY));
				break;
			}
		}
	}
	std::cout << "\tTotal Sand at Rest Before Blocking Source: " << numSandAtRest << std::endl;
}

void Day15(InputFile& input)
{
	std::cout << "Day 15" << std::endl;

	struct Sensor
	{
		int posX = 0;
		int posY = 0;
		int closestX = 0;
		int closestY = 0;
		int distance = 0;
	};

	std::vector<Sensor> sensors;
	int minX = INT_MAX;
	int maxX = INT_MIN;
	int minY = INT_MAX;
	int maxY = INT_MIN;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		int equalsCharIndex = currLine.find('=');
		int endNumberCharIndex = currLine.find(',', equalsCharIndex);
		Sensor sensor;
		char* end;
		sensor.posX = std::strtol(currLine.substr(equalsCharIndex + 1, endNumberCharIndex).c_str(), &end, 0);
		equalsCharIndex = currLine.find('=', endNumberCharIndex);
		endNumberCharIndex = currLine.find(':', equalsCharIndex);
		sensor.posY = std::strtol(currLine.substr(equalsCharIndex + 1, endNumberCharIndex).c_str(), &end, 0);
		equalsCharIndex = currLine.find('=', endNumberCharIndex);
		endNumberCharIndex = currLine.find(',', equalsCharIndex);
		sensor.closestX = std::strtol(currLine.substr(equalsCharIndex + 1, endNumberCharIndex).c_str(), &end, 0);
		equalsCharIndex = currLine.find('=', endNumberCharIndex);
		sensor.closestY = std::strtol(currLine.substr(equalsCharIndex + 1).c_str(), &end, 0);

		sensor.distance = std::abs(sensor.posX - sensor.closestX) + std::abs(sensor.posY - sensor.closestY);
		minX = std::min(minX, sensor.posX - sensor.distance);
		minY = std::min(minY, sensor.posY - sensor.distance);
		maxX = std::max(maxX, sensor.posX + sensor.distance);
		maxY = std::max(maxY, sensor.posY + sensor.distance);
		sensors.push_back(sensor);
	}

	int totalCoveredPositions = 0;
	int testY = 2000000;
	std::vector<Sensor> releventSensors;
	int releventMinX = INT_MAX;
	int releventMaxX = INT_MIN;
	for (auto iter = sensors.begin(); iter != sensors.end(); ++iter)
	{
		if (std::abs(iter->posY - testY) <= iter->distance)
		{
			releventSensors.push_back(*iter);
			releventMinX = std::min(releventMinX, iter->posX - iter->distance);
			releventMaxX = std::max(releventMaxX, iter->posX + iter->distance);
		}
	}
	for (int i = releventMinX; i <= releventMaxX; ++i)
	{
		bool beaconHere = false;
		for (auto iter = releventSensors.begin(); iter != releventSensors.end(); ++iter)
		{
			if (iter->closestX == i && iter->closestY == testY)
			{
				beaconHere = true;
				break;
			}
		}
		if (beaconHere) continue;
		for (auto iter = releventSensors.begin(); iter != releventSensors.end(); ++iter)
		{
			int distanceToSensor = std::abs(iter->posX - i) + std::abs(iter->posY - testY);
			if (distanceToSensor <= iter->distance)
			{
				++totalCoveredPositions;
				break; // don't check additional sensors.
			}
		}
	}
	std::cout << "\tTotal Covered Positions at Y=2M: " << totalCoveredPositions << std::endl;

	releventSensors.clear();
	minX = 0;
	maxX = 4000000;
	minY = 0;
	maxY = 4000000;
	for (auto iter = sensors.begin(); iter != sensors.end(); ++iter)
	{
		if (iter->posX - iter->distance <= maxX && iter->posX + iter->distance >= minX && iter->posY - iter->distance <= maxY && iter->posY + iter->distance >= minY)
		{
			releventSensors.push_back(*iter);
		}
	}
	long long tuningFrequency = 0;
#ifdef TOOSLOW
	for (long long y = minY; y <= maxY && !tuningFrequency; ++y)
	{
		for (long long x = minX; x < maxX && !tuningFrequency; ++x)
		{
			bool positionCovered = false;
			long long maxWiggleRoom = 0;
			for (auto iter = releventSensors.begin(); iter != releventSensors.end(); ++iter)
			{
				long long distX = std::abs(iter->posX - x);
				long long distY = std::abs(iter->posY - y);
				long long distanceToSensor = distX + distY;
				if (distanceToSensor <= iter->distance)
				{
					long long wiggleRoom = iter->distance - distanceToSensor;
					maxWiggleRoom = std::max(maxWiggleRoom, wiggleRoom);
					positionCovered = true;
				}
			}
			if (!positionCovered)
			{
				tuningFrequency = (x * 4000000LL) + y;
				break;
			}
			else if (maxWiggleRoom > 1)
			{
				x += maxWiggleRoom - 1;
			}
		}
	}
	std::cout << "\tTuning Frequency: " << tuningFrequency << std::endl;
#else
	std::cout << "\tTuning Frequency: " << "TOO SLOW" << std::endl;
#endif
}

void Day16(InputFile& input)
{
	std::cout << "Day 16" << std::endl;
	std::cout << "\tTODO" << std::endl;
	return;

	struct Valve
	{
		unsigned char id;
		unsigned char idInRelevent;
		unsigned char flowRate = 0;
		std::vector<unsigned char> connections;
		std::map<unsigned char, int> pathLengths;
	};

	std::map<std::string, unsigned char> nameToId;
	int nextID = 1;
	std::map<unsigned char, Valve> valves;

	auto GetIDFromName = [&nameToId, &nextID](std::string name) -> unsigned char
	{
		auto foundIter = nameToId.find(name);
		if (foundIter == nameToId.end())
		{
			nameToId[name] = nextID++;
		}
		return nameToId[name];
	};

	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		
		std::string name = currLine.substr(6, 2);
		unsigned char id = GetIDFromName(name);
		Valve& v = valves[id];
		v.id = id;
		int semiColonCharIndex = currLine.find(';');
		char* end;
		v.flowRate = std::strtol(currLine.substr(23, semiColonCharIndex - 23).c_str(), &end, 0);
		int connectionNameStartIndex = currLine.find(' ', 48) + 1;
		std::stringstream ss(currLine.substr(connectionNameStartIndex));
		while (ss.good())
		{
			std::string temp;
			std::getline(ss, temp, ',');
			while (temp[0] == ' ') temp = temp.substr(1);
			v.connections.push_back(GetIDFromName(temp));
		}
	}

	// BFS to calculate distances between all valves.
	for (auto iter = valves.begin(); iter != valves.end(); ++iter)
	{
		std::queue<std::pair<unsigned char, int>> toSearch;
		std::map<unsigned char, bool> searched;
		toSearch.push(std::make_pair(iter->first, 0));
		searched[iter->first] = true;
		while (!toSearch.empty())
		{
			unsigned char searchingName = toSearch.front().first;
			unsigned char searchingDistance = toSearch.front().second;
			toSearch.pop();
			Valve* searching = &valves[searchingName];
			iter->second.pathLengths[searching->id] = searchingDistance;
			searching->pathLengths[iter->first] = searchingDistance;
			for (int j = 0; j < searching->connections.size(); ++j)
			{
				if (!searched[searching->connections[j]])
				{
					toSearch.push(std::make_pair(searching->connections[j], searchingDistance + 1));
					searched[searching->connections[j]] = true;
				}
			}
		}
	}

	std::vector<unsigned char> valveKeys;
	std::map<unsigned char, Valve*> simplifiedValves;
	unsigned char startingValveID = GetIDFromName(std::string("AA"));
	for (auto iter = valves.begin(); iter != valves.end(); ++iter)
	{
		if (iter->second.flowRate) // only use this valve if it has a non-zero flow rate.
		{
			simplifiedValves[iter->first] = &iter->second;
		}
	}
	unsigned char simplifiedKey = 0;
	for (auto iter = simplifiedValves.begin(); iter != simplifiedValves.end(); ++iter)
	{
		iter->second->idInRelevent = simplifiedKey++;
		valveKeys.push_back(iter->second->idInRelevent);
	}
	std::sort(valveKeys.begin(), valveKeys.end());

	unsigned long long factorialRes = valveKeys.size();
	for (int i = valveKeys.size() - 1; i > 0; --i)
	{
		factorialRes *= i;
	}

	simplifiedValves[startingValveID] = &valves[startingValveID];

	// precompute all path lengths with faster access.
	unsigned char** pathLengths = new unsigned char*[simplifiedKey];
	for (unsigned char i = 0; i < simplifiedKey; ++i)
	{
		pathLengths[i] = new unsigned char[simplifiedKey];
	}
	unsigned char* flowRates = new unsigned char[simplifiedKey];
	for (auto iter = simplifiedValves.begin(); iter != simplifiedValves.end(); ++iter)
	{
		flowRates[iter->second->idInRelevent] = iter->second->flowRate;
		for (auto jiter = simplifiedValves.begin(); jiter != simplifiedValves.end(); ++jiter)
		{
			if (iter->first != jiter->first)
			{
				pathLengths[iter->second->idInRelevent][jiter->second->idInRelevent] = iter->second->pathLengths[jiter->first] + 1; // +1 because traveling is pointless without opening the valve at the destination.
			}
		}
	}

	startingValveID = valves[startingValveID].idInRelevent;
	unsigned short mostPressure = 0;

	auto CalculatePressure = [&startingValveID, &mostPressure, &pathLengths, &flowRates, &factorialRes](std::vector<unsigned char>& keys)
	{
		if ((factorialRes % 10000000) == 0)
			std::cout << "\tRemaining: " << factorialRes << "\tBest so far: " << mostPressure << "\t\t\t\r";
		--factorialRes;

		unsigned char currentValveKey = startingValveID;
		char minutesLeft = 30;

		// check if this permutation is worth simulating.
		// add up distances between first x valves.
		// if greater than total time, skip this permutation.
		// also get first x valves' flow rates times total time.
		// if less than 2 * mostPressure, skip this permutation.
		const int precheckNum = 6;
		unsigned char precheckDist = pathLengths[currentValveKey][keys[0]];
		unsigned short precheckTotalFlowRate = flowRates[keys[0]];
		for (int i = 0; i < precheckNum; ++i)
		{
			unsigned char plusOne = keys[i + 1];
			precheckDist += pathLengths[keys[i]][plusOne];
			precheckTotalFlowRate += flowRates[plusOne];
		}
		if (precheckDist > minutesLeft || precheckTotalFlowRate * minutesLeft < mostPressure)
		{
			return;
		}

		unsigned short totalPressure = 0;
		unsigned char flowRatePerMinute = 0;
		for (int i = 0; i < keys.size(); ++i)
		{
			// travel to next valve.
			unsigned char destValveKey = keys[i];
			unsigned char minutesTraveling = pathLengths[currentValveKey][destValveKey];

			if (minutesTraveling >= minutesLeft)
			{
				break;
			}

			minutesLeft -= minutesTraveling;
			totalPressure += flowRatePerMinute * minutesTraveling;

			// open next valve.
			flowRatePerMinute += flowRates[destValveKey];
			currentValveKey = destValveKey;
		}
		// simulate the remaining time if we opened all valves before time ran out.
		totalPressure += flowRatePerMinute * minutesLeft;
		mostPressure = std::max(mostPressure, totalPressure);
	};

	const auto HeapPermute = [&CalculatePressure](std::vector<unsigned char>& keys, int n)
	{
		int c[30] = {};
		CalculatePressure(keys);
		int i = 1;
		while (i < n)
		{
			if (c[i] < i)
			{
				if ((i % 2) == 0)
				{
					std::swap(keys[0], keys[i]);
				}
				else
				{
					std::swap(keys[c[i]], keys[i]);
				}
				CalculatePressure(keys);
				++c[i];
				i = 1;
			}
			else
			{
				c[i] = 0;
				++i;
			}
		}
	};

	HeapPermute(valveKeys, valveKeys.size());
	std::cout << std::endl;

	for (int i = 0; i < simplifiedKey; ++i)
	{
		delete[] pathLengths[i];
	}
	delete[] pathLengths;
	delete[] flowRates;
	std::cout << "\tHighest Pressure Released: " << mostPressure << std::endl;
}

void Day17(InputFile& input)
{
	std::cout << "Day 17" << std::endl;

	std::vector<std::vector<std::string>> rocks;
	{
		// create rocks upside down because collision detection has to go bottom-up.
		std::vector<std::string> rock1;
		rock1.push_back("####");
		rocks.push_back(rock1);
		std::vector<std::string> rock2;
		rock2.push_back(".#.");
		rock2.push_back("###");
		rock2.push_back(".#.");
		rocks.push_back(rock2);
		std::vector<std::string> rock3;
		rock3.push_back("###");
		rock3.push_back("..#");
		rock3.push_back("..#");
		rocks.push_back(rock3);
		std::vector<std::string> rock4;
		rock4.push_back("#");
		rock4.push_back("#");
		rock4.push_back("#");
		rock4.push_back("#");
		rocks.push_back(rock4);
		std::vector<std::string> rock5;
		rock5.push_back("##");
		rock5.push_back("##");
		rocks.push_back(rock5);
	}
	// TODO: find the amount of loops it takes to loop around on both rockIndex and jetIndex at the same time, multiply the height at that loop by 1T/loopIndex then simulate 1T%loopIndex.
	int chamberWidth = 7;
	unsigned long long highestRock = 0;
	std::set<std::pair<int, unsigned long long>> occupiedSpaces;
	int jetIndex = 0;
	unsigned long long i = 0;
	for (; i < 2022; ++i)
	{
		int rockX = 3;
		unsigned long long rockY = highestRock + 4;
		int currRockIndex = i % rocks.size();
		while (true)
		{
			bool isLeft = input.lines[0][jetIndex++] == '<';
			jetIndex %= input.lines[0].size();
			bool blocked = false;
			if (isLeft)
			{
				for (int j = 0; j < rocks[currRockIndex].size() && !blocked; ++j)
				{
					for (int k = 0; k < rocks[currRockIndex][j].size(); ++k)
					{
						if (rocks[currRockIndex][j][k] == '#')
						{
							if (rockX + k - 1 <= 0 || occupiedSpaces.find(std::make_pair(rockX + k - 1, rockY + j)) != occupiedSpaces.end())
							{
								blocked = true;
							}
							break;
						}
					}
				}
			}
			else
			{
				for (int j = 0; j < rocks[currRockIndex].size() && !blocked; ++j)
				{
					for (int k = rocks[currRockIndex][j].size() - 1; k >= 0 ; --k)
					{
						if (rocks[currRockIndex][j][k] == '#')
						{
							if (rockX + k + 1 > chamberWidth || occupiedSpaces.find(std::make_pair(rockX + k + 1, rockY + j)) != occupiedSpaces.end())
							{
								blocked = true;
							}
							break;
						}
					}
				}
			}
			if (!blocked)
			{
				if (isLeft)
				{
					--rockX;
				}
				else
				{
					++rockX;
				}
			}

			blocked = false;
			for (int k = 0; k < rocks[currRockIndex][0].size() && !blocked; ++k)
			{
				for (int j = 0; j < rocks[currRockIndex].size(); ++j)
				{
					if (rocks[currRockIndex][j][k] == '#')
					{
						if (rockY + j - 1 <= 0 || occupiedSpaces.find(std::make_pair(rockX + k, rockY + j - 1)) != occupiedSpaces.end())
						{
							blocked = true;
						}
						break;
					}
				}
			}
			if (!blocked)
			{
				--rockY;
			}
			else
			{
				for (int j = 0; j < rocks[currRockIndex].size(); ++j)
				{
					for (int k = 0; k < rocks[currRockIndex][j].size(); ++k)
					{
						if (rocks[currRockIndex][j][k] == '#')
						{
							occupiedSpaces.insert(std::make_pair(rockX + k, rockY + j));
							highestRock = std::max(highestRock, rockY + j);
						}
					}
				}
				break;
			}
		}
	}
	std::cout << "\tHighest Rock Level After 2022: " << highestRock << std::endl;
	std::cout << "\tHighest Rock Level After 1T: " << "TODO" << std::endl;
}

void Day18(InputFile& input)
{
	std::cout << "Day 18" << std::endl;

	using xyzPos = std::tuple<int, int, int>;
	std::set<xyzPos> occupiedPositions;
	int minX = INT_MAX;
	int minY = INT_MAX;
	int minZ = INT_MAX;
	int maxX = 0;
	int maxY = 0;
	int maxZ = 0;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::stringstream currLine(input.lines[i]);
		char commaCatch;
		int x, y, z;
		currLine >> x >> commaCatch >> y >> commaCatch >> z;
		minX = std::min(minX, x);
		minY = std::min(minY, y);
		minZ = std::min(minZ, z);
		maxX = std::max(maxX, x);
		maxY = std::max(maxY, y);
		maxZ = std::max(maxZ, z);
		occupiedPositions.insert(xyzPos(x, y, z));
	}
	--minX;
	--minY;
	--minZ;
	++maxX;
	++maxY;
	++maxZ;

	unsigned long long surfaceArea = 0;
	for (auto iter = occupiedPositions.begin(); iter != occupiedPositions.end(); ++iter)
	{
		int x = std::get<0>(*iter);
		int y = std::get<1>(*iter);
		int z = std::get<2>(*iter);
		xyzPos nextCubes[6] = {
			xyzPos(x + 1, y, z),
			xyzPos(x - 1, y, z),
			xyzPos(x, y + 1, z),
			xyzPos(x, y - 1, z),
			xyzPos(x, y, z + 1),
			xyzPos(x, y, z - 1)
		};
		for (int i = 0; i < 6; ++i)
		{
			if (occupiedPositions.find(nextCubes[i]) == occupiedPositions.end())
				++surfaceArea;
		}
	}
	std::cout << "\tSurface Area: " << surfaceArea << std::endl;

	std::set<xyzPos> externalPositions;
	std::queue<xyzPos> q;
	q.push(xyzPos(minX, minY, minZ));
	unsigned long long externalSurfaceArea = 0;
	while (!q.empty())
	{
		xyzPos cube = q.front();
		q.pop();
		if (externalPositions.find(cube) == externalPositions.end())
		{
			externalPositions.insert(cube);
			int x = std::get<0>(cube);
			int y = std::get<1>(cube);
			int z = std::get<2>(cube);
			xyzPos nextCubes[6] = {
				xyzPos(x + 1, y, z),
				xyzPos(x - 1, y, z),
				xyzPos(x, y + 1, z),
				xyzPos(x, y - 1, z),
				xyzPos(x, y, z + 1),
				xyzPos(x, y, z - 1)
			};
			for (int i = 0; i < 6; ++i)
			{
				int nextX = std::get<0>(nextCubes[i]);
				int nextY = std::get<1>(nextCubes[i]);
				int nextZ = std::get<2>(nextCubes[i]);
				if (minX <= nextX && maxX >= nextX &&
					minY <= nextY && maxY >= nextY &&
					minZ <= nextZ && maxZ >= nextZ &&
					externalPositions.find(nextCubes[i]) == externalPositions.end())
				{
					if (occupiedPositions.find(nextCubes[i]) != occupiedPositions.end())
						++externalSurfaceArea;
					else
						q.push(nextCubes[i]);
				}
			}
		}
	}
	std::cout << "\tExternal Surface Area: " << externalSurfaceArea << std::endl;
}

void Day19(InputFile& input)
{
	std::cout << "Day 19" << std::endl;
#ifdef TOOSLOW
	int totalQuality = 0;
	unsigned long long qualityProduct = 1;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		int blueprintID;
		int oreCostOre;
		int clayCostOre;
		int obsidianCostOre;
		int obsidianCostClay;
		int geodeCostOre;
		int geodeCostObsidian;
		std::stringstream ss(input.lines[i]);
		std::string gc;
		ss >> gc >> blueprintID >> gc;
		ss >> gc >> gc >> gc >> gc >> oreCostOre >> gc;
		ss >> gc >> gc >> gc >> gc >> clayCostOre >> gc;
		ss >> gc >> gc >> gc >> gc >> obsidianCostOre >> gc >> gc >> obsidianCostClay >> gc;
		ss >> gc >> gc >> gc >> gc >> geodeCostOre >> gc >> gc >> geodeCostObsidian;
		int numOreRobots = 1;
		int numClayRobots = 0;
		int numObsidianRobots = 0;
		int numGeodeRobots = 0;
		int minutesRemaining = 24;
		int startingMinutes = 24;
		int inventoryOre = 0;
		int inventoryClay = 0;
		int inventoryObsidian = 0;
		int inventoryGeode = 0;
		int maxOreCost = std::max(oreCostOre, std::max(clayCostOre, std::max(obsidianCostOre, geodeCostOre)));
		int maxClayCost = obsidianCostClay;
		int maxObsidianCost = geodeCostObsidian;
		
		int maxGeodes = 0;
		int bestGeodePace[64] = {};
		const auto RecurseSimulate = [&oreCostOre, &clayCostOre, &obsidianCostOre, &obsidianCostClay, &geodeCostOre, &geodeCostObsidian, &maxOreCost, &maxClayCost, &maxObsidianCost, &maxGeodes, &bestGeodePace, &startingMinutes]
		(int numOreRobots, int numClayRobots, int numObsidianRobots, int numGeodeRobots, int minutesRemaining, int inventoryOre, int inventoryClay, int inventoryObsidian, int inventoryGeode)
		{
			auto RecurseSimulate_impl = [&oreCostOre, &clayCostOre, &obsidianCostOre, &obsidianCostClay, &geodeCostOre, &geodeCostObsidian, &maxOreCost, &maxClayCost, &maxObsidianCost, &maxGeodes, &bestGeodePace, &startingMinutes]
			(int numOreRobots, int numClayRobots, int numObsidianRobots, int numGeodeRobots, int minutesRemaining, int inventoryOre, int inventoryClay, int inventoryObsidian, int inventoryGeode, auto& RecurseSimulate_ref) mutable
			{
				if (inventoryGeode < bestGeodePace[startingMinutes - minutesRemaining])
				{
					// fail this run, we're behind.
					return;
				}
				bestGeodePace[startingMinutes - minutesRemaining] = std::max(bestGeodePace[startingMinutes - minutesRemaining], inventoryGeode);
				if (minutesRemaining == 0)
				{
					maxGeodes = std::max(maxGeodes, inventoryGeode);
					return;
				}

				if (inventoryOre >= geodeCostOre && inventoryObsidian >= geodeCostObsidian)
				{
					RecurseSimulate_ref(numOreRobots, numClayRobots, numObsidianRobots, numGeodeRobots + 1, minutesRemaining - 1, inventoryOre - geodeCostOre + numOreRobots, inventoryClay + numClayRobots, inventoryObsidian - geodeCostObsidian + numObsidianRobots, inventoryGeode + numGeodeRobots, RecurseSimulate_ref);
				}
				else
				{
					if (inventoryOre >= oreCostOre && numOreRobots < maxOreCost)
						RecurseSimulate_ref(numOreRobots + 1, numClayRobots, numObsidianRobots, numGeodeRobots, minutesRemaining - 1, inventoryOre - oreCostOre + numOreRobots, inventoryClay + numClayRobots, inventoryObsidian + numObsidianRobots, inventoryGeode + numGeodeRobots, RecurseSimulate_ref);
					if (inventoryOre >= clayCostOre && numClayRobots < maxClayCost)
						RecurseSimulate_ref(numOreRobots, numClayRobots + 1, numObsidianRobots, numGeodeRobots, minutesRemaining - 1, inventoryOre - clayCostOre + numOreRobots, inventoryClay + numClayRobots, inventoryObsidian + numObsidianRobots, inventoryGeode + numGeodeRobots, RecurseSimulate_ref);
					if (inventoryOre >= obsidianCostOre && inventoryClay >= obsidianCostClay && numObsidianRobots < maxObsidianCost)
						RecurseSimulate_ref(numOreRobots, numClayRobots, numObsidianRobots + 1, numGeodeRobots, minutesRemaining - 1, inventoryOre - obsidianCostOre + numOreRobots, inventoryClay - obsidianCostClay + numClayRobots, inventoryObsidian + numObsidianRobots, inventoryGeode + numGeodeRobots, RecurseSimulate_ref);
					// also always add a case where we just save resources and don't try to build.
					RecurseSimulate_ref(numOreRobots, numClayRobots, numObsidianRobots, numGeodeRobots, minutesRemaining - 1, inventoryOre + numOreRobots, inventoryClay + numClayRobots, inventoryObsidian + numObsidianRobots, inventoryGeode + numGeodeRobots, RecurseSimulate_ref);
				}
			};
			return RecurseSimulate_impl(numOreRobots, numClayRobots, numObsidianRobots, numGeodeRobots, minutesRemaining, inventoryOre, inventoryClay, inventoryObsidian, inventoryGeode, RecurseSimulate_impl);
		};
		RecurseSimulate(numOreRobots, numClayRobots, numObsidianRobots, numGeodeRobots, minutesRemaining, inventoryOre, inventoryClay, inventoryObsidian, inventoryGeode);
		int qualityLevel = maxGeodes * blueprintID;
		totalQuality += qualityLevel;
		if (i < 3)
		{
			startingMinutes = 32;
			minutesRemaining = startingMinutes;
			RecurseSimulate(numOreRobots, numClayRobots, numObsidianRobots, numGeodeRobots, minutesRemaining, inventoryOre, inventoryClay, inventoryObsidian, inventoryGeode);
			qualityProduct *= maxGeodes;
		}
	}
	std::cout << "\tTotal Quality 24 Minutes: " << totalQuality << std::endl;
	std::cout << "\tTotal Quality 32 Minutes: " << qualityProduct << std::endl;
#else
	std::cout << "\tTotal Quality 24 Minutes: " << "TOO SLOW" << std::endl;
	std::cout << "\tTotal Quality 32 Minutes: " << "TOO SLOW" << std::endl;
#endif
}

void Day20(InputFile& input)
{
	std::cout << "Day 20" << std::endl;

	std::list<std::pair<int, long long>> mixingList;

	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::stringstream ss(input.lines[i]);
		long long num;
		ss >> num;
		mixingList.push_back(std::make_pair(i, num));
	}

	// mix the list.
	auto MixList = [](long long encryptionKey, int timesToMix, std::list<std::pair<int, long long>> mixingList) -> long long
	{
		for (auto iter = mixingList.begin(); iter != mixingList.end(); ++iter)
		{
			iter->second *= encryptionKey;
		}
		const long long listSize = mixingList.size();
		for (int x = 0; x < timesToMix; ++x)
		{
			for (int i = 0; i < listSize; ++i)
			{
				auto iter = mixingList.begin();
				for (; iter != mixingList.end(); ++iter)
				{
					if (iter->first == i)
					{
						break;
					}
				}
				long long toMove = (iter->second % (listSize - 1) + (listSize - 1)) % (listSize - 1);

				for (long long j = 0; j < toMove; ++j)
				{
					auto jiter = iter;
					++jiter;
					if (jiter == mixingList.end())
					{
						jiter = mixingList.begin();
					}
					std::swap(*iter, *jiter);
					++iter;
					if (iter == mixingList.end())
					{
						iter = mixingList.begin();
					}
				}
			}
		}

		// find 0 and add coords.
		long long groveCoords = 0;
		for (auto iter = mixingList.begin(); iter != mixingList.end(); ++iter)
		{
			if (iter->second == 0)
			{
				for (int i = 0; i < 3; ++i)
				{
					for (int j = 0; j < 1000; ++j)
					{
						++iter;
						if (iter == mixingList.end())
						{
							iter = mixingList.begin();
						}
					}
					groveCoords += iter->second;
				}
				break;
			}
		}
		return groveCoords;
	};
	long long groveCoords = MixList(1, 1, mixingList);
	std::cout << "\tGrove Coordinates 1 Mix: " << groveCoords << std::endl;
	groveCoords = MixList(811589153L, 10, mixingList);
	std::cout << "\tGrove Coordinates 10 Mixes: " << groveCoords << std::endl;
}

void Day21(InputFile& input)
{
	std::cout << "Day 21" << std::endl;

	struct Monkey
	{
		int id = 0;
		char op = '+';
		long long literalValue = -1;
		bool valid = false;
		bool cached = false;
		long long cachedValue = 0;
		int waitingOnID1 = 0;
		int waitingOnID2 = 0;

		long long Resolve(std::map<int, Monkey>& monkeys)
		{
			if (literalValue != -1)
			{
				valid = true;
				cached = true;
				cachedValue = literalValue;
				return literalValue;
			}
			if (cached && valid)
				return cachedValue;

			long long op1 = monkeys[waitingOnID1].Resolve(monkeys);
			long long op2 = monkeys[waitingOnID2].Resolve(monkeys);
			long long result;
			switch (op)
			{
			case '+':
				result = op1 + op2;
				break;
			case '-':
				result = op1 - op2;
				break;
			case '*':
				result = op1 * op2;
				break;
			case '/':
				result = op1 / op2;
				break;
			default:
				std::cout << "\twtf is a " << op << std::endl;
				result = 0;
			}
			cachedValue = result;
			cached = true;
			valid = true;
			return result;
		}

		bool InvalidateIfAncestorOf(int idToInvalidate, std::map<int, Monkey>& monkeys)
		{
			if (idToInvalidate == id)
			{
				valid = false;
				return true;
			}
			else if (literalValue == -1)
			{
				bool invChild1 = monkeys[waitingOnID1].InvalidateIfAncestorOf(idToInvalidate, monkeys);
				bool invChild2 = monkeys[waitingOnID2].InvalidateIfAncestorOf(idToInvalidate, monkeys);
				if (invChild1 || invChild2)
				{
					valid = false;
					return true;
				}
			}
			return false;
		}
	};

	std::map<std::string, int> nameToID;
	int idCounter = 0;
	auto GetID = [&idCounter, &nameToID](std::string name) -> int
	{
		auto iter = nameToID.find(name);
		if (iter == nameToID.end())
		{
			nameToID[name] = idCounter++;
			return nameToID[name];
		}
		return iter->second;
	};

	std::map<int, Monkey> monkeys;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::stringstream ss(input.lines[i]);
		std::string name;
		ss >> name;
		int id = GetID(name.substr(0, 4)); // don't include the ':' at the end.
		Monkey& monkey = monkeys[id];
		monkey.id = id;

		if (input.lines[i].size() < 16)
		{
			// this monkey has a literal.
			ss >> monkey.literalValue;
		}
		else
		{
			ss >> name >> monkey.op;
			monkey.waitingOnID1 = GetID(name);
			ss >> name;
			monkey.waitingOnID2 = GetID(name);
		}
	}

	int rootID = GetID(std::string("root"));
	Monkey& rootMonkey = monkeys[rootID];
	long long rootNumber = rootMonkey.Resolve(monkeys);
	std::cout << "\tRoot Monkey Yells: " << rootNumber << std::endl;

	int humnID = GetID(std::string("humn"));
	rootMonkey.InvalidateIfAncestorOf(humnID, monkeys);
	int currentID;
	long long targetValue;
	if (monkeys[rootMonkey.waitingOnID1].valid)
	{
		// child 2 needs to change
		targetValue = monkeys[rootMonkey.waitingOnID1].cachedValue;
		currentID = rootMonkey.waitingOnID2;
	}
	else
	{
		// child 1 needs to change
		targetValue = monkeys[rootMonkey.waitingOnID2].cachedValue;
		currentID = rootMonkey.waitingOnID1;
	}

	int levelsDeep = 0;
	while (currentID != humnID && monkeys[currentID].literalValue == -1)
	{
		Monkey& currentMonkey = monkeys[currentID];
		Monkey& child1 = monkeys[currentMonkey.waitingOnID1];
		Monkey& child2 = monkeys[currentMonkey.waitingOnID2];
		if (child1.valid && !child2.valid)
		{
			switch (currentMonkey.op)
			{
			case '+':
				targetValue -= child1.cachedValue;
				break;
			case '*':
				targetValue /= child1.cachedValue;
				break;
			case '-':
				targetValue = child1.cachedValue - targetValue;
				break;
			case '/':
				targetValue = child1.cachedValue / targetValue;
				break;
			}
			currentID = child2.id;
		}
		else if (child2.valid && !child1.valid)
		{
			switch (currentMonkey.op)
			{
			case '+':
				targetValue -= child2.cachedValue;
				break;
			case '*':
				targetValue /= child2.cachedValue;
				break;
			case '-':
				targetValue += child2.cachedValue;
				break;
			case '/':
				targetValue *= child2.cachedValue;
				break;
			}
			currentID = child1.id;
		}
	}
	std::cout << "\tSet HUMN to: " << targetValue << std::endl;
}

void Day22(InputFile& input)
{
	std::cout << "Day 22" << std::endl;

	int mapLines = input.lines.size() - 2;
	std::string& instructions = input.lines[mapLines + 1];

	// find starting column.
	int startX = 0;
	for (int i = 0; i < input.lines[0].size(); ++i)
	{
		if (input.lines[0][i] == '.')
		{
			startX = i;
			break;
		}
	}
	int posX = startX;
	int posY = 0;
	int facing = 0; // 0 - right, 1 - down, 2 - left, 3 - up.

	auto IsValid = [&input, &mapLines](int x, int y) -> bool
	{
		if (y >= 0 && y < mapLines)
		{
			if (x >= 0 && x < input.lines[y].size())
			{
				if (input.lines[y][x] != ' ')
				{
					return true;
				}
			}
		}
		return false;
	};

	auto IsWalkable = [&input](int x, int y) -> bool
	{
		if (input.lines[y][x] != '#')
		{
			return true;
		}
		return false;
	};

	auto MarkFacing = [&input](int x, int y, int facing)
	{
		switch (facing)
		{
		case 0:
			input.lines[y][x] = '>';
			break;
		case 1:
			input.lines[y][x] = 'v';
			break;
		case 2:
			input.lines[y][x] = '<';
			break;
		case 3:
			input.lines[y][x] = '^';
			break;
		}
	};

	int instructionOffset = 0;
	while (true)
	{
		// parse next instruction.
		const char* leftOrRight = "LR";
		int nextInstructionEndChar = instructions.find_first_of(leftOrRight, instructionOffset);
		char* end;
		int numSteps = std::strtol(instructions.substr(instructionOffset, nextInstructionEndChar - instructionOffset).c_str(), &end, 0);
		while (numSteps > 0)
		{
			int nextX = posX, nextY = posY;
			switch (facing)
			{
			case 0:
				nextX = posX + 1;
				break;
			case 1:
				nextY = posY + 1;
				break;
			case 2:
				nextX = posX - 1;
				break;
			case 3:
				nextY = posY - 1;
				break;
			}
			if (IsValid(nextX, nextY))
			{
				if (IsWalkable(nextX, nextY))
				{
					posX = nextX;
					posY = nextY;
					MarkFacing(posX, posY, facing);
				}
				else
				{
					// hit a wall.
					numSteps = 0;
					break;
				}
			}
			else
			{
				// off the map, loop back around.
				int nextX = posX, nextY = posY;
				do
				{
					switch (facing)
					{
					case 0:
						--nextX;
						break;
					case 1:
						--nextY;
						break;
					case 2:
						++nextX;
						break;
					case 3:
						++nextY;
						break;
					}
				} while (IsValid(nextX, nextY));
				switch (facing) // always go 1 too far in above loop, so correct that here.
				{
				case 0:
					++nextX;
					break;
				case 1:
					++nextY;
					break;
				case 2:
					--nextX;
					break;
				case 3:
					--nextY;
					break;
				}
				if (IsWalkable(nextX, nextY))
				{
					posX = nextX;
					posY = nextY;
					MarkFacing(posX, posY, facing);
				}
				else
				{
					// hit a wall on the other side, cancel loop.
					numSteps = 0;
					break;
				}
			}
			--numSteps;
		}
		if (instructions[nextInstructionEndChar] == 'L')
		{
			facing = (facing - 1 + 4) % 4;
			MarkFacing(posX, posY, facing);
		}
		else if (instructions[nextInstructionEndChar] == 'R')
		{
			facing = (facing + 1) % 4;
			MarkFacing(posX, posY, facing);
		}
		else if (nextInstructionEndChar == -1)
		{
			break;
		}
		instructionOffset = nextInstructionEndChar + 1;
	}
	long long password = 1000 * (posY + 1) + 4 * (posX + 1) + facing;
	std::cout << "\tFinal Password: " << password << std::endl;

	//for (int i = 0; i < input.lines.size(); ++i)
	//{
	//	std::cout << input.lines[i] << std::endl;
	//}
}

void Day23(InputFile& input)
{
	std::cout << "Day 23" << std::endl;

	struct Elf
	{
		int x = 0;
		int y = 0;
		bool positionsOccupied[8] = {}; // N, NE, E, SE, S, SW, W, NW
		int proposedX = 0;
		int proposedY = 0;
	};
	std::vector<Elf> elves;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		for (int j = 0; j < input.lines[i].size(); ++j)
		{
			if (input.lines[i][j] == '#')
			{
				Elf elf;
				elf.x = j;
				elf.y = i;
				elves.push_back(elf);
			}
		}
	}

	auto ScanMap = [&elves](int roundNumber)
	{
		for (int i = 0; i < elves.size(); ++i)
		{
			for (int j = 0; j < elves.size(); ++j)
			{
				if (i != j)
				{
					int diffX = elves[j].x - elves[i].x;
					int diffY = elves[j].y - elves[i].y;
					if (abs(diffX) <= 1 && abs(diffY) <= 1)
					{
						if (diffX == 0 && diffY == -1)
							elves[i].positionsOccupied[0] = true;
						else if (diffX == 1 && diffY == -1)
							elves[i].positionsOccupied[1] = true;
						else if (diffX == 1 && diffY == 0)
							elves[i].positionsOccupied[2] = true;
						else if (diffX == 1 && diffY == 1)
							elves[i].positionsOccupied[3] = true;
						else if (diffX == 0 && diffY == 1)
							elves[i].positionsOccupied[4] = true;
						else if (diffX == -1 && diffY == 1)
							elves[i].positionsOccupied[5] = true;
						else if (diffX == -1 && diffY == 0)
							elves[i].positionsOccupied[6] = true;
						else if (diffX == -1 && diffY == -1)
							elves[i].positionsOccupied[7] = true;
					}
				}
			}
		}

		for (int i = 0; i < elves.size(); ++i)
		{
			bool anyOccupied = false;
			for (int j = 0; j < 8; ++j)
			{
				if (elves[i].positionsOccupied[j])
				{
					anyOccupied = true;
					break;
				}
			}
			elves[i].proposedX = elves[i].x;
			elves[i].proposedY = elves[i].y;
			if (anyOccupied)
			{
				std::function<bool()> Moves[4] = {
					[&]() -> bool {
						if (!elves[i].positionsOccupied[7] && !elves[i].positionsOccupied[0] && !elves[i].positionsOccupied[1]) { --elves[i].proposedY; return true; }
						return false;
					},
					[&]() -> bool {
						if (!elves[i].positionsOccupied[3] && !elves[i].positionsOccupied[4] && !elves[i].positionsOccupied[5]) { ++elves[i].proposedY; return true; }
						return false;
					},
					[&]() -> bool {
						if (!elves[i].positionsOccupied[5] && !elves[i].positionsOccupied[6] && !elves[i].positionsOccupied[7]) { --elves[i].proposedX; return true; }
						return false;
					},
					[&]() -> bool {
						if (!elves[i].positionsOccupied[1] && !elves[i].positionsOccupied[2] && !elves[i].positionsOccupied[3]) { ++elves[i].proposedX; return true; }
						return false;
					}
				};

				for (int j = 0; j < 4; ++j)
				{
					int roundOffset = (roundNumber + j) % 4;
					if (Moves[roundOffset]())
					{
						break;
					}
				}

				for (int j = 0; j < 8; ++j)
				{
					elves[i].positionsOccupied[j] = false;
				}
			}
		}
	};

	auto UpdatePositions = [&elves]() -> bool
	{
		bool anyElfMoves = false;
		for (int i = 0; i < elves.size(); ++i)
		{
			bool collision = false;
			for (int j = 0; j < elves.size(); ++j)
			{
				if (i != j)
				{
					if (elves[i].proposedX == elves[j].proposedX && elves[i].proposedY == elves[j].proposedY)
					{
						collision = true;
						break;
					}
				}
			}
			if (!collision)
			{
				if (elves[i].x != elves[i].proposedX || elves[i].y != elves[i].proposedY)
				{
					anyElfMoves = true;
				}
				elves[i].x = elves[i].proposedX;
				elves[i].y = elves[i].proposedY;
			}
		}
		return anyElfMoves;
	};

	auto DrawMap = [&elves]()
	{
		int minX = INT_MAX;
		int minY = INT_MAX;
		int maxX = INT_MIN;
		int maxY = INT_MIN;
		for (int i = 0; i < elves.size(); ++i)
		{
			minX = std::min(minX, elves[i].x);
			minY = std::min(minY, elves[i].y);
			maxX = std::max(maxX, elves[i].x);
			maxY = std::max(maxY, elves[i].y);
		}
		// max plus 1 to be an inclusive range.
		++maxX;
		++maxY;

		int rangeX = maxX - minX;
		int rangeY = maxY - minY;
		std::vector<std::string> lines;
		for (int i = 0; i < rangeY; ++i)
		{
			lines.push_back(std::string(rangeX, '.'));
		}
		for (int i = 0; i < elves.size(); ++i)
		{
			int relativeY = elves[i].y - minY;
			int relativeX = elves[i].x - minX;
			lines[relativeY][relativeX] = '#';
		}
		for (int i = 0; i < rangeY; ++i)
		{
			std::cout << lines[i] << std::endl;
		}
	};

	int numRounds = 0;
	for (; numRounds < 10; ++numRounds)
	{
		ScanMap(numRounds);
		UpdatePositions();
		//std::cout << "round " << i + 1 << std::endl;
		//DrawMap();
	}

	// find smallest rectangle.
	int minX = INT_MAX;
	int minY = INT_MAX;
	int maxX = INT_MIN;
	int maxY = INT_MIN;
	for (int i = 0; i < elves.size(); ++i)
	{
		minX = std::min(minX, elves[i].x);
		minY = std::min(minY, elves[i].y);
		maxX = std::max(maxX, elves[i].x);
		maxY = std::max(maxY, elves[i].y);
	}
	// max plus 1 to be an inclusive range.
	++maxX;
	++maxY;

	int rectArea = (maxY - minY) * (maxX - minX);
	int groundTiles = rectArea - elves.size();
	std::cout << "\tEmpty Ground Tiles: " << groundTiles << std::endl;

#ifdef TOOSLOW
	while (true)
	{
		ScanMap(numRounds);
		if (!UpdatePositions())
		{
			break;
		}
		++numRounds;
		//std::cout << "round " << i + 1 << std::endl;
		//DrawMap();
	}
	std::cout << "\tRounds Until End: " << numRounds + 1 << std::endl;
#else
	std::cout << "\tRounds Until End: " << "TOO SLOW" << std::endl;
#endif
}

void Day24(InputFile& input)
{
	std::cout << "Day 24" << std::endl;

	struct Blizzard
	{
		int x = 0;
		int y = 0;
		int facing = 0; // up, right, down, left
	};

	std::vector<Blizzard> blizzards;
	int mapWidth = input.lines[0].size() - 2;
	int mapHeight = input.lines.size() - 2;
	for (int i = 1; i < input.lines.size() - 1; ++i)
	{
		for (int j = 1; j < input.lines[i].size() - 1; ++j)
		{
			if (input.lines[i][j] != '.')
			{
				Blizzard b;
				b.x = j;
				b.y = i;
				switch (input.lines[i][j])
				{
				case '^':
					b.facing = 0;
					break;
				case '>':
					b.facing = 1;
					break;
				case 'v':
					b.facing = 2;
					break;
				case '<':
					b.facing = 3;
					break;
				}
				blizzards.push_back(b);
			}
		}
	}

	auto TickBlizzards = [mapWidth, mapHeight](std::vector<Blizzard>& blizzards)
	{
		for (auto iter = blizzards.begin(); iter != blizzards.end(); ++iter)
		{
			switch (iter->facing)
			{
			case 0:
				--iter->y;
				break;
			case 1:
				++iter->x;
				break;
			case 2:
				++iter->y;
				break;
			case 3:
				--iter->x;
				break;
			}
			if (iter->y <= 0)
			{
				iter->y = mapHeight;
			}
			else if (iter->y > mapHeight)
			{
				iter->y = 1;
			}
			else if (iter->x <= 0)
			{
				iter->x = mapWidth;
			}
			else if (iter->x > mapWidth)
			{
				iter->x = 1;
			}
		}
	};

	auto venture = [&TickBlizzards, &blizzards, &input, &mapWidth, &mapHeight](int startX, int startY, int endX, int endY) -> int
	{
		struct GameState
		{
			int minutes = 0;
			int stepsTaken = 0;
			int x = 1;
			int y = 0;
			bool dupe = false;
		};
		std::vector<GameState> survivingStates;
		GameState start;
		start.x = startX;
		start.y = startY;
		survivingStates.push_back(start);
		int minutes = 0;
		while (true)
		{
			bool endFound = false;
			std::vector<GameState> nextTickStates;
			for (int i = 0; i < survivingStates.size(); ++i)
			{
				if (survivingStates[i].dupe)
					continue;
				GameState& gs = survivingStates[i];
				if (gs.x == endX && gs.y == endY)
				{
					endFound = true;
					break;
				}
				if (gs.x >= 1)
				{
					GameState ntgs = gs;
					--ntgs.x;
					++ntgs.minutes;
					++ntgs.stepsTaken;
					nextTickStates.push_back(ntgs);
				}
				if (gs.x < input.lines[0].size() - 1)
				{
					GameState ntgs = gs;
					++ntgs.x;
					++ntgs.minutes;
					++ntgs.stepsTaken;
					nextTickStates.push_back(ntgs);
				}
				if (gs.y >= 1)
				{
					GameState ntgs = gs;
					--ntgs.y;
					++ntgs.minutes;
					++ntgs.stepsTaken;
					nextTickStates.push_back(ntgs);
				}
				if (gs.y < input.lines.size() - 1)
				{
					GameState ntgs = gs;
					++ntgs.y;
					++ntgs.minutes;
					++ntgs.stepsTaken;
					nextTickStates.push_back(ntgs);
				}
				{
					GameState ntgs = gs;
					++ntgs.minutes;
					nextTickStates.push_back(ntgs);
				}
			}
			survivingStates.clear();
			TickBlizzards(blizzards);
			if (endFound)
				return minutes;
			for (int i = 0; i < nextTickStates.size(); ++i)
			{
				for (int j = i + 1; j < nextTickStates.size(); ++j)
				{
					if (nextTickStates[i].x == nextTickStates[j].x && nextTickStates[i].y == nextTickStates[j].y)
					{
						if (nextTickStates[i].stepsTaken < nextTickStates[j].stepsTaken)
							nextTickStates[j].dupe = true;
						else
							nextTickStates[i].dupe = true;
					}
				}
			}
			for (auto iter = nextTickStates.begin(); iter != nextTickStates.end();)
			{
				if (iter->dupe || input.lines[iter->y][iter->x] == '#')
					nextTickStates.erase(iter);
				else
					++iter;
			}
			for (auto iter = nextTickStates.begin(); iter != nextTickStates.end();)
			{
				bool collision = false;
				for (auto bliter = blizzards.begin(); bliter != blizzards.end(); ++bliter)
				{
					if (iter->x == bliter->x && iter->y == bliter->y)
					{
						collision = true;
						break;
					}
				}
				if (collision)
					nextTickStates.erase(iter);
				else
					++iter;
			}
			survivingStates = std::move(nextTickStates);
			++minutes;
		}
	};
	
#ifdef TOOSLOW
	int minutes = venture(1, 0, mapWidth, mapHeight + 1);
	std::cout << "\tFewest Minutes One-Way: " << minutes << std::endl;
	minutes += venture(mapWidth, mapHeight + 1, 1, 0) + 1;
	minutes += venture(1, 0, mapWidth, mapHeight + 1) + 1;
	std::cout << "\tFewest Minutes Three-Way: " << minutes << std::endl;
#else
	std::cout << "\tFewest Minutes One-Way: " << "TOO SLOW" << std::endl;
	std::cout << "\tFewest Minutes Three-Way: " << "TOO SLOW" << std::endl;
#endif
}
#pragma optimize("", off)
void Day25(InputFile& input)
{
	std::cout << "Day 25" << std::endl;

	unsigned long long totalNum = 0;
	for (int i = 0; i < input.lines.size(); ++i)
	{
		std::string& currLine = input.lines[i];
		long long currNum = 0;
		for (int j = currLine.size() - 1; j >= 0; --j)
		{
			unsigned long long currPlace = pow(5, (currLine.size() - 1 - j));
			switch (currLine[j])
			{
			case '=':
				currNum += currPlace * -2;
				break;
			case '-':
				currNum += currPlace * -1;
				break;
			case '1':
				currNum += currPlace;
				break;
			case '2':
				currNum += currPlace * 2;
				break;
			case '0':
				currNum += currPlace * 0;
				break;
			}
		}
		totalNum += currNum;
	}

	long long totalCopy = totalNum;
	int numPowersOf5 = 0;
	long long maxRepresentable = 0;
	int i = 0;
	while (totalCopy)
	{
		totalCopy /= 5;
		++numPowersOf5;
		maxRepresentable += pow(5, ++i);
	}

	maxRepresentable /= 5;
	totalCopy = totalNum;
	std::string output = "";
	for (int i = numPowersOf5 - 1; i >= 0; --i)
	{
		long long nextLargestPowerOf5 = pow(5, i);
		maxRepresentable /= 5;
		if (totalCopy > 0 && totalCopy - (nextLargestPowerOf5 * 2) >= -2 * maxRepresentable)
		{
			output.push_back('2');
			totalCopy -= nextLargestPowerOf5 * 2;
		}
		else if (totalCopy > 0 && totalCopy - nextLargestPowerOf5 >= -2 * maxRepresentable)
		{
			output.push_back('1');
			totalCopy -= nextLargestPowerOf5;
		}
		else if (totalCopy < 0 && totalCopy + (nextLargestPowerOf5 * 2) <= 2 * maxRepresentable)
		{
			output.push_back('=');
			totalCopy += nextLargestPowerOf5 * 2;
		}
		else if (totalCopy < 0 && totalCopy + nextLargestPowerOf5 <= 2 * maxRepresentable)
		{
			output.push_back('-');
			totalCopy += nextLargestPowerOf5;
		}
		else
		{
			output.push_back('0');
		}
	}
	std::cout << "\tSNAFU Output: " << output << std::endl;
}
#pragma optimize("", on)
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
	Day18(inputFiles[fileIndex++]);
	Day19(inputFiles[fileIndex++]);
	Day20(inputFiles[fileIndex++]);
	Day21(inputFiles[fileIndex++]);
	Day22(inputFiles[fileIndex++]);
	Day23(inputFiles[fileIndex++]);
	Day24(inputFiles[fileIndex++]);
	Day25(inputFiles[fileIndex++]);

	std::system("pause");
	return 0;
}