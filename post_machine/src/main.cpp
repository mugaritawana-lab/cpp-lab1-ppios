
#include "PostMachine.h"

#include <fstream>
#include <iostream>
#include <string>
#include <exception>

int main(int argc, char* argv[]) {
    if (argc < 2 || argc > 3) {
        std::cerr << "Usage: post_machine_cli <program-file> [-log]\n";
        return 1;
    }

    const bool logging = argc == 3 && std::string(argv[2]) == "-log";

    if (argc == 3 && !logging) {
        std::cerr << "Unknown option: " << argv[2] << '\n';
        return 1;
    }

    PostMachine machine;
    std::ifstream file(argv[1]);

    if (!file) {
        std::cerr << "Cannot open file: " << argv[1] << '\n';
        return 1;
    }

    try {
        machine.load(file);

        std::cout << "Program loaded. Initial state:\n"
                  << machine << '\n';

        char choice;

        do {
            std::cout << "\n=== POST MACHINE ===\n"
                      << "1. Execute one step\n"
                      << "2. Execute entire program\n"
                      << "3. Display machine state\n"
                      << "0. Exit\n"
                      << "Choice: ";

            if (!(std::cin >> choice)) {
                break;
            }

            if (choice == '1') {
                machine.step();
                std::cout << machine << '\n';

            } else if (choice == '2') {
                machine.run(100000, logging, &std::cout);

                std::cout << "Execution completed.\n"
                          << machine << '\n';

            } else if (choice == '3') {
                std::cout << machine << '\n';

            } else if (choice != '0') {
                std::cout << "Unknown command.\n";
            }

        } while (choice != '0' && !machine.halted());

    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}