#include "CharLine.h"
#include <cstring>

using namespace std;

CharLine::CharLine() : Object(), N(0), s(nullptr) {}

// Генеруємо стандартний виняток
CharLine::CharLine(const char* str) throw(std::invalid_argument) : Object(), N(0), s(nullptr)
{
    SetS(str);
}

CharLine::CharLine(const CharLine& other) : Object(other), N(0), s(nullptr)
{
    SetS(other.s);
}

CharLine::~CharLine()
{
    delete[] s;
}

void CharLine::SetN(unsigned int value)
{
    char* new_s = new char[value + 1];
    for (unsigned int i = 0; i < value; i++) {
        new_s[i] = (i < N && s != nullptr) ? s[i] : ' ';
    }
    new_s[value] = '\0';

    delete[] s;
    s = new_s;
    N = value;
}

// Генеруємо стандартний виняток, якщо передано nullptr
void CharLine::SetS(const char* value) throw(std::invalid_argument)
{
    if (value == nullptr)
    {
        throw std::invalid_argument("Помилка: Передано нульовий вказівник (nullptr)!");
    }

    delete[] s;
    N = strlen(value);
    s = new char[N + 1];
    strcpy(s, value);
}

// Генеруємо виняток-нащадок
char CharLine::GetCharAt(unsigned int pos) const throw(BoundsException)
{
    if (pos >= N || s == nullptr) {
        throw BoundsException("Помилка: Індекс виходить за межі рядка у методі GetCharAt!");
    }
    return s[pos];
}

bool CharLine::ContainsChar(char c) const
{
    if (!s) return false;
    return strchr(s, c) != nullptr;
}

bool CharLine::ContainsSubString(const CharLine& sub) const
{
    if (!s || !sub.s) return false;
    return strstr(s, sub.s) != nullptr;
}

CharLine::operator string() const
{
    return string(s ? s : "");
}

CharLine& CharLine::operator=(const CharLine& other)
{
    if (this != &other) {
        SetS(other.s);
    }
    return *this;
}

// Генеруємо ВЛАСНИЙ виняток як вказівник (через new)
char& CharLine::operator[](unsigned int index) throw(CustomIndexException*)
{
    if (index >= N) {
        throw new CustomIndexException("Помилка: Індекс виходить за межі у перевантаженому операторі []!");
    }
    return s[index];
}

CharLine& CharLine::operator++()
{
    if (s) {
        for (unsigned int i = 0; i < N; i++) s[i]++;
    }
    return *this;
}

CharLine CharLine::operator++(int)
{
    CharLine tmp = *this;
    ++(*this);
    return tmp;
}

CharLine& CharLine::operator--()
{
    if (s) {
        for (unsigned int i = 0; i < N; i++) s[i]--;
    }
    return *this;
}

CharLine CharLine::operator--(int)
{
    CharLine tmp = *this;
    --(*this);
    return tmp;
}

CharLine operator+(const CharLine& a, const CharLine& b)
{
    CharLine res;
    res.N = a.N + b.N;
    res.s = new char[res.N + 1];

    if (a.s) strcpy(res.s, a.s);
    else res.s[0] = '\0';

    if (b.s) strcat(res.s, b.s);

    return res;
}

bool operator==(const CharLine& a, const CharLine& b)
{
    if (a.N != b.N) return false;
    if (!a.s || !b.s) return a.s == b.s;
    return strcmp(a.s, b.s) == 0;
}

bool operator!=(const CharLine& a, const CharLine& b)
{
    return !(a == b);
}

bool operator>(const CharLine& a, const CharLine& b)
{
    if (a.N > b.N) return true;
    if (a.N < b.N) return false;
    if (!a.s || !b.s) return a.s != nullptr;
    return strcmp(a.s, b.s) > 0;
}

bool operator<(const CharLine& a, const CharLine& b)
{
    if (a.N < b.N) return true;
    if (a.N > b.N) return false;
    if (!a.s || !b.s) return b.s != nullptr;
    return strcmp(a.s, b.s) < 0;
}

bool operator>=(const CharLine& a, const CharLine& b)
{
    return !(a < b);
}

bool operator<=(const CharLine& a, const CharLine& b)
{
    return !(a > b);
}

ostream& operator<<(ostream& out, const CharLine& obj)
{
    out << string(obj);
    return out;
}

istream& operator>>(istream& in, CharLine& obj)
{
    string temp;
    in >> temp;
    obj.SetS(temp.c_str());
    return in;
}