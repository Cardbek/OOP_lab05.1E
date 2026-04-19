#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include "Object.h"
#include "Exceptions.h"

using namespace std;

class CharLine : public Object
{
private:
    unsigned int N;
    char* s;

public:
    CharLine();
    // Конструктор ініціалізації із специфікацією стандартного винятку
    CharLine(const char* str) throw(std::invalid_argument);
    CharLine(const CharLine& other);
    ~CharLine();

    unsigned int GetN() const { return N; }
    const char* GetS() const { return s; }
    void SetN(unsigned int value);

    // Метод із специфікацією стандартного винятку
    void SetS(const char* value) throw(std::invalid_argument);

    // Метод із специфікацією винятку-нащадка
    char GetCharAt(unsigned int pos) const throw(BoundsException);
    bool ContainsChar(char c) const;
    bool ContainsSubString(const CharLine& sub) const;

    operator string() const;
    CharLine& operator=(const CharLine& other);

    CharLine& operator++();
    CharLine operator++(int);
    CharLine& operator--();
    CharLine operator--(int);

    // Перевантаження оператора із специфікацією власного винятку (покажчик)
    char& operator[](unsigned int index) throw(CustomIndexException*);

    friend CharLine operator+(const CharLine& a, const CharLine& b);
    friend bool operator==(const CharLine& a, const CharLine& b);
    friend bool operator!=(const CharLine& a, const CharLine& b);
    friend bool operator>(const CharLine& a, const CharLine& b);
    friend bool operator<(const CharLine& a, const CharLine& b);
    friend bool operator>=(const CharLine& a, const CharLine& b);
    friend bool operator<=(const CharLine& a, const CharLine& b);

    friend ostream& operator<<(ostream& out, const CharLine& obj);
    friend istream& operator>>(istream& in, CharLine& obj);
};