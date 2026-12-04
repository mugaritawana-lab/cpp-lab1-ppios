#pragma once

#include "Rule.h"
#include "Tape.h"

#include <iosfwd>
#include <map>
#include <string>

/**
 * @brief Executes a deterministic Post-style tape program.
 *
 * File format:
 * TAPE 00100
 * HEAD 0
 * START 1
 * RULE 1 MARK 2
 * RULE 2 RIGHT 3
 * RULE 3 IF_MARKED 4 5
 * RULE 4 HALT
 * RULE 5 ERASE 6
 *
 * Actions: MARK, ERASE, RIGHT, LEFT, IF_MARKED, HALT.
 */
class PostMachine {
public:
    void addRule(const Rule& rule);
    bool removeRule(int label);
    const Rule& getRule(int label) const;
    void setStartLabel(int label);
    void load(std::istream& input);
    bool step();
    void run(std::size_t maxSteps = 100000, bool log = false,
             std::ostream* output = nullptr);
    bool halted() const noexcept;
    std::size_t steps() const noexcept;
    const Tape& tape() const noexcept;
    Tape& tape() noexcept;

    friend bool operator==(const PostMachine& lhs, const PostMachine& rhs) noexcept;
    friend bool operator!=(const PostMachine& lhs, const PostMachine& rhs) noexcept;
    friend std::ostream& operator<<(std::ostream& out, const PostMachine& machine);

private:
    Tape tape_;
    std::map<int, Rule> rules_;
    int currentLabel_ = 1;
    bool halted_ = false;
    std::size_t steps_ = 0;
};
