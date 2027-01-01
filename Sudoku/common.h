#pragma once

using NumType = int16_t;
using Bitmap = uint16_t;
using Position = std::pair<size_t, size_t>;

constexpr size_t INDEX_NONE = -1;

constexpr NumType NUM_SIZE = 9;
constexpr size_t ROW_SIZE = 9;
constexpr size_t COL_SIZE = 9;
constexpr size_t SQUARE_SIZE = 3;
constexpr size_t SQUARE_ROW_SIZE = ROW_SIZE / SQUARE_SIZE;
constexpr size_t SQUARE_COL_SIZE = COL_SIZE / SQUARE_SIZE;
constexpr size_t BOARD_SIZE = ROW_SIZE * COL_SIZE;

static_assert(ROW_SIZE == NUM_SIZE);
static_assert(COL_SIZE == NUM_SIZE);
static_assert(ROW_SIZE == SQUARE_SIZE * SQUARE_ROW_SIZE);
static_assert(COL_SIZE == SQUARE_SIZE * SQUARE_COL_SIZE);
static_assert(SQUARE_SIZE * SQUARE_SIZE == NUM_SIZE);

using BoardType = std::array<NumType, BOARD_SIZE>;
using SpaceMap = std::array<bool, BOARD_SIZE>;
using ConstraintType = std::function<bool(const class Sudoku&, NumType)>;
using ConstraintsType = std::array<std::vector<ConstraintType>, BOARD_SIZE>;

inline size_t K(const size_t i, const size_t j) { return i * COL_SIZE + j; }
inline size_t I(const size_t k) { return k / COL_SIZE; }
inline size_t J(const size_t k) { return k % COL_SIZE; }

inline size_t SquareK(const size_t i, const size_t j)
{
	return i / SQUARE_SIZE * SQUARE_COL_SIZE + j / SQUARE_SIZE;
}

inline bool IsValidPosition(const Position& p)
{
	return p.first < ROW_SIZE && p.second < COL_SIZE;
}

inline std::istream& operator>>(std::istream& in, Position& p)
{
	if (!(in >> p.first))
	{
		return in;
	}
	if (!(in >> p.second))
	{
		std::ostringstream os;
		os << "- 输入错误：("sv << p.first << ", "sv << "?)\n"sv;
		throw std::runtime_error(os.str());
	}
	--p.first;
	--p.second;
	return in;
}

inline std::ostream& operator<<(std::ostream& out, const Position& p)
{
	return out << "("sv << p.first + 1 << ", "sv << p.second + 1 << ")"sv;
}
