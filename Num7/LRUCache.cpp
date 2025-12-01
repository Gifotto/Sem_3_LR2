#include "LRUCache.h"
#include <iostream>

string KVToString(const KeyValue& kv) { return kv.key + ":" + kv.value; }
string GetKey(const string& s) { return s.substr(0, s.find(':')); }
string GetValue(const string& s) { return s.substr(s.find(':') + 1); }

LRUCache::LRUCache(int cap) {
    capacity = cap;
    size = 0;
    head = nullptr;
    tail = nullptr;
}

// Добавление/обновление элемента
void LRUCache::set(const string& key, const string& value) {
    LList* current = head;
    while (current) {
        string k = GetKey(current->data);
        if (k == key) {
            current->data = KVToString(KeyValue(key, value));
            if (current != head) { // перемещаем в начало
                LreValue(head, tail, current->data);
                LaddFront(head, tail, KVToString(KeyValue(key, value)));
            }
            return;
        }
        current = current->next;
    }

    if (size == capacity) { // если переполнен — удаляем LRU
        LreBack(head, tail);
        size--;
    }
    LaddFront(head, tail, KVToString(KeyValue(key, value)));
    size++;
}

// Получение элемента
string LRUCache::get(const string& key) {
    LList* current = head;
    while (current) {
        string k = GetKey(current->data);
        if (k == key) {
            string val = GetValue(current->data);
            // перемещаем в начало
            LreValue(head, tail, current->data);
            LaddFront(head, tail, KVToString(KeyValue(key, val)));
            return val;
        }
        current = current->next;
    }
    return "-1"; // не найден
}

// Вывод кэша
void LRUCache::printCache() { printForward(head); }
