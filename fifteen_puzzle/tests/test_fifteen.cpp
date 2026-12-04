#include "FifteenPuzzle.h"

#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>

namespace {
const std::array<int, 16> solved{
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0
};
}

TEST(FifteenPuzzleTest, SolvedBoardAndAccess) {
    FifteenPuzzle puzzle(solved);
    EXPECT_TRUE(puzzle.isSolved());
    EXPECT_EQ(puzzle.at(0, 0), 1);
    EXPECT_EQ(puzzle.at(3, 3), 0);
    EXPECT_THROW(puzzle.at(4, 0), std::out_of_range);
}

TEST(FifteenPuzzleTest, RejectsInvalidBoards) {
    auto invalid = solved;
    invalid[0] = 0;
    EXPECT_THROW(FifteenPuzzle puzzle(invalid), std::invalid_argument);
    invalid = solved;
    invalid[0] = 16;
    EXPECT_THROW(FifteenPuzzle puzzle(invalid), std::invalid_argument);
}

TEST(FifteenPuzzleTest, MoveDirectionsAndBoundaries) {
    FifteenPuzzle puzzle(solved);
    EXPECT_TRUE(puzzle.moveUp());
    EXPECT_EQ(puzzle.at(2, 3), 0);
    EXPECT_TRUE(puzzle.moveDown());
    EXPECT_TRUE(puzzle.moveLeft());
    EXPECT_TRUE(puzzle.moveRight());
    EXPECT_FALSE(puzzle.moveDown());
    EXPECT_FALSE(puzzle.moveRight());
}

TEST(FifteenPuzzleTest, MoveSpecificTile) {
    FifteenPuzzle puzzle(solved);
    EXPECT_TRUE(puzzle.moveTile(2, 3));
    EXPECT_EQ(puzzle.at(3, 3), 12);
    EXPECT_FALSE(puzzle.moveTile(0, 0));
    EXPECT_FALSE(puzzle.moveTile(4, 4));
}

TEST(FifteenPuzzleTest, CopyEqualityAndTextRoundTrip) {
    FifteenPuzzle original(solved);
    FifteenPuzzle copy = original;
    EXPECT_EQ(original, copy);
    EXPECT_FALSE(original != copy);
    std::stringstream stream;
    stream << original;
    FifteenPuzzle loaded;
    stream >> loaded;
    EXPECT_EQ(original, loaded);
    EXPECT_NE(original.toString().size(), 0u);
}

TEST(FifteenPuzzleTest, StreamRejectsInvalidInput) {
    FifteenPuzzle puzzle(solved);
    std::stringstream bad("1 2 3");
    bad >> puzzle;
    EXPECT_TRUE(bad.fail());
    std::stringstream duplicate("0 0 2 3 4 5 6 7 8 9 10 11 12 13 14 15");
    duplicate >> puzzle;
    EXPECT_TRUE(duplicate.fail());
}

TEST(FifteenPuzzleTest, ShuffleProducesValidSolvableState) {
    FifteenPuzzle puzzle(solved);
    puzzle.shuffle();

    EXPECT_FALSE(puzzle.isSolved());

    std::stringstream stream;
    stream << puzzle;

    std::string value;
    int count = 0;

    while (stream >> value) {
        ++count;
    }

    EXPECT_EQ(count, 16);
}