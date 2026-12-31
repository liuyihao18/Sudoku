#pragma once

#include "sudoku.h"

class ComparisonSudoku final : public Sudoku
{
	using Super = Sudoku;

public:
	std::string_view GetName() const override;
	
protected:
	void AddExtraConstraints() override;
	void ReadExtraConstraints(std::istream& in) override;

private:
	std::vector<std::pair<Position, Position>> Comparisons;
};
