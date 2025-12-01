#pragma once
#include "DoublyLinkedList.h"
#include <string>
#include <vector>
using namespace std;

// Структура для хранения пары ключ-значение
struct KeyValue {
    string key;
    string value;
    KeyValue(string k, string v) : key(k), value(v) {}
};

// Преобразование KeyValue в строку "key:value"
string KVToString(const KeyValue& kv);
string GetKey(const string& s);
string GetValue(const string& s);

// LRU-кэш
struct LRUCache {
    int capacity;   // максимальный размер кэша
    int size;       // текущий размер
    LList* head;    // начало списка (MRU)
    LList* tail;    // конец списка (LRU)

    LRUCache(int cap);

    void set(const string& key, const string& value); // добавление/обновление
    string get(const string& key);                    // получение
    void printCache();                                // вывод кэша
};
