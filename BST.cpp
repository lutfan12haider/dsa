#include<iostream>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;
};

Node* createNode(int val) {
    Node* temp = new Node();
    temp->data = val;
    temp->left = NULL;
    temp->right = NULL;
    return temp;
}

// INSERT
Node* insert(Node* root, int val) {
    if(root == NULL)
        return createNode(val);

    if(val < root->data)
        root->left = insert(root->left, val);
    else if(val > root->data)
        root->right = insert(root->right, val);

    return root;
}

// SEARCH
bool search(Node* root, int key) {
    if(root == NULL)
        return false;

    if(root->data == key)
        return true;

    if(key < root->data)
        return search(root->left, key);
    else
        return search(root->right, key);
}

// MIN VALUE
Node* findMin(Node* root) {
    while(root->left != NULL)
        root = root->left;

    return root;
}

// DELETE
Node* deleteNode(Node* root, int key) {
    if(root == NULL)
        return root;

    if(key < root->data)
        root->left = deleteNode(root->left, key);
    else if(key > root->data)
        root->right = deleteNode(root->right, key);
    else {
        // Case 1: no child
        if(root->left == NULL && root->right == NULL)
            return NULL;

        // Case 2: one child
        else if(root->left == NULL) {
            Node* temp = root->right;
            return temp;
        }
        else if(root->right == NULL) {
            Node* temp = root->left;
            return temp;
        }

        // Case 3: two children
        Node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}

// TRAVERSALS
void inorder(Node* root) {
    if(root != NULL) {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

void preorder(Node* root) {
    if(root != NULL) {
        cout << root->data << " ";
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(Node* root) {
    if(root != NULL) {
        postorder(root->left);
        postorder(root->right);
        cout << root->data << " ";
    }
}

// HEIGHT
int height(Node* root) {
    if(root == NULL)
        return 0;

    int l = height(root->left);
    int r = height(root->right);

    return 1 + (l > r ? l : r);
}

// MAIN
int main() {
    Node* root = NULL;

    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 60);
    root = insert(root, 80);

    cout << "Inorder: ";
    inorder(root);

    cout << "\nPreorder: ";
    preorder(root);

    cout << "\nPostorder: ";
    postorder(root);

    cout << "\nSearch 40: " << search(root, 40);

    root = deleteNode(root, 30);

    cout << "\nAfter Deletion Inorder: ";
    inorder(root);

    cout << "\nHeight: " << height(root);

    return 0;
}
