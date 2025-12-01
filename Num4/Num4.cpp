#include <iostream>
#include <sstream>
#include <string>
#include "BST.h"

using namespace std;

int main() {
    BST tree;
    string line;
    cout << "Type numbers space-separated: ";
    getline(cin, line);
    stringstream ss(line);
    int x;
    while (ss >> x) {
        tree.insert(x);
    }

    cout << "Tree height: " << tree.height() << endl;
    return 0;
}