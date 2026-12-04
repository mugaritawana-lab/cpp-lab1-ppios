#include "Rule.h"

#include <istream>
#include <ostream>
#include <stdexcept>

Rule::Action Rule::parseAction(const std::string& token) {
    if (token == "MARK") return Action::Mark;
    if (token == "ERASE") return Action::Erase;
    if (token == "RIGHT") return Action::MoveRight;
    if (token == "LEFT") return Action::MoveLeft;
    if (token == "IF_MARKED") return Action::IfMarked;
    if (token == "HALT") return Action::Halt;
    throw std::invalid_argument("Unknown Post machine action: " + token);
}
std::string Rule::actionName(Action action) {
    switch (action) {
        case Action::Mark: return "MARK";
        case Action::Erase: return "ERASE";
        case Action::MoveRight: return "RIGHT";
        case Action::MoveLeft: return "LEFT";
        case Action::IfMarked: return "IF_MARKED";
        case Action::Halt: return "HALT";
    }
    throw std::invalid_argument("Invalid action value.");
}
bool operator==(const Rule& a, const Rule& b) noexcept {
    return a.label == b.label && a.action == b.action &&
           a.next == b.next && a.alternate == b.alternate;
}
bool operator!=(const Rule& a, const Rule& b) noexcept { return !(a == b); }
std::ostream& operator<<(std::ostream& out, const Rule& rule) {
    out << rule.label << ' ' << Rule::actionName(rule.action);
    if (rule.action == Rule::Action::IfMarked) {
        out << ' ' << rule.next << ' ' << rule.alternate;
    } else if (rule.action != Rule::Action::Halt) {
        out << ' ' << rule.next;
    }
    return out;
}
std::istream& operator>>(std::istream& in, Rule& rule) {
    int label = 0;
    std::string action;
    if (!(in >> label >> action)) return in;
    try {
        Rule candidate;
        candidate.label = label;
        candidate.action = Rule::parseAction(action);
        if (candidate.action == Rule::Action::IfMarked) {
            if (!(in >> candidate.next >> candidate.alternate)) return in;
        } else if (candidate.action != Rule::Action::Halt) {
            if (!(in >> candidate.next)) return in;
        }
        rule = candidate;
    } catch (...) {
        in.setstate(std::ios::failbit);
    }
    return in;
}
