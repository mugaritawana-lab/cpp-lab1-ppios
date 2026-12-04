#pragma once

#include <cstddef>
#include <iosfwd>
#include <map>
#include <string>

/** @brief Infinite-in-principle binary tape, expanded as needed in both directions. */
class Tape {
public:
    bool read() const;
    void write(bool marked);
    void moveLeft();
    void moveRight();
    long long headPosition() const noexcept;
    bool at(long long position) const;
    std::string window(long long first, std::size_t count) const;

    friend bool operator==(const Tape& lhs, const Tape& rhs) noexcept;
    friend bool operator!=(const Tape& lhs, const Tape& rhs) noexcept;
    friend std::ostream& operator<<(std::ostream& out, const Tape& tape);
    friend std::istream& operator>>(std::istream& in, Tape& tape);

private:
    std::map<long long, bool> cells_;
    long long head_ = 0;
};
