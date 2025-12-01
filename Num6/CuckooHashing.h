#pragma once
#include <vector>
#include <optional>
#include <iostream>

using namespace std;

class CuckooHashing {
private:
    vector<optional<pair<int, int>>> table1;
    vector<optional<pair<int, int>>> table2;
    int capacity;
    int maxKicks;
    const double maxLoad = 0.75;

    void rehash();

    int hash1(int key) const;
    int hash2(int key) const;

public:
    int size = 0;

    CuckooHashing(int cap = 101, int max_kicks = 32);

    bool insert(int key, int value);
    optional<int> search(int key) const;
    bool remove(int key);
    void display() const;
};
