#pragma once

#include <array>
#include <cstddef>
#include <iosfwd>
#include <random>
#include <string>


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
