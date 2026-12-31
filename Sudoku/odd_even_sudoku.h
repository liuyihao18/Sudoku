#pragma once

#include "sudoku.h"

class OddEvenSudoku final : public Sudoku
{
	using Super = Sudoku;

public:
	std::string_view GetName() const override;

protected:
	void ReadExtraConstraints(std::istream& in) override;
	void InitExtraConstraints() override;

private:
	std::vector<Position> Odd;
	std::vector<Position> Even;
};
