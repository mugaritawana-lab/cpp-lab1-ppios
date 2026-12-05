#pragma once

#include <iosfwd>
#include <string>

/** @brief An instruction and its next rule labels. */
struct Rule {
    enum class Action { Mark, Erase, MoveRight, MoveLeft, IfMarked, Halt };

    int label = 0;
    Action action = Action::Halt;
    int next = 0;
    int alternate = 0;

    static Action parseAction(const std::string& token);
    static std::string actionName(Action action);
    friend bool operator==(const Rule& lhs, const Rule& rhs) noexcept;
    friend bool operator!=(const Rule& lhs, const Rule& rhs) noexcept;
    friend std::ostream& operator<<(std::ostream& out, const Rule& rule);
    friend std::istream& operator>>(std::istream& in, Rule& rule);
};
