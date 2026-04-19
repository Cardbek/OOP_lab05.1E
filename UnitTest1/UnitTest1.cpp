#include "pch.h"
#include "CppUnitTest.h"
#include <string>
#include "../lab5.1E/CharLine.h" 
#include "../lab5.1E/Exceptions.h"
#include "../lab5.1E/Object.h"
#include "../lab5.1E/CharLine.cpp" 
#include "../lab5.1E/Object.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        // 1. Тестування конструкторів та базових методів
        TEST_METHOD(TestConstructorsAndGetters)
        {
            CharLine cl1;
            Assert::AreEqual(0u, cl1.GetN());
            Assert::IsNull(cl1.GetS());

            CharLine cl2("Test");
            Assert::AreEqual(4u, cl2.GetN());
            Assert::AreEqual(string("Test"), (string)cl2); // Використовуємо оператор приведення до string

            CharLine cl3 = cl2; // Копіювання
            Assert::AreEqual(4u, cl3.GetN());
            Assert::AreEqual(string("Test"), (string)cl3);
        }

        // 2. Тестування специфічних методів (пошук символу/підрядка)
        TEST_METHOD(TestSpecificMethods)
        {
            CharLine cl("Hello World");

            // GetCharAt
            Assert::AreEqual('H', cl.GetCharAt(0));
            Assert::AreEqual('W', cl.GetCharAt(6));

            // ContainsChar
            Assert::IsTrue(cl.ContainsChar('o'));
            Assert::IsFalse(cl.ContainsChar('z'));

            // ContainsSubString
            CharLine sub1("World");
            CharLine sub2("XYZ");
            Assert::IsTrue(cl.ContainsSubString(sub1));
            Assert::IsFalse(cl.ContainsSubString(sub2));
        }

        // 3. Тестування перевантаження операторів (+, ==, !=, >, <)
        TEST_METHOD(TestOperators)
        {
            CharLine cl1("ABC");
            CharLine cl2("DEF");

            // Конкатенація
            CharLine cl3 = cl1 + cl2;
            Assert::AreEqual(string("ABCDEF"), (string)cl3);

            // Порівняння
            CharLine cl4("ABC");
            Assert::IsTrue(cl1 == cl4);
            Assert::IsTrue(cl1 != cl2);
            Assert::IsTrue(cl2 > cl1);
            Assert::IsTrue(cl1 < cl2);
        }

        // 4. Тестування інкременту та декременту
        TEST_METHOD(TestIncrementDecrement)
        {
            CharLine cl("AAA"); // ASCII 'A' = 65

            ++cl; // Стає "BBB"
            Assert::AreEqual(string("BBB"), (string)cl);

            CharLine tmp = cl++; // tmp отримує "BBB", cl стає "CCC"
            Assert::AreEqual(string("BBB"), (string)tmp);
            Assert::AreEqual(string("CCC"), (string)cl);

            --cl; // Стає "BBB"
            Assert::AreEqual(string("BBB"), (string)cl);
        }

        // 5. Тестування ВИНЯТКІВ (Лабораторна 3.3)
        TEST_METHOD(TestExceptions)
        {
            // 5.1. Стандартний виняток (std::invalid_argument)
            auto func_invalid_arg = [] { CharLine cl(nullptr); };
            Assert::ExpectException<std::invalid_argument>(func_invalid_arg);

            // 5.2. Виняток-нащадок (BoundsException)
            auto func_bounds = [] {
                CharLine cl("Hi");
                cl.GetCharAt(5); // Вихід за межі
                };
            Assert::ExpectException<BoundsException>(func_bounds);

            // 5.3. Власний виняток через вказівник (CustomIndexException*)
            // Для вказівників ExpectException працює нестабільно, тому перевіряємо через try-catch
            bool exceptionThrown = false;
            try {
                CharLine cl("Test");
                char c = cl[10]; // Має кинути CustomIndexException*
            }
            catch (CustomIndexException* e) {
                exceptionThrown = true;
                delete e; // Обов'язкове очищення пам'яті
            }
            catch (...) {
                Assert::Fail(L"Thrown wrong exception type!");
            }
            Assert::IsTrue(exceptionThrown, L"CustomIndexException* was not thrown!");
        }

        // 6. Тестування лічильника об'єктів (Базовий клас Object)
        TEST_METHOD(TestObjectCounter)
        {
            unsigned int initialCount = Object::GetCount();

            {
                CharLine cl1("A");
                CharLine cl2("B");
                Assert::AreEqual(initialCount + 2, Object::GetCount());
            } // cl1 та cl2 знищуються тут

            Assert::AreEqual(initialCount, Object::GetCount());
        }
    };
}