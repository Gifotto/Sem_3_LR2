#include "DynamicArray.h"
#include <iostream>
#include <sstream>
#include <cctype>

using namespace std;

// Функция для подсчета количества заглавных букв (ударений)
int countUdarenie(const string& word) {
    int cnt = 0;
    for (char c : word) {
        if (isupper(c)) cnt++;
    }
    return cnt;
}

// Функция для сравнения слова с вариантом из словаря без учета регистра
bool IgnoreRegistr(const string& a, const string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++) {
        if (tolower(a[i]) != tolower(b[i])) return false;
    }
    return true;
}

int main() {
    cout << "skolko slov: ";
    int N;
    cin >> N;
    cin.ignore();

    DynamicArray dict;
    Minit(dict, N);

    // Загружаем словарь
    cout << "Vvod slovar:" << endl;
    for (int i = 0; i < N; i++) {
        string word;
        getline(cin, word);
        Mpush_back(dict, word);
    }

    cout << endl << "Vvod dikt: ";
    string line;
    getline(cin, line);
    stringstream ss(line);
    string token;
    int errors = 0;

    while (ss >> token) {
        bool foundInDict = false;
        bool correct = false;

        // Проверяем в словаре
        for (int i = 0; i < Mlength(dict); i++) {
            string dictWord = Mget(dict, i);
            if (IgnoreRegistr(token, dictWord)) {
                foundInDict = true;
                if (token == dictWord) correct = true; // Полное совпадение с вариантом словаря
            }
        }

        if (foundInDict) {
            if (!correct) errors++;
        }
        else {
            // Слово не в словаре: должно быть ровно одно ударение
            int udarenia = countUdarenie(token);
            if (udarenia != 1) errors++;
        }
    }

    cout << "Errors: " << errors << endl;

    delArr(dict);
    return 0;
}
