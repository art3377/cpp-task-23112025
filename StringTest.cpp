// StringTest.cpp
#include <iostream>

class String {
    char* str_;    // Pointer to dynamically allocated character array
    unsigned len;  // Length of the string

public:
    // Constructor allocates memory for given size
    String(unsigned size_) {
        len = size_;
        str_ = new char[size_]; // allocate memory
    }

    // Destructor frees allocated memory
    ~String() {
        delete[] str_;
    }

    // Copy constructor - shallow copy (copies pointer only)
    String(const String& other) {
        len = other.len;
        str_ = other.str_;  // shallow copy: just copy the pointer, not content
    }
};

void foo() {
    String testString = String(16);
    String testString1 = testString; // shallow copy, both point to same memory
    return;
}

int main() {
    foo();
    std::cout << "after foo" << std::endl; // Will print only if no crash
    return 0;
}