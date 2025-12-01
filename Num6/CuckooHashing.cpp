#include "CuckooHashing.h"
#include <algorithm> // для swap

CuckooHashing::CuckooHashing(int cap, int max_kicks)
    : capacity(cap), maxKicks(max_kicks), table1(cap), table2(cap) {
}

int CuckooHashing::hash1(int key) const {
    return key % capacity;
}

int CuckooHashing::hash2(int key) const {
    return (key / capacity) % capacity;
}

void CuckooHashing::rehash() {
    vector<optional<pair<int, int>>> oldTable1 = table1;
    vector<optional<pair<int, int>>> oldTable2 = table2;

    capacity *= 2; // увеличиваем размер
    table1.clear();
    table2.clear();
    table1.resize(capacity);
    table2.resize(capacity);
    size = 0;

    for (auto& slot : oldTable1) {
        if (slot.has_value())
            insert(slot->first, slot->second);
    }
    for (auto& slot : oldTable2) {
        if (slot.has_value())
            insert(slot->first, slot->second);
    }
}

bool CuckooHashing::insert(int key, int value) {
    if ((double)size / capacity > maxLoad)
        rehash();

    int curKey = key;
    int curValue = value;
    for (int kick = 0; kick < maxKicks; ++kick) {
        int idx1 = hash1(curKey);
        if (!table1[idx1].has_value()) {
            table1[idx1] = make_pair(curKey, curValue);
            ++size;
            return true;
        }
        swap(curKey, table1[idx1]->first);
        swap(curValue, table1[idx1]->second);

        int idx2 = hash2(curKey);
        if (!table2[idx2].has_value()) {
            table2[idx2] = make_pair(curKey, curValue);
            ++size;
            return true;
        }
        swap(curKey, table2[idx2]->first);
        swap(curValue, table2[idx2]->second);
    }

    rehash();
    return insert(curKey, curValue);
}

optional<int> CuckooHashing::search(int key) const {
    int idx1 = hash1(key);
    if (table1[idx1].has_value() && table1[idx1]->first == key)
        return table1[idx1]->second;

    int idx2 = hash2(key);
    if (table2[idx2].has_value() && table2[idx2]->first == key)
        return table2[idx2]->second;

    return nullopt;
}

bool CuckooHashing::remove(int key) {
    int idx1 = hash1(key);
    if (table1[idx1].has_value() && table1[idx1]->first == key) {
        table1[idx1].reset();
        --size;
        return true;
    }

    int idx2 = hash2(key);
    if (table2[idx2].has_value() && table2[idx2]->first == key) {
        table2[idx2].reset();
        --size;
        return true;
    }

    return false;
}

void CuckooHashing::display() const {
    cout << "Table 1:\n";
    for (int i = 0; i < capacity; ++i) {
        if (table1[i].has_value())
            cout << i << ": (" << table1[i]->first << ", " << table1[i]->second << ")\n";
        else
            cout << i << ": empty\n";
    }

    cout << "Table 2:\n";
    for (int i = 0; i < capacity; ++i) {
        if (table2[i].has_value())
            cout << i << ": (" << table2[i]->first << ", " << table2[i]->second << ")\n";
        else
            cout << i << ": empty\n";
    }
}
