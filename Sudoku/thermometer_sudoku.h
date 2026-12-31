#pragma once

#include "sudoku.h"

class ThermometerSudoku final : public Sudoku
{
	using Super = Sudoku;

	using Thermometer = std::vector<Position>;

public:
	std::string_view GetName() const override;
	void InitializeConstraints() override;

protected:
	void ReadExtraConstraints(std::istream& in) override;
	void CheckRead() const override;

private:
	std::vector<Thermometer> Thermometers;
};
