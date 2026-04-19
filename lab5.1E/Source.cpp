#include "CharLine.h"
#include <Windows.h>

// Структура для порівняння розмірів (вирівнювання 1 байт)
#pragma pack(push, 1)
struct CharLinePacked {
    unsigned int N;
    char* s;
};
#pragma pack(pop)

using namespace std;

// Допоміжна функція для демонстрації знищення локальних об'єктів
void TestLocalObjects() {
    CharLine temp1("Local1");
    CharLine temp2("Local2");
    cout << "  [Функція] Кількість об'єктів усередині: " << Object::GetCount() << endl;
}

int main()
{
    // Налаштування консолі для коректного відображення кирилиці
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "============= Демонстрація роботи класу CharLine =============" << endl << endl;

    cout << "[0] Лічильник об'єктів (Базовий клас Object):" << endl;
    cout << "  Початкова кількість об'єктів: " << Object::GetCount() << endl << endl;

    // --- БЛОК 1: Конструктори ---
    cout << "[1] Конструктори:" << endl;
    CharLine cl1;
    CharLine cl2("Hello");
    CharLine cl3 = cl2;
    cout << "  cl2 (ініціалізації): " << cl2 << endl;
    cout << "  cl3 (копіювання):    " << cl3 << endl;
    cout << "  Поточна кількість об'єктів: " << Object::GetCount() << endl << endl;

    // --- БЛОК 2: Введення з клавіатури ---
    cout << "[2] Введення з клавіатури:" << endl;
    cout << "  Введіть одне слово для cl1: ";
    cin >> cl1;
    cout << "  Ви ввели: " << cl1 << endl << endl;

    // --- БЛОК 3: Специфічні методи ---
    cout << "[3] Специфічні методи:" << endl;
    try {
        cout << "  Символ у позиції 1 для cl2 ('Hello'): " << cl2.GetCharAt(1) << endl;
    }
    catch (const BoundsException& e) {
        cout << "  Помилка: " << e.what() << endl;
    }
    cout << "  Чи містить cl2 букву 'e'? " << (cl2.ContainsChar('e') ? "Так" : "Ні") << endl;

    CharLine sub("ell");
    cout << "  Чи містить cl2 підрядок 'ell'? " << (cl2.ContainsSubString(sub) ? "Так" : "Ні") << endl << endl;

    // --- БЛОК 4: Конкатенація ---
    cout << "[4] Конкатенація (Перевантаження +):" << endl;
    CharLine cl4(" World!");
    CharLine cl5 = cl2 + cl4;
    cout << "  cl2 + cl4: " << cl5 << endl << endl;

    // --- БЛОК 5: Порівняння рядків ---
    cout << "[5] Порівняння рядків:" << endl;
    CharLine cl_cmp1("Apple");
    CharLine cl_cmp2("AppleTree");
    CharLine cl_cmp3("Banana");

    cout << "  '" << cl_cmp1 << "' == '" << cl_cmp2 << "' ? " << (cl_cmp1 == cl_cmp2 ? "Так" : "Ні") << endl;
    cout << "  '" << cl_cmp1 << "' != '" << cl_cmp2 << "' ? " << (cl_cmp1 != cl_cmp2 ? "Так" : "Ні") << endl;
    cout << "  '" << cl_cmp2 << "' > '" << cl_cmp1 << "'  ? " << (cl_cmp2 > cl_cmp1 ? "Так" : "Ні") << endl;
    cout << "  '" << cl_cmp1 << "' < '" << cl_cmp2 << "'  ? " << (cl_cmp1 < cl_cmp2 ? "Так" : "Ні") << endl;
    cout << "  '" << cl_cmp3 << "' >= '" << cl_cmp1 << "' ? " << (cl_cmp3 >= cl_cmp1 ? "Так" : "Ні") << endl;
    cout << "  '" << cl_cmp1 << "' <= '" << cl_cmp3 << "' ? " << (cl_cmp1 <= cl_cmp3 ? "Так" : "Ні") << endl << endl;

    // --- БЛОК 6: Інкремент і декремент ---
    cout << "[6] Інкремент і декремент (зміна ASCII кодів):" << endl;
    CharLine cl_inc("ABC");
    cout << "  Початковий рядок: " << cl_inc << endl;

    CharLine tmp = ++cl_inc;
    cout << "  Після префіксного ++: " << cl_inc << " (повернуто: " << tmp << ")" << endl;

    tmp = cl_inc++;
    cout << "  Після постфіксного ++: " << cl_inc << " (повернуто: " << tmp << ")" << endl;

    --cl_inc;
    cout << "  Після префіксного --: " << cl_inc << endl << endl;

    // --- БЛОК 7: Масив об'єктів ---
    cout << "[7] Масив об'єктів:" << endl;
    CharLine arr[3] = { CharLine("First"), CharLine("Second"), CharLine("Third") };
    for (int i = 0; i < 3; i++) {
        cout << "  arr[" << i << "] = " << arr[i] << endl;
    }
    cout << "  Поточна кількість об'єктів (після створення масиву): " << Object::GetCount() << endl << endl;

    // --- БЛОК 8: ДЕМОНСТРАЦІЯ ВИНЯТКІВ (Лаб 3.3) ---
    cout << "============= Демонстрація Винятків =============" << endl << endl;

    cout << "--- 8.1. Стандартний виняток (передача ЗА ЗНАЧЕННЯМ) ---" << endl;
    try {
        cout << "  Спроба створити об'єкт з nullptr..." << endl;
        CharLine cl_bad(nullptr); // Викличе std::invalid_argument
    }
    catch (std::invalid_argument e) { // Ловимо за значенням
        cout << "  [Зловлено за значенням]: " << e.what() << endl;
    }
    cout << endl;

    cout << "--- 8.2. Виняток-нащадок (передача ЗА ПОСИЛАННЯМ) ---" << endl;
    try {
        cout << "  Рядок: " << cl2 << ". Спроба доступу до 10-го символу..." << endl;
        char c = cl2.GetCharAt(10); // Викличе BoundsException
    }
    catch (const BoundsException& e) { // Ловимо за посиланням
        cout << "  [Зловлено за посиланням]: " << e.what() << endl;
    }
    cout << endl;

    cout << "--- 8.3. Власний виняток (передача ЗА ВКАЗІВНИКОМ) ---" << endl;
    try {
        CharLine cl_custom("C++");
        cout << "  Рядок: " << cl_custom << ". Спроба запису за межі масиву (індекс 5)..." << endl;
        cl_custom[5] = 'A'; // Викличе CustomIndexException*
    }
    catch (CustomIndexException* e) { // Ловимо за вказівником
        cout << "  [Зловлено за вказівником]: " << e->GetErrorMsg() << endl;
        delete e; // Обов'язково видаляємо об'єкт винятку
    }
    cout << endl;

    // --- БЛОК 9: Область видимості і локальні об'єкти ---
    cout << "[9] Знищення об'єктів при виході з області видимості:" << endl;
    cout << "  Кількість до виклику функції: " << Object::GetCount() << endl;
    TestLocalObjects();
    cout << "  Кількість після виклику функції (локальні знищені): " << Object::GetCount() << endl << endl;

    // --- БЛОК 10: Розмір класу ---
    cout << "[10] Розмір класу:" << endl;
    cout << "  Розмір звичайного CharLine (включає базовий Object): " << sizeof(CharLine) << " байт" << endl;
    cout << "  Розмір структури #pragma pack(1): " << sizeof(CharLinePacked) << " байт" << endl << endl;

    cout << "Роботу програми успішно завершено!" << endl;

    return 0;
}