#pragma once
#include <iostream>
#include <stdexcept>

using namespace std;

template<typename T>
class Queue {
private:
    T* data;          // массив элементов
    int capacity;     // максимальное количество элементов
    int size;         // текущее количество элементов
    int front;        // индекс начала
    int back;         // индекс конца

public:
    // --- Конструктор ---
    Queue(int cap = 100) : capacity(cap), size(0), front(0), back(0) {
        data = new T[capacity];
    }

    // --- Деструктор ---
    ~Queue() {
        delete[] data;
    }

    // --- Проверка, пуста ли очередь ---
    bool isEmpty() const {
        return size == 0;
    }

    // --- Текущее количество элементов ---
    int length() const {
        return size;
    }

    // --- Добавление элемента в очередь ---
    void push(const T& value) {
        if (size >= capacity)
            throw runtime_error("Ошибка: очередь переполнена!");
        data[back] = value;
        back = (back + 1) % capacity;
        size++;
    }

    // --- Удаление элемента из очереди ---
    T pop() {
        if (isEmpty())
            throw runtime_error("Ошибка: очередь пуста!");
        T value = data[front];
        front = (front + 1) % capacity;
        size--;
        return value;
    }

    // --- Просмотр первого элемента ---
    T peek() const {
        if (isEmpty())
            throw runtime_error("Очередь пуста!");
        return data[front];
    }

    // --- Очистка очереди (не освобождает память) ---
    void clear() {
        size = 0;
        front = 0;
        back = 0;
    }

    // --- Вывод очереди на экран ---
    void print() const {
        if (isEmpty()) {
            cout << "Очередь пуста!" << endl;
            return;
        }
        cout << "Очередь: ";
        for (int i = 0, idx = front; i < size; i++) {
            cout << data[idx] << " ";
            idx = (idx + 1) % capacity;
        }
        cout << endl;
    }
};