//Imagine parking cars in a row of 5 parking spots (0,1,2,3,4).
//
//Car #10 wants spot 0 (10%5=0)
//
//Car #15 also wants spot 0 (15%5=0) ? COLLISION!
//
//Linear probing solution: If your spot is taken, park in the next available spot


#include <iostream>
using namespace std;

class LinearProbing {
    int* table; // A row of parking spots (array)
    int size;     // How many parking spots (5)
    
public:
    LinearProbing(int s) {
        size = s;
        table = new int[size]; // Create 5 parking spots
        for (int i = 0; i < size; i++) 
            table[i] = -1;  // -1 means empty spot
    }
    // Hash Function - Deciding which spot you want
    int hash(int key) {
        return key % size;  // 10%5 = 0, 15%5 = 0, 20%5 = 0
    }
    
    void insert(int key) {
        int index = hash(key); // 0
        while (table[index] != -1)           // while spot is taken
            index = (index + 1) % size;      // move to next slot
        table[index] = key;     // Park the car here
    }
    
   bool search(int key) {
     int index = hash(key);              // Start at preferred spot
    
    while (table[index] != -1) {        // While spot has a car
        if (table[index] == key)        // Is this our car?
            return true;                // YES! Found it
        index = (index + 1) % size;     // NO, check next spot
    }
    return false;                       // Found empty spot = car not here
}
    
    ~LinearProbing() {
        delete[] table;
    }
};

int main() {
    LinearProbing ht(5);
    
    ht.insert(10);  // hash(10)%5 = 0
    ht.insert(15);  // hash(15)%5 = 0 (collision - goes to index 1)
    ht.insert(20);  // hash(20)%5 = 0 (collision - goes to index 2)
    
    cout << "Search 15: " << ht.search(15) << endl;  // Output: 1 (true)
    cout << "Search 99: " << ht.search(99) << endl;  // Output: 0 (false)
    
    return 0;
}
