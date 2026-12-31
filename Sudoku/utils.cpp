#include "stdafx.h"

#include "utils.h"

namespace
{
	size_t Distance(const Position& p1, const Position& p2)
	{
		const size_t deltaI = p1.first <= p2.first ? p2.first - p1.first : p1.first - p2.first;
		const size_t deltaJ = p1.second <= p2.second ? p2.second - p1.second : p1.second - p2.second;
		return deltaI + deltaJ;
	}
}

void Utils::CheckContinuous(const Position& p1, const Position& p2, const size_t minDistance,
							const std::string_view sudokuName)
{
	if (const size_t distance = Distance(p1, p2);
		distance > minDistance)
	{
		std::ostringstream os;
		os << "- "sv << sudokuName << "约束错误："sv
			<< p1 << " -> "sv << p2 << " 不连续\n"sv;
		std::cerr << os.str();
		throw std::runtime_error(os.str());
	}
}

void Utils::CheckContinuous(const std::vector<Position>& positions, const size_t minDistance,
							const std::string_view sudokuName)
{
	for (size_t i = 0, n = positions.size(); i + 1 < n; ++i)
	{
		CheckContinuous(positions[i], positions[i + 1], minDistance, sudokuName);
	}
}

void Utils::CheckAreaContinuous(const std::vector<Position>& positions, size_t threshold,
								const std::string_view sudokuName)
{
	for (size_t i = 0, n = positions.size(); i < n; ++i)
	{
		size_t minDistance = 0xffffffff;
		Position p1 = positions[i];
		for (size_t j = 0; j < n; ++j)
		{
			if (j == i)
			{
				continue;
			}
			Position p2 = positions[j];
			minDistance = std::min(minDistance, Distance(p1, p2));
		}

		if (minDistance > threshold)
		{
			std::ostringstream os;
			os << "- "sv << sudokuName << "约束错误：区域不连续\n"sv;
			std::cerr << os.str();
			throw std::runtime_error(os.str());
		}
	}
}
