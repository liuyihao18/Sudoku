#pragma once

#include "sudoku.h"

class KillerSudoku : public Sudoku
{
	using Super = Sudoku;

public:
	std::string_view GetName() const override;

protected:	
	void AddExtraConstraints() override;
	void ReadExtraConstraints(std::istream& in) override;
	void CheckExtraConstraints() const override;

	struct Killer
	{
		NumType Sum = 0;
		std::vector<Position> Positions;
	};

protected:
	std::vector<Killer> Killers;
};
