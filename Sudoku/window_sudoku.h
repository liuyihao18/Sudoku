#pragma once

#include "sudoku.h"

class WindowSudoku final : public Sudoku
{
	using Super = Sudoku;

	using Window = std::pair<Position, Position>;

public:
	std::string_view GetName() const override;

protected:
	void AddExtraConstraints() override;
	void ReadExtraConstraints(std::istream &in) override;
	void CheckExtraConstraints() const override;

private:
	std::vector<Window> Windows;
};
