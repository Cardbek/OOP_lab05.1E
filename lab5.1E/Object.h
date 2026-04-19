#pragma once

class Object
{
private:
    static unsigned int count; // Статичний лічильник об'єктів

public:
    Object();
    Object(const Object& other);
    ~Object();

    static unsigned int GetCount(); // Метод для отримання кількості
};