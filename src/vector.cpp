#include "vector.h"

namespace vector {
    Vector::Vector() : arr_(nullptr), sz_(0), cap_(0) {
    }

    Vector::Vector(size_t count, unsigned char value) : sz_(count), cap_(count) {
        arr_ = new unsigned char[sz_];
        for (size_t i = 0; i < sz_; ++i) {
            arr_[i] = value;
        }
    }

    Vector::Vector(const Vector& other) : 
        arr_(new unsigned char[other.cap_]), 
        sz_(other.sz_), cap_(other.cap_) {
        std::copy(other.arr_, other.arr_ + other.sz_, arr_);
    }

    Vector::Vector(Vector&& other) noexcept : arr_(other.arr_), sz_(other.sz_), cap_(other.cap_) {
        other.arr_ = nullptr;
        other.sz_ = 0;
        other.cap_ = 0;
    }

    Vector::Vector(std::initializer_list<unsigned char> init) : sz_(init.size()), cap_(init.size()) {
        if (cap_ < DEFAULT_CAP) {
            cap_ = DEFAULT_CAP;
        }
        arr_ = new unsigned char[cap_];
        std::copy(init.begin(), init.end(), arr_);
    }

    unsigned char& Vector::Front() const noexcept {
        return arr_[0];
    }

    bool Vector::IsEmpty() const noexcept {
        return sz_ == 0;
    }

    unsigned char& Vector::Back() const noexcept {
        return arr_[sz_ - 1];
    }

    unsigned char* Vector::Data() const noexcept {
        return arr_;
    }

    unsigned char& Vector::Get(size_t pos) {
        return arr_[pos];
    }

    unsigned char Vector::Get(size_t pos) const {
        return arr_[pos];
    }

    size_t Vector::Size() const noexcept {
        return sz_;
    }

    size_t Vector::Capacity() const noexcept {
        return cap_;
    }

    void Vector::Reserve(size_t new_cap) {
        if (new_cap <= cap_) {
            return;
        }
        unsigned char* new_arr = new unsigned char[new_cap];
        std::copy(arr_, arr_ + sz_, new_arr);
        delete[] arr_;
        arr_ = new_arr;
        cap_ = new_cap;
    }

    void Vector::Clear() noexcept {
        sz_ = 0;
    }

    void Vector::Insert(size_t pos, unsigned char value) {
        if (pos > sz_) {
            pos = sz_;
        }
        
        if (sz_ == cap_) {
            if (cap_ == 0) {
                Reserve(DEFAULT_CAP);
            } else {
                Reserve(cap_ * 2);
            }
        }
        
        if (pos == sz_) {
            PushBack(value);
            return;
        }

        for (size_t i = sz_; i > pos; --i) {
            arr_[i] = arr_[i - 1];
        }
        arr_[pos] = value;
        ++sz_;
    }

    void Vector::Erase(size_t begin_pos, size_t end_pos) {
        if (begin_pos >= end_pos || end_pos > sz_) {
            return;
        }

        size_t erase_count = end_pos - begin_pos;
        for (size_t i = begin_pos; i < sz_ - erase_count; ++i) {
            arr_[i] = arr_[i + erase_count];
        }
        sz_ -= erase_count;
    }

    void Vector::PushBack(unsigned char value) {
        if (cap_ == sz_) {
            if (cap_ == 0) {
                Reserve(DEFAULT_CAP);
            } else {
                Reserve(cap_ * 2);
            }    
        }
        arr_[sz_] = value;
        ++sz_;
    }

    void Vector::PopBack() {
        if (sz_ > 0) {
            --sz_;
        }
    }

    void Vector::Resize(size_t count, const unsigned char& value) {
        if (count > cap_) {
            Reserve(count);
        }
        if (count > sz_) {
            for (size_t i = sz_; i < count; ++i) {
                arr_[i] = value;
            }
        }
        sz_ = count;
    }

    Vector& Vector::Copy(const Vector& other) {
        if (this != &other) {
            Vector tmp(other);
            Swap(tmp);
        }
        return *this;
    }

    Vector::~Vector() {
        delete[] arr_;
    }
}