#pragma once

#include "sudoku.h"

class WindowSudoku final : public Sudoku
{
	using Super = Sudoku;

	using Window = std::pair<Position, Position>;

public:
	std::string_view GetName() const override;
	void InitializeConstraints() override;

protected:
	void ReadExtraConstraints(std::istream &in) override;
	void CheckRead() const override;

private:
	std::vector<Window> Windows;
};
