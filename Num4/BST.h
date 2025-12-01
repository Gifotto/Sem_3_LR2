#pragma once
#include <iostream>
using namespace std;

struct Node {
    int value;
    Node* left;
    Node* right;
    Node(int v);
};

class BST {
private:
    Node* root;

    Node* insert(Node* node, int value);
    bool search(Node* node, int value);
    Node* remove(Node* node, int value);
    Node* findMin(Node* node);
    int height(Node* node);
    void inorder(Node* node);

public:
    BST();
    ~BST();

    void insert(int value);
    bool search(int value);
    void remove(int value);
    int height();
    void printInOrder();

    void clear(Node* node);
};
