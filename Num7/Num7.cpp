#include "LRUCache.h"
#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

int main() {
    setlocale(0, "");

    cout << "viv cap and Q" << endl;
    int cap, Q;
    cin >> cap >> Q;
    cin.ignore();

    LRUCache cache(cap);
    vector<string> results;
    
    cout << "comaids SET and GET: " << endl;
    for (int i = 0; i < Q; ++i) {
        string line;
        getline(cin, line);
        stringstream ss(line);
        string cmd;
        ss >> cmd;

        if (cmd == "SET") {
            string x, y;
            ss >> x >> y;
            cache.set(x, y);
        }
        else if (cmd == "GET") {
            string x;
            ss >> x;
            results.push_back(cache.get(x));
        }
    }

    for (auto& r : results)
        cout << r << " ";
    cout << endl;

    cache.printCache();

    return 0;
}
