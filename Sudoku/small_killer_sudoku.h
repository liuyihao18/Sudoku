#pragma once

#include "killer_sudoku.h"

class SmallKillerSudoku : public KillerSudoku
{
	using Super = Sudoku;

public:
	std::string_view GetName() const override;
	void InitializeConstraints() override;

protected:
	void ReadExtraConstraints(std::istream& in) override;
	void CheckRead() const override;

private:
	std::vector<NumType> NorthwestSmallKiller;
	std::vector<NumType> NortheastSmallKiller;
	std::vector<NumType> SoutheastSmallKiller;
	std::vector<NumType> SouthwestSmallKiller;
};