#include "stdafx.h"

#include "io.h"

bool IO::ParseLine(const std::string& line, std::vector<NumType>& nums,
				   const std::string_view sudokuName)
{
	if (line.empty())
	{
		return false;
	}

	std::istringstream iss(line);
	NumType num;
	while (iss >> num)
	{
		nums.emplace_back(num);
	}

	return true;
}

bool IO::ParseLine(const std::string& line, std::vector<Position>& positions, 
				   const std::string_view sudokuName)
{
	if (line.empty())
	{
		return false;
	}

	std::istringstream iss(line);
	Position p;
	while (iss >> p)
	{
		if (p.first < 0 || p.second < 0
			|| p.first >= ROW_SIZE || p.second >= COL_SIZE)
		{
			std::ostringstream os;
			os << "- "sv << sudokuName << "输入错误："sv
				<< p << "\n"sv;
			std::cerr << os.str();
			throw std::runtime_error(os.str());
		}
		positions.emplace_back(p);
	}

	return true;
}

bool IO::ParseLine(const std::string& line, NumType& headNum, std::vector<Position>& positions,
				   const std::string_view sudokuName)
{
	if (line.empty())
	{
		return false;
	}

	std::istringstream iss(line);
	iss >> headNum;
	Position p;
	while (iss >> p)
	{
		if (p.first < 0 || p.second < 0
			|| p.first >= ROW_SIZE || p.second >= COL_SIZE)
		{
			std::ostringstream os;
			os << "- "sv << sudokuName << "输入错误："sv
				<< p << "\n"sv;
			std::cerr << os.str();
			throw std::runtime_error(os.str());
		}
		positions.emplace_back(p);
	}

	return true;
}
