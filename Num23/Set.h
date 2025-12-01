#pragma once
#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Set {
private:
    struct Node {
        string value;
        Node* next;
        Node(const string& v) : value(v), next(nullptr) {}
    };

    vector<Node*> buckets;
    size_t capacity; // это количество бакетов в buckets
    size_t count;

    size_t hash(const string& s) const {
        if (capacity == 0) return 0;
        unsigned long h = (static_cast<unsigned char>(s[0]) * 31 + static_cast<unsigned char>(s[1]));
        return h % capacity;
    }

public:
    Set();
    ~Set();

    void add(const string value); //добавление элемента
    void del(const string value); //уаление элемента
    bool set_at(const string value) const; //проверка принадлежности элемента множеству
    void print() const;
    vector<string> toVector() const;

    void clear();
};
