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

	bool RegisterSudoku(SudokuType type, SudokuMetaData&& metaData, std::string&& testDataPath = ""s);
	std::shared_ptr<class Sudoku> CreateSudoku(SudokuType type);

	std::string GetTypeTestDataPath(SudokuType type) const;
	std::vector<std::string> GetAllTestDataPath() const;

private:
	Registry() = default;
	~Registry() = default;

	std::map<SudokuType, SudokuMetaData> AllRegistrants;
	std::map<SudokuType, std::string> AllTestDataPath;
};
