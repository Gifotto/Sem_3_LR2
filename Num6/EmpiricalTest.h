#pragma once
#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include "DoubleHashing.h"
#include "CuckooHashing.h"

using namespace std;

static void runEmpiricalTest(int N, int M) {
    cout << "=== Empirical hashing test ===" << endl;

    // Генерируем последовательность ключей
    vector<int> data(N);
    for (int i = 0; i < N; i++) data[i] = i;

    // Генерируем случайные ключи для поиска
    vector<int> searchKeys(M);
    mt19937 gen(42); // фиксированный seed
    uniform_int_distribution<> dist(0, N - 1);
    for (int i = 0; i < M; i++) searchKeys[i] = dist(gen);

    cout << "--- Double Hashing ---" << endl;
    DoubleHashing dh1(N / 2); // уменьшаем емкость, чтобы было переполнение
    for (int x : data) dh1.insert(x, x); // вставляем ключ и значение одинаково

    auto start = chrono::high_resolution_clock::now();
    for (int x : searchKeys) {
        auto res = dh1.search(x); // возвращает optional<int>
        // можно проверять res.has_value() при необходимости
    }
    auto end = chrono::high_resolution_clock::now();

    cout << "Double hashing search time: "
        << chrono::duration_cast<chrono::microseconds>(end - start).count()
        << " us" << endl;

    cout << "--- Cuckoo Hashing ---" << endl;
    CuckooHashing ch(N / 2, 32); // уменьшаем capacity для переполнения
    for (int x : data) ch.insert(x, x); // вставляем ключ и значение

    start = chrono::high_resolution_clock::now();
    for (int x : searchKeys) {
        auto res = ch.search(x); // возвращает bool, можно проверять
    }
    end = chrono::high_resolution_clock::now();

    cout << "Cuckoo hashing search time: "
        << chrono::duration_cast<chrono::microseconds>(end - start).count()
        << " us" << endl;
}