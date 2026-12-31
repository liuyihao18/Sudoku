#pragma once

#include "killer_sudoku.h"

class SmallKillerSudoku : public KillerSudoku
{
	using Super = Sudoku;

public:
	std::string_view GetName() const override;

protected:
	void AddExtraConstraints() override;
	void ReadExtraConstraints(std::istream& in) override;
	void CheckExtraConstraints() const override;

private:
	std::vector<NumType> NorthwestSmallKiller;
	std::vector<NumType> NortheastSmallKiller;
	std::vector<NumType> SoutheastSmallKiller;
	std::vector<NumType> SouthwestSmallKiller;
};