#pragma once

#include "sudoku.h"

class ContinuousSudoku final : public Sudoku
{
	using Super = Sudoku;

public:
	std::string_view GetName() const override;

protected:
	void AddExtraConstraints() override;
	void ReadExtraConstraints(std::istream& in) override;
	void CheckExtraConstraints() const override;

private:
	std::vector<std::pair<Position, Position>> ContinuousPositions;
};
