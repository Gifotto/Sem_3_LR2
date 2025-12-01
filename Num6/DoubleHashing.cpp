#include "DoubleHashing.h"
#include <algorithm> // для swap

DoubleHashing::DoubleHashing(int cap) : capacity(cap), size(0) {
    table.resize(capacity);
    used.resize(capacity, false);
}

// Вставка пары <ключ, значение>
bool DoubleHashing::insert(int key, int value) {
    if ((double)size / capacity > maxLoad) {
        rehash();
    }

    int h1 = hash1(key);
    int h2 = hash2(key);

    for (int i = 0; i < capacity; ++i) {
        int idx = (h1 + i * h2) % capacity;

        if (!table[idx].has_value()) {
            table[idx] = make_pair(key, value);
            used[idx] = true;
            ++size;
            return true;
        }

        // Если ключ уже есть, обновляем значение
        if (table[idx]->first == key) {
            table[idx]->second = value;
            return true;
        }
    }

    // Если не удалось вставить (очень редко), расширяем таблицу
    rehash();
    return insert(key, value);
}

// Поиск значения по ключу
optional<int> DoubleHashing::search(int key) const {
    int h1 = hash1(key);
    int h2 = hash2(key);

    for (int i = 0; i < capacity; ++i) {
        int idx = (h1 + i * h2) % capacity;

        if (!table[idx].has_value() && !used[idx])
            return {}; // ключ точно нет

        if (table[idx].has_value() && table[idx]->first == key)
            return table[idx]->second;
    }

    return {}; // не найдено
}

// Удаление ключа
bool DoubleHashing::remove(int key) {
    int h1 = hash1(key);
    int h2 = hash2(key);

    for (int i = 0; i < capacity; ++i) {
        int idx = (h1 + i * h2) % capacity;

        if (!table[idx].has_value() && !used[idx])
            return false; // ключа нет

        if (table[idx].has_value() && table[idx]->first == key) {
            table[idx].reset();
            --size;
            return true;
        }
    }
    return false;
}

// Вывод таблицы
void DoubleHashing::display() const {
    cout << "Double Hashing Table:\n";
    for (int i = 0; i < capacity; ++i) {
        if (table[i].has_value())
            cout << i << ": (" << table[i]->first << ", " << table[i]->second << ")\n";
        else
            cout << i << ": empty\n";
    }
}

// Расширение таблицы
void DoubleHashing::rehash() {
    vector<optional<pair<int, int>>> oldTable = table;

    capacity *= 2;
    table.clear();
    table.resize(capacity);
    used.clear();
    used.resize(capacity, false);
    size = 0;

    for (auto& slot : oldTable) {
        if (slot.has_value()) {
            insert(slot->first, slot->second);
        }
    }
}
