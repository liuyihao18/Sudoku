#pragma once

#include "common.h"

namespace Utils
{
	void CheckContinuous(const Position& p1, const Position& p2, size_t minDistance = 1,
						 std::string_view sudokuName = ""sv);

	void CheckContinuous(const std::vector<Position>& positions, size_t minDistance = 1,
						 std::string_view sudokuName = ""sv);

	void CheckAreaContinuous(const std::vector<Position>& positions, size_t threshold = 1,
							 std::string_view sudokuName = ""sv);
}
