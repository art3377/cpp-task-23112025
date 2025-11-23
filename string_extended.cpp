#include <iostream>
#include <cstring>

class String {
    char* str_;
    unsigned len;

public:
    // Constructor
    String(const char* s) {
        len = strlen(s);
        str_ = new char[len + 1];
        strcpy(str_, s);
    }

    // Destructor
    ~String() {
        delete[] str_;
    }

    // Copy constructor
    String(const String& other) {
        len = other.len;
        str_ = new char[len + 1];
        strcpy(str_, other.str_);
    }

    // Copy assignment operator
    String& operator=(const String& other) {
        if (this != &other) {
            delete[] str_;
            len = other.len;
            str_ = new char[len + 1];
            strcpy(str_, other.str_);
        }
        return *this;
    }

    // Concatenation operator +
    String operator+(const String& other) const {
        unsigned total_len = len + other.len;
        char* buffer = new char[total_len + 1];
        strcpy(buffer, str_);
        strcat(buffer, other.str_);
        String result(buffer);
        delete[] buffer;
        return result;
    }

    // Prefix ++ operator (adds character '!' at the end)
    String& operator++() {
        char* buffer = new char[len + 2];
        strcpy(buffer, str_);
        buffer[len] = '!';
        buffer[len + 1] = '\0';
        delete[] str_;
        str_ = buffer;
        ++len;
        return *this;
    }

    // Postfix ++ operator (adds character '.' at the end)
    String operator++(int) {
        String temp(*this);
        ++(*this); // reuse prefix ++ to add '!'
        // but since '++' adds '!', we override to add '.' for postfix for demo
        str_[len - 1] = '.'; 
        return temp;
    }

    // Operator [] for element access (no bounds checking)
    char& operator[](unsigned index) {
        return str_[index];
    }

    const char& operator[](unsigned index) const {
        return str_[index];
    }

    // Method to get C-style string
    const char* c_str() const {
        return str_;
    }

    // Method to get length
    unsigned length() const {
        return len;
    }

    // Friend operator << to print String objects
    friend std::ostream& operator<<(std::ostream& os, const String& s);
};

// Implementation of operator <<
std::ostream& operator<<(std::ostream& os, const String& s) {
    os << s.str_;
    return os;
}

// Demonstration main function
int main() {
    String s1("Hello");
    String s2("World");

    String s3 = s1 + String(", ") + s2;  // Concatenate strings
    std::cout << "Concatenated: " << s3 << std::endl;

    ++s3; // Add '!' using prefix ++
    std::cout << "After prefix ++: " << s3 << std::endl;

    s3++; // Add '.' using postfix ++
    std::cout << "After postfix ++: " << s3 << std::endl;

    std::cout << "Character at index 1: " << s3[1] << std::endl;

    s3[1] = 'a'; // Modify character
    std::cout << "After modifying index 1: " << s3 << std::endl;

    return 0;
}
