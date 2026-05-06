#include<iostream>
using namespace std;

class PriorityQueue {
    int arr[100];
    int priority[100];
    int size;

public:
    PriorityQueue() {
        size = 0;
    }

    void insert(int value, int prio) {
        int i = size - 1;

        while(i >= 0 && priority[i] < prio) {
            arr[i + 1] = arr[i];
            priority[i + 1] = priority[i];
            i--;
        }

        arr[i + 1] = value;
        priority[i + 1] = prio;
        size++;
    }

    void deleteItem() {
        if(size == 0)
            return;

        size--;
    }

    void display() {
        int i;
        for(i = 0; i < size; i++) {
            cout << arr[i] << "(" << priority[i] << ") ";
        }
        cout << endl;
    }
};

int main() {
    PriorityQueue pq;

    pq.insert(10, 1);
    pq.insert(20, 3);
    pq.insert(30, 2);
    pq.insert(40, 5);

    cout << "Priority Queue: ";
    pq.display();

    pq.deleteItem();

    cout << "After deletion: ";
    pq.display();

    return 0;
}
