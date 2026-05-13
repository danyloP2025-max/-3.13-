#include <iostream>
#include <string>
#include <vector>

// Структура вузла префіксного дерева (Trie)
struct TrieNode {
    TrieNode* children[256] = { nullptr }; // Масив покажчиків на дочірні вузли
    std::string fullName, zodiacSign;
    int birthDate[3]; // [0]-день, [1]-місяць, [2]-рік
    bool isEndOfWord = false; // Прапорець кінця слова
};

// Функція для додавання запису в дерево
void insertRecord(TrieNode* root, std::string name, std::string sign, int d, int m, int y) {
    TrieNode* curr = root;
    for (unsigned char ch : name) {
        if (!curr->children[ch]) {
            curr->children[ch] = new TrieNode();
        }
        curr = curr->children[ch];
    }
    curr->isEndOfWord = true;
    curr->fullName = name;
    curr->zodiacSign = sign;
    curr->birthDate[0] = d;
    curr->birthDate[1] = m;
    curr->birthDate[2] = y;
}

// Функція для пошуку за місяцем (рекурсивний обхід дерева)
void searchByMonth(TrieNode* root, int month, int& foundCount) {
    if (!root) return;

    if (root->isEndOfWord && root->birthDate[1] == month) {
        std::cout << "Found: " << root->fullName << " [" << root->zodiacSign << "]\n";
        foundCount++;
    }

    for (int i = 0; i < 256; i++) {
        if (root->children[i]) {
            searchByMonth(root->children[i], month, foundCount);
        }
    }
}

// Обгортка навколо main для тестів
#ifndef UNIT_TESTING
int main() {
    TrieNode* root = new TrieNode();
    int choice;

    while (true) {
        std::cout << "\n--- TRIE TREE MENU ---\n1. Add Person\n2. Find by Birth Month\n3. Exit\nChoice: ";
        if (!(std::cin >> choice)) break;
        if (choice == 3) break;

        if (choice == 1) {
            std::string n, z; int d, m, y;
            std::cout << "Enter Name: "; std::cin.ignore(); std::getline(std::cin, n);
            std::cout << "Enter Zodiac: "; std::cin >> z;
            std::cout << "Enter Date (d m y): "; std::cin >> d >> m >> y;
            insertRecord(root, n, z, d, m, y);
        }
        else if (choice == 2) {
            int m, count = 0;
            std::cout << "Enter Month Number: "; std::cin >> m;
            searchByMonth(root, m, count);
            if (count == 0) std::cout << "No records found for this month.\n";
        }
    }
    return 0;
}
#endif