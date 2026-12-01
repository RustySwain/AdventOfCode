#include "Day1.h"

std::vector<BaseDay> RegisterDays()
{
	std::vector<BaseDay> ret;
	ret.push_back(Day1());
	return ret;
}

void ParseInput(std::vector<BaseDay>& days)
{

}

int main(int numArgs, char** argv)
{
	std::vector<BaseDay> days = RegisterDays();
	return 0;
}
