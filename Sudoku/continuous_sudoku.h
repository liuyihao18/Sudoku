#pragma once

#include "sudoku.h"

class ContinuousSudoku final : public Sudoku
{
	using Super = Sudoku;

public:
	std::string_view GetName() const override;
	void InitializeConstraints() override;

protected:
	void ReadExtraConstraints(std::istream& in) override;
	void CheckRead() const override;

private:
	std::vector<std::pair<Position, Position>> ContinuousPositions;
};
