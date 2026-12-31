#include "stdafx.h"

#include "registry.h"
#include "solver.h"
#include "sudoku.h"
#include "test.h"

namespace
{
	std::string GetCurrentTimestamp()
	{
		const std::chrono::system_clock::time_point timePoint{ std::chrono::system_clock::now() };
		const std::time_t timestamp{ std::chrono::system_clock::to_time_t(timePoint) };
		return std::to_string(timestamp);
	}

	const std::filesystem::path LOG_PATH{ "log/"s + GetCurrentTimestamp() + ".log"s };

	std::shared_ptr<Sudoku> ReadSudoku(std::istream& in)
	{
		int type{};
		in >> type;

		std::shared_ptr<Sudoku> sudoku = Registry::GetInstance().CreateSudoku(static_cast<SudokuType>(type));

		in >> *sudoku;
		sudoku->InitializeConstraints();

		return sudoku;
	}
}

void SolveSudoku(const std::filesystem::path& path)
{
	std::ostringstream os;
	if (!std::filesystem::exists(path))
	{
		os.str(""s);
		os << "Path Not Found: "sv << path << '\n';
		std::cerr << os.str();
		throw std::runtime_error(os.str());
	}
	std::ifstream is(path);
	auto sudoku{ ReadSudoku(is) };
	os.str(""s);
	os << "文件: "sv << path << '\n';
#ifdef _DEBUG
	os << "模式: Debug"sv << '\n';
#elif NDEBUG
	os << "模式: Release"sv << '\n';
#endif
	std::cout << os.str();
	auto start{ std::chrono::system_clock::now() };
	Solver::Solve(*sudoku);
	auto end{ std::chrono::system_clock::now() };
	auto duration{ std::chrono::duration_cast<std::chrono::milliseconds>(end - start) };
	os.str(""s);
	os << "用时: "sv << duration << "\n\n";
	std::cout << os.str();
	std::cout << *sudoku << '\n';
	std::ofstream log(LOG_PATH, std::ios::app);
	log << "文件: "sv << path << '\n';
#ifdef _DEBUG
	log << "模式: Debug\n"sv;
#elif NDEBUG
	log << "模式: Release\n"sv;
#endif
	log << "用时: "sv << duration << "\n\n";
	log << *sudoku << '\n';
}

int main(const int argc, char **argv)
{
	try
	{
		if (argc > 1)
		{
			SolveSudoku(argv[1]);
		}
		else
		{
			TestAll();
		}
	}
	catch (const std::runtime_error &)
	{
		return -1;
	}
	return 0;
}
