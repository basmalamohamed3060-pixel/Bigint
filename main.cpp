#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>
#include <cstdint>
using namespace std;

class BigInt {
    string number;    // Stores the number as a string
    bool isNegative;  // True if number is negative

    // Remove unnecessary leading zeros from the number string
    void removeLeadingZeros() {
        // TODO: Implement this function
    }

    // Compare absolute values of two BigInts (ignore signs)
    // Returns: 1 if |this| > |other|, 0 if equal, -1 if |this| < |other|
    int compareMagnitude(const BigInt& other) const {
        // TODO: Implement this function
        return 0;
    }

public:
    // Default constructor - initialize to zero
    BigInt() {
        number = "0";
        isNegative = false;
    }

    // Constructor from 64-bit integer
    BigInt(int64_t value) {
        string str = to_string(value);

        if (str[0] == '-') {
            isNegative = true;
            number = str.substr(1);
        } else {
            isNegative = false;
            number = str;
        }

        removeLeadingZeros();
    }

    // Constructor from string representation
    BigInt(const string& str) {
        if (str.empty()) {
            number = "0";
            isNegative = false;
            return;
        }

        int start = 0;

        if (str[0] == '-') {
            isNegative = true;
            start = 1;
        }
        else if (str[0] == '+') {
            isNegative = false;
            start = 1;
        }
        else {
            isNegative = false;
        }

        number = str.substr(start);

        if (number.empty()) {
            number = "0";
            isNegative = false;
        }

        removeLeadingZeros();

        if (number == "0") {
            isNegative = false;
        }
    }

    // Copy constructor
    BigInt(const BigInt& other) {
        number = other.number;
        isNegative = other.isNegative;
    }

    // Destructor
    ~BigInt() {
        // Nothing to release
    }

    // Assignment operator
    BigInt& operator=(const BigInt& other) {
        if (this != &other) {
            number = other.number;
            isNegative = other.isNegative;
        }
        return *this;
    }

    // =========================
    // BASMALA'S PART
    // Unary Operators
    // =========================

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
        return *this;
    }

    // =========================
    // YASSIN'S PART
    // Addition / Subtraction
    // =========================

    // Add two digit strings (no signs), e.g. "99" + "1" = "100"
    static string addDigits(const string& a, const string& b) {
        string result = "";
        int i = (int)a.size() - 1;
        int j = (int)b.size() - 1;
        int carry = 0;

        while (i >= 0 || j >= 0 || carry > 0) {
            int sum = carry;
            if (i >= 0) sum += a[i--] - '0';
            if (j >= 0) sum += b[j--] - '0';
            result = char('0' + sum % 10) + result;
            carry = sum / 10;
        }
        return result;
    }

    // Subtract two digit strings (no signs). Requires a >= b.
    static string subtractDigits(const string& a, const string& b) {
        string result = "";
        int i = (int)a.size() - 1;
        int j = (int)b.size() - 1;
        int borrow = 0;

        while (i >= 0) {
            int diff = (a[i--] - '0') - borrow;
            if (j >= 0) diff -= b[j--] - '0';
            if (diff < 0) {
                diff += 10;
                borrow = 1;
            } else {
                borrow = 0;
            }
            result = char('0' + diff) + result;
        }
        return result;
    }

    // Addition assignment operator (x += y)
    BigInt& operator+=(const BigInt& other) {
        if (isNegative == other.isNegative) {
            // Same sign: add magnitudes, keep the sign
            number = addDigits(number, other.number);
        } else {
            // Different signs: subtract the smaller magnitude from the larger
            int cmp = compareMagnitude(other);
            if (cmp == 0) {
                number = "0";
            } else if (cmp > 0) {
                number = subtractDigits(number, other.number);
            } else {
                number = subtractDigits(other.number, number);
                isNegative = other.isNegative;
            }
        }
        removeLeadingZeros();   // also makes zero positive
        return *this;
    }

    // Subtraction assignment operator (x -= y)
    BigInt& operator-=(const BigInt& other) {
        // x - y is the same as x + (-y)
        *this += -other;
        return *this;
    }

    // Multiplication assignment operator (x *= y)
    BigInt& operator*=(const BigInt& other) {
        // If either operand is zero, the result is zero
        if (number == "0" || other.number == "0") {
            number = "0";
            isNegative = false;
            return *this;
        }

        // Sign is negative only if exactly one operand is negative (XOR rule)
        bool resultNegative = (isNegative != other.isNegative);

        int len1 = number.length();
        int len2 = other.number.length();

        // Allocate result array of size (len1 + len2)
        vector<int> result(len1 + len2, 0);

        // Multiply each digit of number1 by each digit of number2 (right to left)
        for (int i = len1 - 1; i >= 0; i--) {
            int digit1 = number[i] - '0';
            for (int j = len2 - 1; j >= 0; j--) {
                int digit2 = other.number[j] - '0';
                result[i + j + 1] += digit1 * digit2;
            }
        }

        // Handle carry propagation across the result array
        for (int k = len1 + len2 - 1; k > 0; k--) {
            result[k - 1] += result[k] / 10;
            result[k] %= 10;
        }

        // Convert result array back to string, skipping leading zeros
        string product = "";
        int start = 0;
        while (start < (int)result.size() - 1 && result[start] == 0) {
            start++;
        }
        for (int k = start; k < (int)result.size(); k++) {
            product += char(result[k] + '0');
        }

        number = product;
        isNegative = resultNegative;
        return *this;
    }

    // Division assignment operator (x /= y)
    BigInt& operator/=(const BigInt& other) {
        // TODO: Implement this operator
        if(other.number== "0"){
            throw runtime_error("Division by zero");
        }
        if(this->compareMagnitude(other)< 0){
            this->number= "0";
            this->isNegative= false;
            return *this;
        }
        bool resultNegative= (this->isNegative != other.isNegative);
        string divisor= other.number;
        string current= "";
        string quotient= "";

        for(int i=0; i<(int)this->number.size(); i++){
            if(current =="0"){
                current= string(1, this->number[i]);
            }else{
                current +=this->number[i];
            }

            int count= 0;
            while(current.size()> divisor.size() ||
                 (current.size() == divisor.size()&& current >=divisor)){

                // subtract division from current
                string result= "";
                int p1= (int)current.size()- 1;
                int p2= (int)divisor.size()- 1;
                int borrow= 0;

                while(p1>= 0){
                    int diff= (current[p1]- '0')- borrow -(p2 >= 0 ? (divisor[p2]- '0'):0);
                    if(diff< 0){
                        diff +=10;
                        borrow= 1;
                    }else{
                        borrow= 0;
                    }
                    result= char('0' + diff)+ result;
                    p1--;
                    p2--;
                }

                // remove leading zeros from current remainder
                int start= 0;
                while(start< (int)result.size()- 1 && result[start]== '0'){
                    start++;
                }
                current= result.substr(start);
                count++;
            }
               quotient += to_string(count);
        }

            this->number =quotient;
            this->isNegative =resultNegative;
            this->removeLeadingZeros();
            return *this; 
                
    }
    

    // Modulus assignment operator (x %= y)
    BigInt& operator%=(const BigInt& other) {
        // TODO: Implement this operator
        return *this;
    }

    // =========================
    // BASMALA'S PART
    // Increment / Decrement
    // =========================

    // Pre-increment operator (++x)
    BigInt& operator++() {
        *this = *this + BigInt(1);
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
        *this = *this - BigInt(1);
        return *this;
    }

    // Post-decrement operator (x--)
    BigInt operator--(int) {
        BigInt temp(*this);
        --(*this);
        return temp;
    }

    // =========================
    // BASMALA'S PART
    // toString + Stream Operators
    // =========================

    // Convert BigInt to string representation
    string toString() const {
        if (isNegative && number != "0") {
            return "-" + number;
        }

        return number;
    }

    // Output stream operator (for printing)
    friend ostream& operator<<(ostream& os, const BigInt& num) {
        os << num.toString();
        return os;
    }

    // Input stream operator (for reading from input)
    friend istream& operator>>(istream& is, BigInt& num) {
        string value;
        is >> value;

        if (is) {
            num = BigInt(value);
        }

        return is;
    }

    // Friend declarations so ++ and -- (above) can use binary + and -
    friend BigInt operator+(BigInt lhs, const BigInt& rhs);
    friend BigInt operator-(BigInt lhs, const BigInt& rhs);

    // Friend declarations for comparison operators
    friend bool operator==(const BigInt& lhs, const BigInt& rhs);
    friend bool operator<(const BigInt& lhs, const BigInt& rhs);
};

// Binary addition operator (x + y)
BigInt operator+(BigInt lhs, const BigInt& rhs) {
    lhs += rhs;   // lhs is a copy (passed by value), so the original is untouched
    return lhs;
}

// Binary subtraction operator (x - y)
BigInt operator-(BigInt lhs, const BigInt& rhs) {
    lhs -= rhs;
    return lhs;
}

// Binary multiplication operator (x * y)
BigInt operator*(BigInt lhs, const BigInt& rhs) {
    lhs *= rhs;   // lhs is a copy (passed by value), so the original is untouched
    return lhs;
}

// Binary division operator (x / y)
BigInt operator/(BigInt lhs, const BigInt& rhs) {
    lhs /=rhs;
    return lhs;
}

// Binary modulus operator (x % y)
BigInt operator%(BigInt lhs, const BigInt& rhs) {
    BigInt result;
    // TODO: Implement this operator
    return result;
}

// =========================
// MARWA'S PART
// Comparison Operators
// =========================

// Equality comparison operator (x == y)
bool operator==(const BigInt& lhs, const BigInt& rhs) {
    if (lhs.number != rhs.number) {
        return false;
    }

    if (lhs.number == "0") {
        return true;
    }

    return lhs.isNegative == rhs.isNegative;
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
    cout << "NOTE: All functions are currently empty." << endl;
    cout << "Your task is to implement ALL the functions above." << endl;
    cout << "The tests below will work once you implement them correctly." << endl << endl;

    /*
    // Test 1: Constructors and basic output
    cout << "1. Constructors and output:" << endl;
    BigInt a(12345);              // Should create BigInt from integer
    BigInt b("-67890");           // Should create BigInt from string
    BigInt c("0");                // Should handle zero correctly
    BigInt d = a;                 // Should use copy constructor
    cout << "a (from int): " << a << endl;        // Should print "12345"
    cout << "b (from string): " << b << endl;     // Should print "-67890"
    cout << "c (zero): " << c << endl;            // Should print "0"
    cout << "d (copy of a): " << d << endl << endl; // Should print "12345"

    // Test 2: Arithmetic operations
    cout << "2. Arithmetic operations:" << endl;
    cout << "a + b = " << a + b << endl;          // Should calculate 12345 + (-67890)
    cout << "a - b = " << a - b << endl;          // Should calculate 12345 - (-67890)
    cout << "a * b = " << a * b << endl;          // Should calculate 12345 * (-67890)
    cout << "b / a = " << b / a << endl;          // Should calculate (-67890) / 12345
    cout << "a % 100 = " << a % BigInt(100) << endl << endl; // Should calculate 12345 % 100

    // Test 3: Relational operators
    cout << "3. Relational operators:" << endl;
    cout << "a == d: " << (a == d) << endl;       // Should be true (12345 == 12345)
    cout << "a != b: " << (a != b) << endl;       // Should be true (12345 != -67890)
    cout << "a < b: " << (a < b) << endl;         // Should be false (12345 < -67890)
    cout << "a > b: " << (a > b) << endl;         // Should be true (12345 > -67890)
    cout << "c == 0: " << (c == BigInt(0)) << endl << endl; // Should be true (0 == 0)

    // Test 4: Unary operators and increments
    cout << "4. Unary operators and increments:" << endl;
    cout << "-a: " << -a << endl;                 // Should print "-12345"
    cout << "++a: " << ++a << endl;               // Should increment and print "12346"
    cout << "a--: " << a-- << endl;               // Should print "12346" then decrement
    cout << "a after decrement: " << a << endl << endl; // Should print "12345"

    // Test 5: Large number operations
    cout << "5. Large number operations:" << endl;
    BigInt num1("12345678901234567890");
    BigInt num2("98765432109876543210");
    cout << "Very large addition: " << num1 + num2 << endl;
    cout << "Very large multiplication: " << num1 * num2 << endl << endl;

    // Test 6: Edge cases and error handling
    cout << "6. Edge cases:" << endl;
    BigInt zero(0);
    BigInt one(1);
    try {
        BigInt result = one / zero;               // Should throw division by zero error
        cout << "Division by zero succeeded (unexpected)" << endl;
    } catch (const runtime_error& e) {
        cout << "Division by zero correctly threw error: " << e.what() << endl;
    }
    cout << "Multiplication by zero: " << one * zero << endl;        // Should be "0"
    cout << "Negative multiplication: " << BigInt(-5) * BigInt(3) << endl;  // Should be "-15"
    cout << "Negative division: " << BigInt(-10) / BigInt(3) << endl;       // Should be "-3"
    cout << "Negative modulus: " << BigInt(-10) % BigInt(3) << endl;        // Should be "-1"
    */

    return 0;
}
