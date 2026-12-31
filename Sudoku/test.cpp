#include "stdafx.h"

#include "registry.h"

void SolveSudoku(const std::filesystem::path& path);

namespace
{
	void TestSudoku(const std::string& dirName)
	{
		for (size_t i = 1; i <= 5; i++)
		{
			const auto filename = "sudoku"s + std::to_string(i) + ".txt"s;
			std::filesystem::path path(dirName + filename);
			SolveSudoku(path);
		}
	}
}

void TestAll()
{
	const auto start = std::chrono::system_clock::now();
	std::cout << "*** 开始批量测试 ***\n\n"sv;

	for (const auto& [type, metaData] : Registry::GetInstance().GetRegistrants())
	{
		TestSudoku(metaData.TestDataPath);
	}

	const auto end = std::chrono::system_clock::now();
	const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
	std::cout << "*** 总用时："sv << duration << " ***\n"sv;
}
