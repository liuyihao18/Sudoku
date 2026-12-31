#pragma once

#include "sudoku.h"

class DiagonalSudoku final : public Sudoku
{
	using Super = Sudoku;

public:
	std::string_view GetName() const override;

protected:
	void InitExtraConstraints() override;
};
