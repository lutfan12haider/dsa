#include<iostream>
#include<list>
using namespace std;

class Hashing {
    int size;
    int* table;
    list<int>* chain;

public:
    Hashing(int s) {
        size = s;

        table = new int[size];
        chain = new list<int>[size];

        int i;
        for(i = 0; i < size; i++)
            table[i] = -1;
    }

    // -----------------------
    // HASH FUNCTIONS
    // -----------------------
    int h1(int key) {
        return key % size;
    }

    int h2(int key) {
        return 7 - (key % 7);
    }

    // -----------------------
    // 1. SEPARATE CHAINING
    // -----------------------
    void insertChain(int key) {
        int index = h1(key);
        chain[index].push_back(key);
    }

    // -----------------------
    // 2. LINEAR PROBING
    // -----------------------
    void insertLinear(int key) {
        int index = h1(key);

        while(table[index] != -1) {
            index = (index + 1) % size;
        }

        table[index] = key;
    }

    // -----------------------
    // 3. QUADRATIC PROBING
    // -----------------------
    void insertQuadratic(int key) {
        int index = h1(key);
        int i = 0;

        while(table[(index + i*i) % size] != -1) {
            i++;
        }

        table[(index + i*i) % size] = key;
    }

    // -----------------------
    // 4. DOUBLE HASHING
    // -----------------------
    void insertDouble(int key) {
        int index = h1(key);
        int step = h2(key);
        int i = 0;

        while(table[(index + i * step) % size] != -1) {
            i++;
        }

        table[(index + i * step) % size] = key;
    }

    // -----------------------
    // DISPLAY CHAINING
    // -----------------------
    void displayChain() {
        int i;
        for(i = 0; i < size; i++) {
            cout << i << " -> ";
            for(int x : chain[i])
                cout << x << " ";
            cout << endl;
        }
    }

    // -----------------------
    // DISPLAY TABLE
    // -----------------------
    void displayTable() {
        int i;
        for(i = 0; i < size; i++) {
            cout << i << " : " << table[i] << endl;
        }
    }
};

int main() {
    Hashing h(10);

    // CHAINING
    h.insertChain(10);
    h.insertChain(20);
    h.insertChain(30);

    cout << "Chaining:\n";
    h.displayChain();

    // LINEAR
    h.insertLinear(10);
    h.insertLinear(20);
    h.insertLinear(30);

    cout << "\nLinear Probing:\n";
    h.displayTable();

    return 0;
}
