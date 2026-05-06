// Creates a hash table where each index has a linked list (chain)
// to store multiple keys that hash to the same index.
#include <iostream>
using namespace std;

// Node for linked list (chaining)
struct Node {
     int data;      // The actual key value (like 10, 15, 20)
     Node* next;    // Pointer to the next node in the chain
    
    Node(int val) {
        data = val;
        next = NULL;
    }
};

class Chaining {
    Node** table;  // Array of pointers to linked lists
    int size;
    
public:
    Chaining(int s) {
        size = s;
        table = new Node*[size];
        
        // Initialize all buckets to NULL (empty)
        for (int i = 0; i < size; i++) {
            table[i] = NULL;
        }
    }
    
    int hash(int key) {
        return key % size;  // Simple hash function
    }
    
    void insert(int key) {
        int index = hash(key); // Step 1: Find which bucket
        
        // Create new node
        Node* newNode = new Node(key); // Step 2: Create new node
        
        // Insert at beginning of linked list (head insertion)
        newNode->next = table[index];  // Step 3: Point to old first node
        table[index] = newNode;
        
        cout << "Inserted " << key << " at index " << index << endl;
    }
    
    
    
    void display() {
        cout << "\nHash Table Contents:" << endl;
        for (int i = 0; i < size; i++) {
            cout << "Index " << i << ": ";
            
            Node* current = table[i];
            if (current == NULL) {
                cout << "[empty]";
            } else {
                while (current != NULL) {
                    cout << current->data;
                    if (current->next != NULL) cout << " -> ";
                    current = current->next;
                }
            }
            cout << endl;
        }
        cout << endl;
    }
    
    ~Chaining() {
        // Delete all linked lists
        for (int i = 0; i < size; i++) {
            Node* current = table[i];
            while (current != NULL) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }
        delete[] table;
    }
};

int main() {
    Chaining ht(5);
    
    cout << "=== CHAINING HASH TABLE ===" << endl;
    
    // All these keys hash to index 0 (10%5=0, 15%5=0, 20%5=0)
    ht.insert(10);
    ht.insert(15);
    ht.insert(20);
    
    // Different index
    ht.insert(7);   // 7%5=2
    ht.insert(12);  // 12%5=2 (collision at index 2)
    
    ht.display();
    
    
    
 
    
    return 0;
}
