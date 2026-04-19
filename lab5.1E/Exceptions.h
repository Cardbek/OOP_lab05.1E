#pragma once
#include <stdexcept>
#include <string>

// Варіант 2: Виняток-нащадок від стандартного винятку std::out_of_range
class BoundsException : public std::out_of_range {
public:
    BoundsException(const std::string& msg) : std::out_of_range(msg) {}
};

// Варіант 3: Власний виняток (не успадкований від стандартних)
class CustomIndexException {
private:
    std::string message;
public:
    CustomIndexException(const std::string& msg) : message(msg) {}
    std::string GetErrorMsg() const { return message; }
};