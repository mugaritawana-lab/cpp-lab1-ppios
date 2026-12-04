#pragma once

#include <array>
#include <cstddef>
#include <iosfwd>
#include <random>
#include <string>

/**
 * @brief Models a solvable 4x4 sliding-tile (15 Puzzle) game.
 *
 * The blank cell is represented by 0. Cells are stored in row-major order.
 * The class owns only a fixed-size array, so normal value semantics provide
 * safe copying and resource management.
 */
class FifteenPuzzle {
public:
    static constexpr int Side = 4;
    static constexpr int CellCount = Side * Side;

    FifteenPuzzle();
    explicit FifteenPuzzle(const std::array<int, CellCount>& tiles);

    void shuffle();
    bool moveUp();
    bool moveDown();
    bool moveLeft();
    bool moveRight();
    bool moveTile(std::size_t row, std::size_t col);
    int at(std::size_t row, std::size_t col) const;
    bool isSolved() const noexcept;
    std::string toString() const;

    friend bool operator==(const FifteenPuzzle& lhs,
                           const FifteenPuzzle& rhs) noexcept;
    friend bool operator!=(const FifteenPuzzle& lhs,
                           const FifteenPuzzle& rhs) noexcept;
    friend std::ostream& operator<<(std::ostream& out,
                                    const FifteenPuzzle& puzzle);
    friend std::istream& operator>>(std::istream& in, FifteenPuzzle& puzzle);

private:
    std::array<int, CellCount> tiles_{};
    std::size_t blank_ = CellCount - 1;

    static bool isValid(const std::array<int, CellCount>& tiles) noexcept;
    bool moveBlank(int rowDelta, int colDelta);
    int inversionCount() const noexcept;
};
