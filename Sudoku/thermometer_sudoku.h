#pragma once

#include "sudoku.h"

class ThermometerSudoku final : public Sudoku
{
	using Super = Sudoku;

	using Thermometer = std::vector<Position>;

public:
	std::string_view GetName() const override;

protected:
	void ReadExtraConstraints(std::istream& in) override;
	void CheckExtraConstraints() const override;
	void InitExtraConstraints() override;

private:
	std::vector<Thermometer> Thermometers;
};
