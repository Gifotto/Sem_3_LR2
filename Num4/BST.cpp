#include "BST.h"

// Конструктор узла
Node::Node(int v) : value(v), left(nullptr), right(nullptr) {}

// Конструктор дерева
BST::BST() : root(nullptr) {}

// Деструктор
BST::~BST() {
    clear(root);
}

// Очистка дерева
void BST::clear(Node* node) {
    if (!node) return;
    clear(node->left);
    clear(node->right);
    delete node;
}

// Вставка элемента (рекурсивно)
Node* BST::insert(Node* node, int value) {
    if (!node) return new Node(value);
    if (value < node->value)
        node->left = insert(node->left, value);
    else if (value > node->value)
        node->right = insert(node->right, value);
    return node; // если значение уже есть, ничего не делаем
}

void BST::insert(int value) {
    root = insert(root, value);
}

// Поиск элемента
bool BST::search(Node* node, int value) {
    if (!node) return false;
    if (value == node->value) return true;
    if (value < node->value) return search(node->left, value);
    return search(node->right, value);
}

bool BST::search(int value) {
    return search(root, value);
}

// Нахождение минимального элемента
Node* BST::findMin(Node* node) {
    while (node && node->left)
        node = node->left;
    return node;
}

// Удаление элемента
Node* BST::remove(Node* node, int value) {
    if (!node) return nullptr;
    if (value < node->value)
        node->left = remove(node->left, value);
    else if (value > node->value)
        node->right = remove(node->right, value);
    else {
        if (!node->left) {
            Node* temp = node->right;
            delete node;
            return temp;
        }
        else if (!node->right) {
            Node* temp = node->left;
            delete node;
            return temp;
        }
        else {
            Node* temp = findMin(node->right);
            node->value = temp->value;
            node->right = remove(node->right, temp->value);
        }
    }
    return node;
}

void BST::remove(int value) {
    root = remove(root, value);
}

// Вычисление высоты дерева
int BST::height(Node* node) {
    if (!node) return -1; // vliaet na otvet
    int lh = height(node->left);
    int rh = height(node->right);
    return max(lh, rh) + 1;
}

int BST::height() {
    return height(root);
}

// In-order обход
void BST::inorder(Node* node) {
    if (!node) return;
    inorder(node->left);
    cout << node->value << " ";
    inorder(node->right);
}

void BST::printInOrder() {
    inorder(root);
    cout << endl;
}
