// BigInt — Part 1 only (SRS checklist items 1-7)
// Helpers, constructors, destructor, and assignment operator.
// Arithmetic, comparison, unary, and stream operators belong to other parts.

#include <cstdint>
#include <string>

class BigInt {
private:
    std::string number;   // Magnitude only; no '-' character stored here
    bool isNegative;      // Zero is always stored as positive

    // SRS §2.1 / item 1: strip leading zeros and forbid negative zero.
    void removeLeadingZeros() {
        const std::size_t firstNonZero = number.find_first_not_of('0');

        if (firstNonZero == std::string::npos) {
            number = "0";
        } else if (firstNonZero > 0) {
            number.erase(0, firstNonZero);
        }

        if (number == "0") {
            isNegative = false;
        }
    }

    // SRS §2.2 / item 2: compare magnitudes only (signs ignored).
    int compareMagnitude(const BigInt& other) const {
        if (number.length() > other.number.length()) return 1;
        if (number.length() < other.number.length()) return -1;

        if (number > other.number) return 1;
        if (number < other.number) return -1;
        return 0;
    }

public:
    // SRS §3.1 / item 3: default constructor -> zero.
    BigInt() : number("0"), isNegative(false) {}

    // SRS §3.2 / item 4: constructor from int64_t.
    // Strip '-' from to_string() instead of computing -value (INT64_MIN safe).
    BigInt(std::int64_t value) : isNegative(value < 0) {
        number = std::to_string(value);
        if (isNegative) {
            number.erase(number.begin());
        }
        removeLeadingZeros();
    }

    // SRS §3.3 / item 5: constructor from string.
    BigInt(const std::string& str) : isNegative(false) {
        if (!str.empty() && str[0] == '-') {
            isNegative = true;
            number = str.substr(1);
        } else {
            number = str;
        }
        removeLeadingZeros();
    }

    // SRS §3.4 / item 6: copy constructor.
    BigInt(const BigInt& other)
        : number(other.number), isNegative(other.isNegative) {}

    // SRS §3.5: destructor (no owned resources).
    ~BigInt() {}

    // SRS §4.1 / item 7: assignment with self-assignment guard.
    BigInt& operator=(const BigInt& other) {
        if (this == &other) {
            return *this;
        }
        number = other.number;
        isNegative = other.isNegative;
        return *this;
    }
};
