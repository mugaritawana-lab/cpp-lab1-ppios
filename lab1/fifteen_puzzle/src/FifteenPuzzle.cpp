#include "FifteenPuzzle.h"

#include <algorithm>
#include <iomanip>
#include <istream>
#include <numeric>
#include <ostream>
#include <stdexcept>
#include <sstream>
#include <vector>
#include <string>

FifteenPuzzle::FifteenPuzzle() {
    std::iota(tiles_.begin(), tiles_.end(), 1);
    tiles_.back() = 0;
    shuffle();
}

FifteenPuzzle::FifteenPuzzle(
    const std::array<int, CellCount>& tiles) : tiles_(tiles) {
    if (!isValid(tiles_)) {
        throw std::invalid_argument("Puzzle must contain each value 0..15 once.");
    }
    blank_ = static_cast<std::size_t>(
        std::find(tiles_.begin(), tiles_.end(), 0) - tiles_.begin());
}

bool FifteenPuzzle::isValid(
    const std::array<int, CellCount>& tiles) noexcept {
    std::array<bool, CellCount> seen{};
    for (int value : tiles) {
        if (value < 0 || value >= CellCount || seen[static_cast<std::size_t>(value)]) {
            return false;
        }
        seen[static_cast<std::size_t>(value)] = true;
    }
    return true;
}

int FifteenPuzzle::inversionCount() const noexcept {
    int count = 0;
    for (int i = 0; i < CellCount; ++i) {
        if (tiles_[static_cast<std::size_t>(i)] == 0) continue;
        for (int j = i + 1; j < CellCount; ++j) {
            if (tiles_[static_cast<std::size_t>(j)] != 0 &&
                tiles_[static_cast<std::size_t>(i)] > tiles_[static_cast<std::size_t>(j)]) {
                ++count;
            }
        }
    }
    return count;
}

void FifteenPuzzle::shuffle() {
    static thread_local std::mt19937 engine(std::random_device{}());
    std::iota(tiles_.begin(), tiles_.end(), 0);
    do {
        std::shuffle(tiles_.begin(), tiles_.end(), engine);
        blank_ = static_cast<std::size_t>(
            std::find(tiles_.begin(), tiles_.end(), 0) - tiles_.begin());
    } while ((inversionCount() + (Side - static_cast<int>(blank_ / Side))) % 2 == 0);
}

bool FifteenPuzzle::moveBlank(int rowDelta, int colDelta) {
    const int row = static_cast<int>(blank_ / Side);
    const int col = static_cast<int>(blank_ % Side);
    const int newRow = row + rowDelta;
    const int newCol = col + colDelta;
    if (newRow < 0 || newRow >= Side || newCol < 0 || newCol >= Side) return false;
    const std::size_t target = static_cast<std::size_t>(newRow * Side + newCol);
    std::swap(tiles_[blank_], tiles_[target]);
    blank_ = target;
    return true;
}

bool FifteenPuzzle::moveUp() { return moveBlank(-1, 0); }
bool FifteenPuzzle::moveDown() { return moveBlank(1, 0); }
bool FifteenPuzzle::moveLeft() { return moveBlank(0, -1); }
bool FifteenPuzzle::moveRight() { return moveBlank(0, 1); }

bool FifteenPuzzle::moveTile(std::size_t row, std::size_t col) {
    if (row >= Side || col >= Side) return false;
    const std::size_t target = row * Side + col;
    const int distance = std::abs(static_cast<int>(target) - static_cast<int>(blank_));
    const bool sameRow = target / Side == blank_ / Side;
    const bool sameCol = target % Side == blank_ % Side;
    if (!((sameRow && distance == 1) || (sameCol && distance == Side))) return false;
    std::swap(tiles_[blank_], tiles_[target]);
    blank_ = target;
    return true;
}

int FifteenPuzzle::at(std::size_t row, std::size_t col) const {
    if (row >= Side || col >= Side) throw std::out_of_range("Puzzle position out of range.");
    return tiles_[row * Side + col];
}

bool FifteenPuzzle::isSolved() const noexcept {
    for (int i = 0; i < CellCount - 1; ++i) {
        if (tiles_[static_cast<std::size_t>(i)] != i + 1) return false;
    }
    return tiles_.back() == 0;
}

std::string FifteenPuzzle::toString() const {
    std::ostringstream out;
    out << *this;
    return out.str();
}

bool operator==(const FifteenPuzzle& lhs, const FifteenPuzzle& rhs) noexcept {
    return lhs.tiles_ == rhs.tiles_;
}
bool operator!=(const FifteenPuzzle& lhs, const FifteenPuzzle& rhs) noexcept {
    return !(lhs == rhs);
}

std::ostream& operator<<(std::ostream& out, const FifteenPuzzle& puzzle) {
    for (int row = 0; row < FifteenPuzzle::Side; ++row) {
        for (int col = 0; col < FifteenPuzzle::Side; ++col) {
            const int value = puzzle.tiles_[static_cast<std::size_t>(
                row * FifteenPuzzle::Side + col)];
            if (value == 0) out << std::setw(3) << ".";
            else out << std::setw(3) << value;
        }
        out << '\n';
    }
    return out;
}

std::istream& operator>>(std::istream& in, FifteenPuzzle& puzzle) {
    std::array<int, FifteenPuzzle::CellCount> values{};

    for (int& value : values) {
        std::string token;

        if (!(in >> token)) {
            return in;
        }

        if (token == ".") {
            value = 0;
        } else {
            try {
                std::size_t position = 0;
                value = std::stoi(token, &position);

                if (position != token.size()) {
                    in.setstate(std::ios::failbit);
                    return in;
                }
            } catch (...) {
                in.setstate(std::ios::failbit);
                return in;
            }
        }
    }

    if (!FifteenPuzzle::isValid(values)) {
        in.setstate(std::ios::failbit);
        return in;
    }

    puzzle = FifteenPuzzle(values);
    return in;
}
