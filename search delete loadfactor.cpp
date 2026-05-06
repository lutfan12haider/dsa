#include<iostream>
#include<list>
using namespace std;

class HashTable {
    int size;
    list<int>* table;

public:
    HashTable(int s) {
        size = s;
        table = new list<int>[size];
    }

    int hashFunction(int key) {
        return key % size;
    }

    void insert(int key) {
        int index = hashFunction(key);
        table[index].push_back(key);
    }

    bool search(int key) {
        int index = hashFunction(key);

        for(int x : table[index]) {
            if(x == key)
                return true;
        }
        return false;
    }

    void deleteKey(int key) {
        int index = hashFunction(key);
        table[index].remove(key);
    }

    void display() {
        int i;
        for(i = 0; i < size; i++) {
            cout << i << " -> ";
            for(int x : table[i])
                cout << x << " ";
            cout << endl;
        }
    }

    float loadFactor(int n) {
        return (float)n / size;
    }
};

int main() {
    HashTable h(10);

    h.insert(10);
    h.insert(20);
    h.insert(30);
    h.insert(25);

    cout << "Search 20: " << h.search(20) << endl;

    h.deleteKey(20);

    cout << "After deletion:\n";
    h.display();

    cout << "Load Factor: " << h.loadFactor(3) << endl;

    return 0;
}
