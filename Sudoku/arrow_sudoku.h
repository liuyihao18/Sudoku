#pragma once

#include "sudoku.h"

class ArrowSudoku final : public Sudoku
{
	using Super = Sudoku;

	using Arrow = std::vector<Position>;

public:
	std::string_view GetName() const override;
	void InitializeConstraints() override;

	void Read(std::istream& in) override;

protected:
	void CheckRead() const override;

private:
	std::vector<Arrow> Arrows;
};
