#include <iostream>
using namespace std;

struct Node {
    int id;
    string desc;
    Node* left;
    Node* right;
};

Node* createNode(int id, string desc) {
    Node* n = new Node();
    n->id = id;
    n->desc = desc;
    n->left = NULL;
    n->right = NULL;
    return n;
}

Node* insert(Node* root, int id, string desc) {
    if (root == NULL)
        return createNode(id, desc);

    if (id < root->id)
        root->left = insert(root->left, id, desc);
    else if (id > root->id)
        root->right = insert(root->right, id, desc);

    return root;
}

void inorder(Node* root) {
    if (root != NULL) {
        inorder(root->left);
        cout << root->id << " ";
        inorder(root->right);
    }
}

void printKInRange(Node* root, int low, int high, int &k) {
    if (root == NULL || k <= 0)
        return;

    if (root->id > low)
        printKInRange(root->left, low, high, k);

    if (root->id >= low && root->id <= high && k > 0) {
        cout << root->id << " ";
        k--;
    }

    if (root->id < high)
        printKInRange(root->right, low, high, k);
}

int closest(Node* root, int target) {
    int closestVal = root->id;

    while (root != NULL) {
        if (abs(root->id - target) < abs(closestVal - target))
            closestVal = root->id;

        if (target < root->id)
            root = root->left;
        else if (target > root->id)
            root = root->right;
        else
            return root->id;
    }

    return closestVal;
}

Node* minValue(Node* node) {
    Node* current = node;
    while (current->left != NULL)
        current = current->left;
    return current;
}

Node* deleteNode(Node* root, int id) {
    if (root == NULL)
        return root;

    if (id < root->id)
        root->left = deleteNode(root->left, id);
    else if (id > root->id)
        root->right = deleteNode(root->right, id);
    else {
        if (root->left == NULL)
            return root->right;
        else if (root->right == NULL)
            return root->left;

        Node* temp = minValue(root->right);
        root->id = temp->id;
        root->desc = temp->desc;
        root->right = deleteNode(root->right, temp->id);
    }
    return root;
}

void deleteMultiples(Node* &root, int n, int &m) {
    if (root == NULL || m <= 0)
        return;

    deleteMultiples(root->left, n, m);
    deleteMultiples(root->right, n, m);

    if (root != NULL && root->id % n == 0 && m > 0) {
        int val = root->id;
        root = deleteNode(root, val);
        m--;
        deleteMultiples(root, n, m);
    }
}

int main() {
    Node* root = NULL;

    root = insert(root, 30, "A");
    root = insert(root, 20, "B");
    root = insert(root, 40, "C");
    root = insert(root, 10, "D");
    root = insert(root, 25, "E");
    root = insert(root, 35, "F");
    root = insert(root, 50, "G");
    root = insert(root, 60, "H");

    int k = 2;
    printKInRange(root, 10, 50, k);
    cout << endl;

    cout << closest(root, 43) << endl;

    int m = 2;
    deleteMultiples(root, 20, m);

    inorder(root);

    return 0;
}
