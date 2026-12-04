
#include "FifteenPuzzle.h"

#include <iostream>
#include <cctype>

int main() {
    FifteenPuzzle puzzle;
    char choice;

    do {
        std::cout << "\n=== FIFTEEN PUZZLE ===\n"
                  << "1. Display board\n"
                  << "2. Move empty tile (W/A/S/D)\n"
                  << "3. Restart with a random game\n"
                  << "4. Check solution\n"
                  << "0. Exit\n"
                  << "Choice: ";

        if (!(std::cin >> choice)) {
            break;
        }

        choice = static_cast<char>(
            std::toupper(static_cast<unsigned char>(choice)));

        switch (choice) {
            case '1':
                std::cout << puzzle << '\n';
                break;

            case '2': {
                char direction;
                std::cout << "Direction (W/A/S/D): ";

                if (!(std::cin >> direction)) {
                    return 0;
                }

                direction = static_cast<char>(
                    std::toupper(static_cast<unsigned char>(direction)));

                bool moved = false;

                switch (direction) {
                    case 'W': moved = puzzle.moveUp(); break;
                    case 'S': moved = puzzle.moveDown(); break;
                    case 'A': moved = puzzle.moveLeft(); break;
                    case 'D': moved = puzzle.moveRight(); break;
                    default:
                        std::cout << "Invalid direction.\n";
                        break;
                }

                std::cout << (moved
                    ? "Move completed.\n"
                    : "Invalid move.\n");

                break;
            }

            case '3':
                puzzle.shuffle();
                std::cout << "New game started.\n";
                break;

            case '4':
                std::cout << (puzzle.isSolved()
                    ? "Congratulations! Puzzle solved.\n"
                    : "Puzzle is not solved yet.\n");
                break;

            case '0':
                std::cout << "Goodbye!\n";
                break;

            default:
                std::cout << "Unknown command.\n";
        }

    } while (choice != '0');

    return 0;
}
