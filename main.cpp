#include <iostream>
#include <algorithm>
#include <string>
#include <stdexcept>
#include <vector>
#include <cstdint>
using namespace std;

class BigInt {
    string number;    // Stores the absolute value as a string
    bool isNegative;  // True if number is negative

    // Remove unnecessary leading zeros from the number string
    void removeLeadingZeros() {
        if (number.empty()) {
            number = "0";
        }

        size_t firstNonZero = number.find_first_not_of('0');

        if (firstNonZero == string::npos) {
            number = "0";
            isNegative = false;
        }
        else {
            number = number.substr(firstNonZero);
        }
    }

    // Compare absolute values of two BigInts (ignore signs)
    // Returns: 1 if |this| > |other|, 0 if equal, -1 if |this| < |other|
    int compareMagnitude(const BigInt& other) const {
        if (number.length() > other.number.length()) {
            return 1;
        }

        if (number.length() < other.number.length()) {
            return -1;
        }

        if (number > other.number) {
            return 1;
        }

        if (number < other.number) {
            return -1;
        }

        return 0;
    }

public:
    // Default constructor - initialize to zero
    BigInt() : number("0"), isNegative(false) {}

    // Constructor from 64-bit integer
    BigInt(int64_t value) {
        if (value == 0) {
            number = "0";
            isNegative = false;
            return;
        }

        isNegative = value < 0;

        uint64_t magnitude;

        if (value < 0) {
            magnitude = static_cast<uint64_t>(-(value + 1));
            magnitude += 1;
        }
        else {
            magnitude = static_cast<uint64_t>(value);
        }

        number = to_string(magnitude);
        removeLeadingZeros();
    }

    // Constructor from string representation
    BigInt(const string& str) {
        if (str.empty()) {
            throw invalid_argument("Invalid BigInt string");
        }

        size_t start = 0;
        isNegative = false;

        if (str[0] == '-') {
            isNegative = true;
            start = 1;
        }
        else if (str[0] == '+') {
            start = 1;
        }

        if (start == str.length()) {
            throw invalid_argument("Invalid BigInt string");
        }

        for (size_t i = start; i < str.length(); ++i) {
            if (str[i] < '0' || str[i] > '9') {
                throw invalid_argument("Invalid BigInt string");
            }
        }

        number = str.substr(start);
        removeLeadingZeros();
    }

    // Copy constructor
    BigInt(const BigInt& other)
        : number(other.number), isNegative(other.isNegative) {}

    // Destructor
    ~BigInt() {}

    // Assignment operator
    BigInt& operator=(const BigInt& other) {
        if (this != &other) {
            number = other.number;
            isNegative = other.isNegative;
        }

        return *this;
    }

    // Unary negation operator (-x)
    BigInt operator-() const {
        BigInt result(*this);

        if (result.number != "0") {
            result.isNegative = !result.isNegative;
        }

        return result;
    }

    // Unary plus operator (+x)
    BigInt operator+() const {
        return BigInt(*this);
    }

    // Helper function for addition
    static string addDigits(const string& a, const string& b) {
        int i = static_cast<int>(a.length()) - 1;
        int j = static_cast<int>(b.length()) - 1;
        int carry = 0;

        string result;

        while (i >= 0 || j >= 0 || carry) {
            int sum = carry;

            if (i >= 0) {
                sum += a[i] - '0';
                --i;
            }

            if (j >= 0) {
                sum += b[j] - '0';
                --j;
            }

            result.push_back(static_cast<char>('0' + (sum % 10)));
            carry = sum / 10;
        }

        reverse(result.begin(), result.end());

        return result;
    }

    // Helper function for subtraction
    // Assumes a >= b
    static string subtractDigits(const string& a, const string& b) {
        int i = static_cast<int>(a.length()) - 1;
        int j = static_cast<int>(b.length()) - 1;
        int borrow = 0;

        string result;

        while (i >= 0) {
            int diff = (a[i] - '0') - borrow;

            if (j >= 0) {
                diff -= (b[j] - '0');
                --j;
            }

            if (diff < 0) {
                diff += 10;
                borrow = 1;
            }
            else {
                borrow = 0;
            }

            result.push_back(static_cast<char>('0' + diff));
            --i;
        }

        reverse(result.begin(), result.end());

        size_t firstNonZero = result.find_first_not_of('0');

        if (firstNonZero == string::npos) {
            return "0";
        }

        return result.substr(firstNonZero);
    }

    // Addition assignment operator (x += y)
    BigInt& operator+=(const BigInt& other) {
        if (isNegative == other.isNegative) {
            number = addDigits(number, other.number);
        }
        else {
            int comparison = compareMagnitude(other);

            if (comparison == 0) {
                number = "0";
                isNegative = false;
            }
            else if (comparison > 0) {
                number = subtractDigits(number, other.number);
            }
            else {
                number = subtractDigits(other.number, number);
                isNegative = other.isNegative;
            }
        }

        removeLeadingZeros();

        return *this;
    }

    // Subtraction assignment operator (x -= y)
    BigInt& operator-=(const BigInt& other) {
        *this += (-other);

        return *this;
    }

    // Multiplication assignment operator (x *= y)
    BigInt& operator*=(const BigInt& other) {
        if (number == "0" || other.number == "0") {
            number = "0";
            isNegative = false;

            return *this;
        }

        vector<int> result(number.length() + other.number.length(), 0);

        for (int i = static_cast<int>(number.length()) - 1; i >= 0; --i) {
            for (int j = static_cast<int>(other.number.length()) - 1; j >= 0; --j) {
                int product =
                    (number[i] - '0') * (other.number[j] - '0');

                int pos = i + j + 1;

                result[pos] += product;
                result[pos - 1] += result[pos] / 10;
                result[pos] %= 10;
            }
        }

        string resultString;
        size_t start = 0;

        while (start < result.size() - 1 && result[start] == 0) {
            ++start;
        }

        for (size_t i = start; i < result.size(); ++i) {
            resultString.push_back(
                static_cast<char>('0' + result[i])
            );
        }

        number = resultString;
        isNegative = isNegative != other.isNegative;

        removeLeadingZeros();

        return *this;
    }

    // Division assignment operator (x /= y)
    BigInt& operator/=(const BigInt& other) {
        if (other.number == "0") {
            throw runtime_error("Division by zero");
        }

        if (number == "0") {
            return *this;
        }

        if (compareMagnitude(other) < 0) {
            number = "0";
            isNegative = false;

            return *this;
        }

        string quotient;
        string current = "0";

        for (char digit : number) {
            if (current == "0") {
                current = string(1, digit);
            }
            else {
                current += digit;
            }

            size_t firstNonZero =
                current.find_first_not_of('0');

            if (firstNonZero == string::npos) {
                current = "0";
            }
            else {
                current = current.substr(firstNonZero);
            }

            int count = 0;

            while (
                current.length() > other.number.length() ||
                (
                    current.length() == other.number.length() &&
                    current >= other.number
                )
            ) {
                current = subtractDigits(
                    current,
                    other.number
                );

                ++count;
            }

            quotient.push_back(
                static_cast<char>('0' + count)
            );
        }

        size_t firstNonZero =
            quotient.find_first_not_of('0');

        if (firstNonZero == string::npos) {
            number = "0";
            isNegative = false;
        }
        else {
            number = quotient.substr(firstNonZero);
            isNegative = isNegative != other.isNegative;
        }

        removeLeadingZeros();

        return *this;
    }

    // Modulus assignment operator (x %= y)
    BigInt& operator%=(const BigInt& other) {
        if (other.number == "0") {
            throw runtime_error("Division by zero");
        }

        if (number == "0" || compareMagnitude(other) < 0) {
            removeLeadingZeros();

            return *this;
        }

        string originalNumber = number;
        bool originalSign = isNegative;

        string current = "0";

        for (char digit : originalNumber) {
            if (current == "0") {
                current = string(1, digit);
            }
            else {
                current += digit;
            }

            size_t firstNonZero =
                current.find_first_not_of('0');

            if (firstNonZero == string::npos) {
                current = "0";
            }
            else {
                current = current.substr(firstNonZero);
            }

            while (
                current.length() > other.number.length() ||
                (
                    current.length() == other.number.length() &&
                    current >= other.number
                )
            ) {
                current = subtractDigits(
                    current,
                    other.number
                );
            }
        }

        number = current;

        isNegative =
            (number != "0") ? originalSign : false;

        removeLeadingZeros();

        return *this;
    }

    // Pre-increment operator (++x)
    BigInt& operator++() {
        *this += BigInt(1);

        return *this;
    }

    // Post-increment operator (x++)
    BigInt operator++(int) {
        BigInt temp(*this);

        ++(*this);

        return temp;
    }

    // Pre-decrement operator (--x)
    BigInt& operator--() {
        *this -= BigInt(1);

        return *this;
    }

    // Post-decrement operator (x--)
    BigInt operator--(int) {
        BigInt temp(*this);

        --(*this);

        return temp;
    }

    // Convert BigInt to string representation
    string toString() const {
        if (number == "0") {
            return "0";
        }

        return isNegative ? "-" + number : number;
    }

    // Output stream operator
    friend ostream& operator<<(ostream& os, const BigInt& num) {
        os << num.toString();

        return os;
    }

    // Input stream operator
    friend istream& operator>>(istream& is, BigInt& num) {
        string input;

        is >> input;

        if (is) {
            num = BigInt(input);
        }

        return is;
    }

    // Friend declarations for comparison operators
    friend bool operator==(const BigInt& lhs, const BigInt& rhs);
    friend bool operator<(const BigInt& lhs, const BigInt& rhs);
};

// Binary addition operator (x + y)
BigInt operator+(BigInt lhs, const BigInt& rhs) {
    lhs += rhs;

    return lhs;
}

// Binary subtraction operator (x - y)
BigInt operator-(BigInt lhs, const BigInt& rhs) {
    lhs -= rhs;

    return lhs;
}

// Binary multiplication operator (x * y)
BigInt operator*(BigInt lhs, const BigInt& rhs) {
    lhs *= rhs;

    return lhs;
}

// Binary division operator (x / y)
BigInt operator/(BigInt lhs, const BigInt& rhs) {
    lhs /= rhs;

    return lhs;
}

// Binary modulus operator (x % y)
BigInt operator%(BigInt lhs, const BigInt& rhs) {
    lhs %= rhs;

    return lhs;
}

// Equality comparison operator (x == y)
bool operator==(const BigInt& lhs, const BigInt& rhs) {
    if (lhs.number == "0" && rhs.number == "0") {
        return true;
    }

    return lhs.number == rhs.number &&
           lhs.isNegative == rhs.isNegative;
}

// Inequality comparison operator (x != y)
bool operator!=(const BigInt& lhs, const BigInt& rhs) {
    return !(lhs == rhs);
}

// Less-than comparison operator (x < y)
bool operator<(const BigInt& lhs, const BigInt& rhs) {

    // Different signs
    if (lhs.isNegative != rhs.isNegative) {
        return lhs.isNegative;
    }

    // Same number
    if (lhs.number == rhs.number) {
        return false;
    }

    // Both positive
    if (!lhs.isNegative) {

        if (lhs.number.length() != rhs.number.length()) {
            return lhs.number.length() < rhs.number.length();
        }

        return lhs.number < rhs.number;
    }

    // Both negative
    if (lhs.number.length() != rhs.number.length()) {
        return lhs.number.length() > rhs.number.length();
    }

    return lhs.number > rhs.number;
}

// Less-than-or-equal comparison operator (x <= y)
bool operator<=(const BigInt& lhs, const BigInt& rhs) {
    return (lhs < rhs) || (lhs == rhs);
}

// Greater-than comparison operator (x > y)
bool operator>(const BigInt& lhs, const BigInt& rhs) {
    return !(lhs <= rhs);
}

// Greater-than-or-equal comparison operator (x >= y)
bool operator>=(const BigInt& lhs, const BigInt& rhs) {
    return !(lhs < rhs);
}

int main() {

    cout << "=== BigInt Class Test Program ===" << endl << endl;
    cout << "Running BigInt tests..." << endl << endl;

    // Test 1: Constructors and basic output
    cout << "1. Constructors and output:" << endl;

    BigInt a(12345);
    BigInt b("-67890");
    BigInt c("0");
    BigInt d = a;

    cout << "a (from int): " << a << endl;
    cout << "b (from string): " << b << endl;
    cout << "c (zero): " << c << endl;
    cout << "d (copy of a): " << d << endl << endl;

    // Test 2: Arithmetic operations
    cout << "2. Arithmetic operations:" << endl;

    cout << "a + b = " << a + b << endl;
    cout << "a - b = " << a - b << endl;
    cout << "a * b = " << a * b << endl;
    cout << "b / a = " << b / a << endl;
    cout << "a % 100 = " << a % BigInt(100) << endl << endl;

    // Test 3: Relational operators
    cout << "3. Relational operators:" << endl;

    cout << "a == d: " << (a == d) << endl;
    cout << "a != b: " << (a != b) << endl;
    cout << "a < b: " << (a < b) << endl;
    cout << "a > b: " << (a > b) << endl;
    cout << "c == 0: " << (c == BigInt(0)) << endl << endl;

    // Test 4: Unary operators and increments
    cout << "4. Unary operators and increments:" << endl;

    cout << "-a: " << -a << endl;
    cout << "++a: " << ++a << endl;
    cout << "a--: " << a-- << endl;
    cout << "a after decrement: " << a << endl << endl;

    // Test 5: Large number operations
    cout << "5. Large number operations:" << endl;

    BigInt num1("12345678901234567890");
    BigInt num2("98765432109876543210");

    cout << "Very large addition: "
         << num1 + num2 << endl;

    cout << "Very large multiplication: "
         << num1 * num2 << endl << endl;

    // Test 6: Edge cases and error handling
    cout << "6. Edge cases:" << endl;

    BigInt zero(0);
    BigInt one(1);

    try {
        BigInt result = one / zero;

        cout << "Division by zero succeeded (unexpected)"
             << endl;
    }
    catch (const runtime_error& e) {

        cout << "Division by zero correctly threw error: "
             << e.what() << endl;
    }

    cout << "Multiplication by zero: "
         << one * zero << endl;

    cout << "Negative multiplication: "
         << BigInt(-5) * BigInt(3) << endl;

    cout << "Negative division: "
         << BigInt(-10) / BigInt(3) << endl;

    cout << "Negative modulus: "
         << BigInt(-10) % BigInt(3) << endl;

    return 0;
}
