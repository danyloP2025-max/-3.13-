#include "pch.h"
#include "CppUnitTest.h"

// 1. Вмикаємо режим тестування, щоб приховати main
#define UNIT_TESTING 
// 2. Підключаємо ваш файл (замініть назву на ту, як ви зберегли код вище)
#include "../Project_Trie/main.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace TrieTests {
    TEST_CLASS(TrieLogicTests) {
public:
    TEST_METHOD(TestTrieInsertionAndSearch) {
        TrieNode* root = new TrieNode();

        // Додаємо тестові дані
        insertRecord(root, "Pazuniak", "Aries", 13, 5, 2006);
        insertRecord(root, "Bohdanovych", "Leo", 10, 8, 2005);

        // Тест 1: Перевірка існуючого місяця (травень - 5)
        int countMay = 0;
        searchByMonth(root, 5, countMay);
        Assert::AreEqual(1, countMay, L"Should find exactly one record for May.");

        // Тест 2: Перевірка відсутнього місяця (грудень - 12)
        int countDec = 0;
        searchByMonth(root, 12, countDec);
        Assert::AreEqual(0, countDec, L"Should find zero records for December.");

        // Тест 3: Перевірка коректності збережених даних
        // Знаходимо вузол вручну (це просто демонстрація для тесту)
        TrieNode* curr = root;
        std::string searchName = "Pazuniak";
        for (char ch : searchName) {
            curr = curr->children[(unsigned char)ch];
        }
        Assert::IsNotNull(curr);
        Assert::IsTrue(curr->isEndOfWord);
        Assert::AreEqual(std::string("Aries"), curr->zodiacSign);
    }
    };
}