#include "thirteen.h"
#include <algorithm>
#include <stdexcept>
#include <cctype>

using namespace vector;

Thirteen::Thirteen() : arr_() {
    arr_.PushBack('0');
}

Thirteen::Thirteen(const size_t& arraySize, unsigned char defaultValue) : arr_() {
    if (!isValidDigit(defaultValue)) {
        throw std::invalid_argument("Invalid digit for Thirteen");
    }
    
    for (size_t i = 0; i < arraySize; ++i) {
        arr_.PushBack(defaultValue);
    }
    removeLeadingZeros();
}

Thirteen::Thirteen(const std::initializer_list<unsigned char>& initialValues) : arr_() {
    for (auto it = initialValues.begin(); it != initialValues.end(); ++it) {
        if (!isValidDigit(*it)) {
            throw std::invalid_argument("Invalid digit in initializer list");
        }
        arr_.PushBack(*it);
    }
    removeLeadingZeros();
}

Thirteen::Thirteen(const std::string& sourceString) : arr_() {
    if (sourceString.empty()) {
        arr_.PushBack('0');
        return;
    }
    
    for (char c : sourceString) {
        unsigned char uc = static_cast<unsigned char>(c);
        if (!isValidDigit(uc)) {
            throw std::invalid_argument("Invalid digit in string");
        }
        arr_.PushBack(uc);
    }
    removeLeadingZeros();
}

Thirteen::Thirteen(const Thirteen& other) : arr_(other.arr_) {}

Thirteen::Thirteen(Thirteen&& other) noexcept : arr_(std::move(other.arr_)) {}

bool Thirteen::isValidDigit(unsigned char value) const {
    value = std::tolower(value);
    return (value >= '0' && value <= '9') || (value == 'a') || (value == 'b') || (value == 'c');
}

int Thirteen::charToValue(unsigned char c) const {
    c = std::tolower(c);
    if (c >= '0' && c <= '9') { 
        return c - '0';
    } else if (c == 'a') {
        return 10;
    } else if (c == 'b') {
        return 11;
    } else if (c == 'c') {
        return 12;
    } else {
        throw std::invalid_argument("Invalid digit");
    }
}

unsigned char Thirteen::valueToChar(int v) const {
    if (v >= 0 && v <= 9) { 
        return '0' + v;
    } else if (v >= 10 && v <= 12) {
        return 'A' + (v - 10);
    } else {
        throw std::invalid_argument("Invalid value");
    }
}

void Thirteen::removeLeadingZeros() {
    while (arr_.Size() > 1 && arr_.Get(0) == '0') {
        arr_.Erase(0, 1);
    }
}

Thirteen Thirteen::add(const Thirteen& other) const {
    Thirteen result;
    result.arr_.Clear(); 
    
    size_t maxSize = std::max(arr_.Size(), other.arr_.Size());
    int carry = 0;
    
    for (size_t i = 0; i < maxSize || carry; ++i) {
        int sum = carry;
        
        if (i < arr_.Size()) {
            sum += charToValue(arr_.Get(arr_.Size() - 1 - i));
        }
        
        if (i < other.arr_.Size()) {
            sum += charToValue(other.arr_.Get(other.arr_.Size() - 1 - i));
        }
        
        carry = sum / 13;
        sum %= 13;
        
        result.arr_.Insert(0, valueToChar(sum));
    }
    
    result.removeLeadingZeros();
    return result;
}

Thirteen Thirteen::remove(const Thirteen& other) const {
    if (less(other)) {
        throw std::underflow_error("Cannot subtract larger number from smaller");
    }
    
    if (equals(other)) {
        return Thirteen(1, '0');
    }
    
    Thirteen result;
    result.arr_.Clear();
    
    int borrow = 0;
    size_t sizeA = arr_.Size();
    size_t sizeB = other.arr_.Size();
    
    for (size_t i = 0; i < sizeA; ++i) {
        int digitA = charToValue(arr_.Get(sizeA - 1 - i));
        int digitB; 
        if (i < sizeB) {
            digitB = charToValue(other.arr_.Get(sizeB - 1 - i));
        } else {
            digitB = 0;
        }
        
        digitA -= borrow;
        if (digitA < digitB) {
            digitA += 13;
            borrow = 1;
        } else {
            borrow = 0;
        }
        
        int diff = digitA - digitB;
        result.arr_.Insert(0, valueToChar(diff));
    }
    
    result.removeLeadingZeros();
    return result;
}

bool Thirteen::equals(const Thirteen& other) const {
    if (arr_.Size() != other.arr_.Size()) {
        return false;
    }
    
    for (size_t i = 0; i < arr_.Size(); ++i) {
        if (arr_.Get(i) != other.arr_.Get(i)) {
            return false;
        }
    }
    return true;
}

bool Thirteen::greater(const Thirteen& other) const {
    if (arr_.Size() != other.arr_.Size()) {
        return arr_.Size() > other.arr_.Size();
    }
    
    for (size_t i = 0; i < arr_.Size(); ++i) {
        int val1 = charToValue(arr_.Get(i));
        int val2 = charToValue(other.arr_.Get(i));
        if (val1 != val2) {
            return val1 > val2;
        }
    }
    return false;
}

bool Thirteen::less(const Thirteen& other) const {
    return !equals(other) && !greater(other);
}

std::ostream& Thirteen::print(std::ostream& outputStream) const {
    for (size_t i = 0; i < arr_.Size(); ++i) {
        outputStream << arr_.Get(i);
    }
    return outputStream;
}

Thirteen::~Thirteen() {}