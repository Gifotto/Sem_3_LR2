#include <iostream>
#include <map>
#include <string>
#include "DynamicArray.h"
#include "Stack.h"
using namespace std;

// Граф зависимостей: task -> список зависимостей
map<string, DynamicArray> graph;
map<string, int> state; // 0 = не посещена, 1 = в стеке, 2 = завершена

bool dfsIterative(const string& start, int maxSize) {
    Stack* st = nullptr;
    int size = 0; // текущий размер стека

    Spush(st, start, size, maxSize);
    state[start] = 1;

    map<string, int> indexMap;
    indexMap[start] = 0;

    while (!isEmpty(st)) {
        string task = peek(st);
        int index = indexMap[task];

        // Если у задачи закончились зависимости
        if (index == Mlength(graph[task])) {
            state[task] = 2;
            Spop(st, size);// удаляем из стека
            continue;
        }

        // Берём следующую зависимость
        string next = Mget(graph[task], index);
        indexMap[task] = index + 1;

        if (state[next] == 0) {
            state[next] = 1;
            Spush(st, next, size, maxSize);
            indexMap[next] = 0;
        }
        else if (state[next] == 1) {
            return false; // найден цикл
        }
        // state[next] == 2 → уже обработана
    }

    return true;
}

bool canFinish(DynamicArray& tasks, int maxSize) {
    for (int i = 0; i < Mlength(tasks); i++) {
        string t = Mget(tasks, i);

        // Если задача ещё не посещалась — запускаем DFS
        if (state[t] == 0) {
            if (!dfsIterative(t, maxSize))
                return false;
        }
    }
    return true;
}

int main() {
    setlocale(0, "");
    int n;
    cout << "Введите количество задач: ";
    cin >> n;

    DynamicArray tasks;
    Minit(tasks, n);

    cout << "Введите имена задач:\n";
    for (int i = 0; i < n; i++) {
        string t;
        cin >> t;
        Mpush_back(tasks, t);
        state[t] = 0;
        Minit(graph[t], 0); // инициализируем пустой DynamicArray для зависимостей
    }

    cout << "Введите зависимости в формате:\n";
    cout << "<задача> <k> <зависимости>\n";
    cout << "k = 0, если задача не зависит ни от кого.\n";

    for (int i = 0; i < Mlength(tasks); i++) {
        string A;
        int k;
        cin >> A >> k;
        for (int j = 0; j < k; j++) {
            string B;
            cin >> B;
            Mpush_back(graph[B], A); // A зависит от B
        }
    }

    int maxSize = 1000; // размер стека

    if (canFinish(tasks, maxSize))
        cout << "Возможно выполнить все задачи\n";
    else
        cout << "Невозможно выполнить (найден цикл)\n";

    // Очистка памяти
    for (int i = 0; i < Mlength(tasks); i++) {
        string t = Mget(tasks, i);
        delArr(graph[t]);
    }
    delArr(tasks);

    return 0;
}
