//Linear Probing: "If your spot is taken, take the NEXT spot" (1, 2, 3, 4...)
//
//Quadratic Probing: "If your spot is taken, jump further each time" (1, 4, 9, 16...)


#include <iostream>
using namespace std;

class QuadraticProbing {
    int* table;
    int size;
    
public:
    QuadraticProbing(int s) {
        size = s;
        table = new int[size];
        for (int i = 0; i < size; i++) 
            table[i] = -1;  // -1 means empty
    }
    
    int hash(int key) {
        return key % size;
    }
    
    void insert(int key) {
        int index = hash(key);
        int i = 0;  // Quadratic counter ( How many times we've tried )
        
        // Quadratic probing: check index + 0², index + 1², index + 2², etc.
        while (table[(index + i*i) % size] != -1)
            i++; //  Try bigger jump next time
        
        table[(index + i*i) % size] = key;
    }
    
    bool search(int key) {
        int index = hash(key);
        int i = 0;
        
        while (table[(index + i*i) % size] != -1) {
            if (table[(index + i*i) % size] == key) 
                return true;
            i++;
        }
        return false;
    }
    
    ~QuadraticProbing() {
        delete[] table;
    }
};

int main() {
    QuadraticProbing ht(5);
    
    ht.insert(10);  // hash(10)%5 = 0 ? check 0+0²=0 ? empty ? insert at 0
    ht.insert(15);  // hash(15)%5 = 0 ? check 0+0²=0 (taken) ? 0+1²=1 (empty) ? insert at 1
    ht.insert(20);  // hash(20)%5 = 0 ? check 0+0²=0 (taken) ? 0+1²=1 (taken) ? 0+2²=4 (empty) ? insert at 4
    
    cout << "Search 15: " << ht.search(15) << endl;  // Output: 1 (true)
    cout << "Search 99: " << ht.search(99) << endl;  // Output: 0 (false)
    
    return 0;
}
