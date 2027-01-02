#pragma once

#include "common.h"

namespace Utils
{
	void CheckContinuous(const Position& p1, const Position& p2, size_t minDistance = 1,
						 std::string_view sudokuName = ""sv);

	void CheckContinuous(std::span<const Position> positions, size_t minDistance = 1,
						 std::string_view sudokuName = ""sv);

	void CheckAreaContinuous(std::span<const Position> positions, size_t threshold = 1,
							 std::string_view sudokuName = ""sv);

	bool SatisfySumConstraints(const Sudoku& sudoku, std::span<const Position> positions, NumType sum,
							   size_t i, size_t j, NumType num);
}
