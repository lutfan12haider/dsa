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

// --------------------
// PARTITION LOGIC
// --------------------
Node* partition(Node* head, Node* end, Node** newHead, Node** newEnd) {
    Node* pivot = end;
    Node* prev = NULL;
    Node* cur = head;
    Node* tail = pivot;

    while(cur != pivot) {
        if(cur->data < pivot->data) {

            if(*newHead == NULL)
                *newHead = cur;

            prev = cur;
            cur = cur->next;
        }
        else {
            if(prev)
                prev->next = cur->next;

            Node* temp = cur->next;
            cur->next = NULL;
            tail->next = cur;
            tail = cur;
            cur = temp;
        }
    }

    if(*newHead == NULL)
        *newHead = pivot;

    *newEnd = tail;

    return pivot;
}

// --------------------
// QUICK SORT RECURSION
// --------------------
Node* quickSortRec(Node* head, Node* end) {
    if(!head || head == end)
        return head;

    Node* newHead = NULL;
    Node* newEnd = NULL;

    Node* pivot = partition(head, end, &newHead, &newEnd);

    if(newHead != pivot) {
        Node* temp = newHead;
        while(temp->next != pivot)
            temp = temp->next;

        temp->next = NULL;

        newHead = quickSortRec(newHead, temp);

        temp = newHead;
        while(temp->next != NULL)
            temp = temp->next;

        temp->next = pivot;
    }

    pivot->next = quickSortRec(pivot->next, newEnd);

    return newHead;
}

// --------------------
// WRAPPER FUNCTION
// --------------------
Node* quickSort(Node* head) {
    Node* temp = head;

    while(temp && temp->next)
        temp = temp->next;

    return quickSortRec(head, temp);
}

int main() {
    Node* head = NULL;

    insert(head, 30);
    insert(head, 10);
    insert(head, 50);
    insert(head, 20);
    insert(head, 40);

    cout << "Before Sorting: ";
    print(head);

    head = quickSort(head);

    cout << "After Sorting: ";
    print(head);

    return 0;
}
