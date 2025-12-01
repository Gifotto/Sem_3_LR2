#pragma once
#include <vector>
#include <optional>
#include <iostream>
using namespace std;

class DoubleHashing {
private:
    vector<optional<pair<int, int>>> table; // таблица хранит <ключ, значение>
    vector<bool> used;                     // флаг: €чейка когда-то была зан€та
    int capacity;                          // максимальный размер таблицы
    int size;                              // текущее количество элементов
    const double maxLoad = 0.75;           // коэффициент загрузки

    void rehash(); // расширение таблицы

    int hash1(int key) const {
        return key % capacity;
    }

    int hash2(int key) const {
        return 1 + (key % (capacity - 1));
    }

public:
    DoubleHashing(int cap = 101);

    bool insert(int key, int value);       // вставка пары <ключ, значение>
    optional<int> search(int key) const;   // поиск значени€ по ключу
    bool remove(int key);                   // удаление по ключу
    void display() const;                   // вывод таблицы
};
