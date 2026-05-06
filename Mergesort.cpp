#include<iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;
};

Node* newNode(int val) {
    Node* temp = new Node();
    temp->data = val;
    temp->next = NULL;
    return temp;
}

void insert(Node*& head, int val) {
    Node* temp = newNode(val);

    if(head == NULL) {
        head = temp;
        return;
    }

    Node* cur = head;
    while(cur->next != NULL)
        cur = cur->next;

    cur->next = temp;
}

void print(Node* head) {
    while(head != NULL) {
        cout << head->data << " ";
        head = head->next;
    }
    cout << endl;
}

Node* getMiddle(Node* head) {
    if(head == NULL)
        return head;

    Node* slow = head;
    Node* fast = head->next;

    while(fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}

Node* merge(Node* left, Node* right) {
    if(left == NULL)
        return right;

    if(right == NULL)
        return left;

    Node* result;

    if(left->data <= right->data) {
        result = left;
        result->next = merge(left->next, right);
    }
    else {
        result = right;
        result->next = merge(left, right->next);
    }

    return result;
}

Node* mergeSort(Node* head) {
    if(head == NULL || head->next == NULL)
        return head;

    Node* mid = getMiddle(head);
    Node* right = mid->next;
    mid->next = NULL;

    Node* left = mergeSort(head);
    right = mergeSort(right);

    return merge(left, right);
}

int main() {
    Node* head = NULL;

    insert(head, 30);
    insert(head, 10);
    insert(head, 50);
    insert(head, 20);

    cout << "Before Sorting: ";
    print(head);

    head = mergeSort(head);

    cout << "After Sorting: ";
    print(head);

    return 0;
}
