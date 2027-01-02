#pragma once

#include "sudoku.h"

class SandwichSudoku final : public Sudoku
{
	using Super = Sudoku;

public:
	std::string_view GetName() const override;

protected:
	void ReadExtraConstraints(std::istream& in) override;
	void CheckExtraConstraints() const override;
	void InitExtraConstraints() override;

private:
	std::vector<NumType> RowSandwiches;
	std::vector<NumType> ColSandwiches;
};
