#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <string>
#include <limits>
#include <unordered_map>
#include "DoubleHashing.h"
#include "CuckooHashing.h"
#include "Queue.h"
#include "EmpiricalTest.h"

using namespace std;

struct Route { string from, to; int delay; };

const int MAX_ID = 1000; // для кодирования маршрута в int

int findMinDelayWithQueue(
    DoubleHashing& dh,
    const vector<int>& servers,   // id серверов
    int start,
    int end
) {
    unordered_map<int, int> dist;
    for (int s : servers) dist[s] = INT32_MAX;
    dist[start] = 0;

    Queue<int> q(servers.size());
    q.push(start);

    while (!q.isEmpty()) {
        int u = q.pop();

        for (int v : servers) {
            int key = u * MAX_ID + v; // кодируем маршрут
            auto delayOpt = dh.search(key);
            if (delayOpt.has_value()) {
                int delay = delayOpt.value();
                if (dist[u] + delay < dist[v]) {
                    dist[v] = dist[u] + delay;
                    q.push(v);
                }
            }
        }
    }

    return dist[end] == INT32_MAX ? -1 : dist[end];
}

int main() {
    setlocale(0, "");

    int N = 1000; // количество вставляемых элементов
    int M = 5000;  // количество поисков

    runEmpiricalTest(N, M);

    cout << endl << "Оптимизация маршрутов с минимальной задержкой" << endl;

    int n;
    cout << "Введите количество маршрутов: ";
    cin >> n;

    vector<Route> routes(n);
    for (int i = 0; i < n; ++i) {
        cout << "Маршрут #" << i + 1 << " (откуда куда задержка): ";
        cin >> routes[i].from >> routes[i].to >> routes[i].delay;
    }

    string startServer, endServer;
    cout << "Начальный сервер: ";
    cin >> startServer;
    cout << "Конечный сервер: ";
    cin >> endServer;

    // Преобразуем имена серверов в int id
    unordered_map<string, int> serverIds;
    vector<int> servers;
    int nextId = 1;
    for (auto& r : routes) {
        if (serverIds.find(r.from) == serverIds.end()) {
            serverIds[r.from] = nextId++;
            servers.push_back(serverIds[r.from]);
        }
        if (serverIds.find(r.to) == serverIds.end()) {
            serverIds[r.to] = nextId++;
            servers.push_back(serverIds[r.to]);
        }
    }

    // Создаём хеш-таблицу маршрутов
    DoubleHashing dh(2 * n); // достаточно емкости
    for (auto& r : routes) {
        int u = serverIds[r.from];
        int v = serverIds[r.to];
        int key = u * MAX_ID + v;
        dh.insert(key, r.delay);
    }

    int minDelay = findMinDelayWithQueue(dh, servers, serverIds[startServer], serverIds[endServer]);
    if (minDelay != -1)
        cout << "Минимальная задержка: " << minDelay << endl;
    else
        cout << "Путь не найден" << endl;

    return 0;
}
