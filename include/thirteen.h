#pragma once

#include <string>
#include <iostream>
#include "vector.h"

class Thirteen {
public:
    Thirteen();

    Thirteen(const size_t& arraySize, unsigned char defaultValue = 0);

    Thirteen(const std::initializer_list<unsigned char>& initialValues);

    Thirteen(const std::string& sourceString);

    Thirteen(const Thirteen& other);

    Thirteen(Thirteen&& other) noexcept;
    
    Thirteen add(const Thirteen& other) const;

    Thirteen remove(const Thirteen& other) const;
    
    bool equals(const Thirteen& other) const;

    bool greater(const Thirteen& other) const;

    bool less(const Thirteen& other) const;
    
    std::ostream& print(std::ostream& outputStream) const;
    
    ~Thirteen();

private: 
    vector::Vector arr_;
    bool isValidDigit(unsigned char value) const;
    int charToValue(unsigned char c) const;
    unsigned char valueToChar(int v) const;
    void removeLeadingZeros();
};