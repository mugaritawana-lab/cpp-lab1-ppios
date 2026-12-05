#include "PostMachine.h"

#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>

void PostMachine::addRule(const Rule& rule) {
    if (rule.label <= 0) throw std::invalid_argument("Rule labels must be positive.");
    if (!rules_.emplace(rule.label, rule).second) {
        throw std::invalid_argument("A rule with this label already exists.");
    }
}
bool PostMachine::removeRule(int label) { return rules_.erase(label) != 0; }
const Rule& PostMachine::getRule(int label) const {
    const auto found = rules_.find(label);
    if (found == rules_.end()) throw std::out_of_range("Rule label not found.");
    return found->second;
}
void PostMachine::setStartLabel(int label) {
    if (label <= 0) throw std::invalid_argument("Start label must be positive.");
    currentLabel_ = label;
    halted_ = false;
    steps_ = 0;
}
void PostMachine::load(std::istream& input) {
    PostMachine candidate;
    std::string keyword;
    while (input >> keyword) {
        if (keyword == "TAPE") {
            std::string bits;
            if (!(input >> bits)) throw std::runtime_error("Missing tape contents.");
            std::stringstream tapeInput;
            tapeInput << bits << " 0";
            tapeInput >> candidate.tape_;
            if (!tapeInput) throw std::runtime_error("Invalid tape contents.");
        } else if (keyword == "HEAD") {
            long long position = 0;
            if (!(input >> position)) throw std::runtime_error("Missing head position.");
            // Move the candidate head from its origin.
            while (candidate.tape_.headPosition() < position) candidate.tape_.moveRight();
            while (candidate.tape_.headPosition() > position) candidate.tape_.moveLeft();
        } else if (keyword == "START") {
            int label = 0;
            if (!(input >> label)) throw std::runtime_error("Missing start label.");
            candidate.setStartLabel(label);
        } else if (keyword == "RULE") {
            Rule rule;
            if (!(input >> rule)) throw std::runtime_error("Invalid rule.");
            candidate.addRule(rule);
        } else {
            throw std::runtime_error("Unknown input directive: " + keyword);
        }
    }
    if (!input.eof()) throw std::runtime_error("Error while reading program.");
    if (candidate.rules_.empty()) throw std::runtime_error("Program has no rules.");
    (void)candidate.getRule(candidate.currentLabel_);
    for (const auto& item : candidate.rules_) {
        const Rule& rule = item.second;
        if (rule.action != Rule::Action::Halt) (void)candidate.getRule(rule.next);
        if (rule.action == Rule::Action::IfMarked) (void)candidate.getRule(rule.alternate);
    }
    *this = candidate;
}
bool PostMachine::step() {
    if (halted_) return false;
    const Rule& rule = getRule(currentLabel_);
    ++steps_;
    switch (rule.action) {
        case Rule::Action::Mark: tape_.write(true); currentLabel_ = rule.next; break;
        case Rule::Action::Erase: tape_.write(false); currentLabel_ = rule.next; break;
        case Rule::Action::MoveRight: tape_.moveRight(); currentLabel_ = rule.next; break;
        case Rule::Action::MoveLeft: tape_.moveLeft(); currentLabel_ = rule.next; break;
        case Rule::Action::IfMarked:
            currentLabel_ = tape_.read() ? rule.next : rule.alternate;
            break;
        case Rule::Action::Halt: halted_ = true; break;
    }
    return !halted_;
}
void PostMachine::run(std::size_t maxSteps, bool log, std::ostream* output) {
    std::size_t executed = 0;
    while (!halted_ && executed < maxSteps) {
        step();
        ++executed;
        if (log && output) *output << *this << '\n';
    }
    if (!halted_ && executed == maxSteps) {
        throw std::runtime_error("Execution step limit reached.");
    }
}
bool PostMachine::halted() const noexcept { return halted_; }
std::size_t PostMachine::steps() const noexcept { return steps_; }
const Tape& PostMachine::tape() const noexcept { return tape_; }
Tape& PostMachine::tape() noexcept { return tape_; }
bool operator==(const PostMachine& a, const PostMachine& b) noexcept {
    return a.tape_ == b.tape_ && a.rules_ == b.rules_ &&
           a.currentLabel_ == b.currentLabel_ && a.halted_ == b.halted_ &&
           a.steps_ == b.steps_;
}
bool operator!=(const PostMachine& a, const PostMachine& b) noexcept { return !(a == b); }
std::ostream& operator<<(std::ostream& out, const PostMachine& machine) {
    out << "Step: " << machine.steps_ << ", rule: " << machine.currentLabel_
        << ", halted: " << (machine.halted_ ? "yes" : "no") << '\n'
        << machine.tape_;
    return out;
}
