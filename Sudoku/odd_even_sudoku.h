#pragma once

#include "sudoku.h"

class OddEvenSudoku final : public Sudoku
{
	using Super = Sudoku;

public:
	std::string_view GetName() const override;
	void InitializeConstraints() override;

protected:
	void ReadExtraConstraints(std::istream& in) override;

private:
	std::vector<Position> Odd;
	std::vector<Position> Even;
};
