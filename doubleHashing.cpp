#include <iostream>
using namespace std;

class DoubleHashing {
    int* table;
    int size;
    
public:
    DoubleHashing(int s) {
        size = s;
        table = new int[size];
        for (int i = 0; i < size; i++) 
            table[i] = -1;  // -1 means empty
    }
    
    int hash1(int key) { //Determines the starting position for a key
        return key % size;  // Primary hash function
    }
    
    int hash2(int key) { // Calculate step size
        return 7 - (key % 7);  // Secondary hash function (returns 1-7)
    }
    
    void insert(int key) {
        int index = hash1(key);      // Starting position
        int step = hash2(key);       // Step size (1 to 7)
        int i = 0;
        
        // Double hashing: index + i*step
        while (table[(index + i*step) % size] != -1) // Double hashing formula
            i++; //// Keep probing if slot is occupied
        
        table[(index + i*step) % size] = key;
    }
    
    void display() {
        cout << "\nHash Table Contents:" << endl;
        cout << "Index\tValue" << endl;
        cout << "-----------------" << endl;
        for (int i = 0; i < size; i++) {
            cout << i << "\t";
            if (table[i] != -1)
                cout << table[i] << endl;
            else
                cout << "Empty" << endl;
        }
        cout << "-----------------" << endl;
    }
    
    ~DoubleHashing() {
        delete[] table;
    }
};

int main() {
    DoubleHashing ht(5);
    
    cout << "=== Inserting 10 ===" << endl;
    ht.insert(10);  // hash1=0, hash2=7-(10%7)=7-3=4, step=4
                    // Check 0+0*4=0 ? empty ? insert at 0
    ht.display();
    
    cout << "\n=== Inserting 15 ===" << endl;
    ht.insert(15);  // hash1=0, hash2=7-(15%7)=7-1=6, step=6
                    // Check 0+0*6=0 (taken) ? 0+1*6=6%5=1 (empty) ? insert at 1
    ht.display();
    
    cout << "\n=== Inserting 20 ===" << endl;
    ht.insert(20);  // hash1=0, hash2=7-(20%7)=7-6=1, step=1
                    // Check 0+0*1=0 (taken) ? 0+1*1=1 (taken) ? 0+2*1=2 (empty) ? insert at 2
    ht.display();
    
    return 0;
}
