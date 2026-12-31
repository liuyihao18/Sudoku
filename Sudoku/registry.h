#pragma once

#include "meta.h"

class Registry
{
public:
	static Registry& GetInstance();

	Registry(const Registry&) = delete;
	Registry(Registry&&) = delete;
	Registry& operator=(const Registry&) = delete;
	Registry& operator=(Registry&&) = delete;

	bool RegisterSudoku(SudokuType type, SudokuMetaData&& metaData);
	std::shared_ptr<class Sudoku> CreateSudoku(SudokuType type);

	const std::map<SudokuType, SudokuMetaData>& GetRegistrants() { return Registrants; };

private:
	Registry() = default;
	~Registry() = default;

	std::map<SudokuType, SudokuMetaData> Registrants;
};
