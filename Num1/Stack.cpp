#include "Stack.h"
#include <iostream>
using namespace std;

// --- Добавление элемента в стек ---
void Spush(Stack*& top, const string& value, int& size, int maxSize) {
    if (isFull(size, maxSize)) {
        cout << "Стек переполнен! Добавление невозможно.\n";
        return;
    }

    Stack* newStack = new Stack;
    newStack->val = value;
    newStack->next = top;
    top = newStack;
    size++;
}

// --- Удаление элемента из стека ---
string Spop(Stack*& top, int& size) {
    if (isEmpty(top)) {
        cout << "Стек пуст! Удаление невозможно.\n";
        return "";
    }

    string value = top->val;
    Stack* temp = top;
    top = top->next;
    delete temp;
    size--;
    return value;
}

// --- Чтение верхнего элемента ---
string peek(Stack* top) {
    if (isEmpty(top)) {
        cout << "Стек пуст!\n";
        return "";
    }
    return top->val;
}

// --- Проверка на пустоту ---
bool isEmpty(Stack* top) {
    return top == nullptr;
}

// --- Проверка на заполненность ---
bool isFull(int size, int maxSize) {
    return size >= maxSize;
}

// --- Вывод содержимого стека ---
void print(Stack* top) {
    cout << "Стек: ";
    Stack* current = top;
    while (current != nullptr) {
        cout << current->val << " ";
        current = current->next;
    }
    cout << endl;
}

// --- Очистка стека ---
void Sclear(Stack*& top, int& size) {
    while (!isEmpty(top)) {
        Spop(top, size);
    }
}
