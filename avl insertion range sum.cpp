#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    int height;
};

int getHeight(Node* n) {
    if (n == NULL) return 0;
    return n->height;
}

int max(int a, int b) {
    if (a > b) return a;
    return b;
}

Node* createNode(int data) {
    Node* n = new Node();
    n->data = data;
    n->left = NULL;
    n->right = NULL;
    n->height = 1;
    return n;
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

int getBalance(Node* n) {
    if (n == NULL) return 0;
    return getHeight(n->left) - getHeight(n->right);
}

Node* insert(Node* node, int data) {
    if (node == NULL)
        return createNode(data);

    if (data < node->data)
        node->left = insert(node->left, data);
    else if (data > node->data)
        node->right = insert(node->right, data);
    else
        return node;

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    int balance = getBalance(node);

    if (balance > 1 && data < node->left->data)
        return rightRotate(node);

    if (balance < -1 && data > node->right->data)
        return leftRotate(node);

    if (balance > 1 && data > node->left->data) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && data < node->right->data) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

int rangeSum(Node* root, int L, int R) {
    if (root == NULL)
        return 0;

    if (root->data < L)
        return rangeSum(root->right, L, R);

    if (root->data > R)
        return rangeSum(root->left, L, R);

    return root->data + rangeSum(root->left, L, R) + rangeSum(root->right, L, R);
}

int main() {
    Node* root = NULL;

    int arr[] = {200, 50, 300, 400, 700, 150};

    for (int i = 0; i < 6; i++)
        root = insert(root, arr[i]);

    int L = 100, R = 500;

    cout << rangeSum(root, L, R);

    return 0;
}
