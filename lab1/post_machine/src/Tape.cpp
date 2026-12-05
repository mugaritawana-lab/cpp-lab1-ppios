#include "Tape.h"

#include <istream>
#include <ostream>
#include <sstream>

bool Tape::read() const { return at(head_); }
void Tape::write(bool marked) {
    if (marked) cells_[head_] = true;
    else cells_.erase(head_);
}
void Tape::moveLeft() { --head_; }
void Tape::moveRight() { ++head_; }
long long Tape::headPosition() const noexcept { return head_; }
bool Tape::at(long long position) const {
    const auto found = cells_.find(position);
    return found != cells_.end() && found->second;
}
std::string Tape::window(long long first, std::size_t count) const {
    std::ostringstream out;
    for (std::size_t i = 0; i < count; ++i) {
        const long long position = first + static_cast<long long>(i);
        if (position == head_) out << '[';
        out << (at(position) ? '1' : '0');
        if (position == head_) out << ']';
        if (i + 1 < count) out << ' ';
    }
    return out.str();
}
bool operator==(const Tape& lhs, const Tape& rhs) noexcept {
    return lhs.cells_ == rhs.cells_ && lhs.head_ == rhs.head_;
}
bool operator!=(const Tape& lhs, const Tape& rhs) noexcept { return !(lhs == rhs); }
std::ostream& operator<<(std::ostream& out, const Tape& tape) {
    out << "HEAD " << tape.head_ << " ";
    const long long first = tape.head_ - 5;
    out << tape.window(first, 11);
    return out;
}
std::istream& operator>>(std::istream& in, Tape& tape) {
    std::string bits;
    long long head = 0;
    if (!(in >> bits >> head)) return in;
    Tape candidate;
    candidate.head_ = head;
    for (std::size_t i = 0; i < bits.size(); ++i) {
        if (bits[i] != '0' && bits[i] != '1') {
            in.setstate(std::ios::failbit);
            return in;
        }
        if (bits[i] == '1') candidate.cells_[static_cast<long long>(i)] = true;
    }
    tape = candidate;
    return in;
}
