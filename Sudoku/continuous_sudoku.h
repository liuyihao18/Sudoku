#pragma once

#include "sudoku.h"

class ContinuousSudoku final : public Sudoku
{
	using Super = Sudoku;

public:
	std::string_view GetName() const override;
	void InitializeConstraints() override;

	void Read(std::istream& in) override;

protected:
	void CheckRead() const override;

private:
	std::vector<std::pair<Position, Position>> ContinuousPositions;
};
