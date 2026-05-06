#include <iostream>
using namespace std;

struct Item {
    int mark;
    int freq;
    bool occupied;
};

class HashTable {
public:
    Item* table;
    int size;
    int count;

    HashTable(int s) {
        size = s;
        count = 0;
        table = new Item[size];
        for (int i = 0; i < size; i++)
            table[i].occupied = false;
    }

    int h1(int key) {
        return key % size;
    }

    int h2(int key) {
        return 1 + (key % (size - 1));
    }

    void rehash() {
        int oldSize = size;
        size = size * 2;
        Item* oldTable = table;

        table = new Item[size];
        for (int i = 0; i < size; i++)
            table[i].occupied = false;

        count = 0;

        for (int i = 0; i < oldSize; i++) {
            if (oldTable[i].occupied) {
                for (int j = 0; j < oldTable[i].freq; j++)
                    insert(oldTable[i].mark);
            }
        }
    }

    void insert(int key) {
        if ((float)count / size > 0.7)
            rehash();

        int index = h1(key);
        int step = h2(key);

        while (table[index].occupied && table[index].mark != key) {
            index = (index + step) % size;
        }

        if (!table[index].occupied) {
            table[index].mark = key;
            table[index].freq = 1;
            table[index].occupied = true;
            count++;
        } else {
            table[index].freq++;
        }
    }
};

struct Pair {
    int mark;
    int freq;
};

void merge(Pair arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    Pair L[100], R[100];

    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;

    while (i < n1 && j < n2) {
        if (L[i].freq < R[j].freq ||
           (L[i].freq == R[j].freq && L[i].mark < R[j].mark)) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];
}

void mergeSort(Pair arr[], int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

int main() {
    int marks[] = {85, 90, 75, 85, 60, 90, 85, 75};
    int n = 8;

    HashTable ht(5);

    for (int i = 0; i < n; i++)
        ht.insert(marks[i]);

    Pair arr[100];
    int idx = 0;

    for (int i = 0; i < ht.size; i++) {
        if (ht.table[i].occupied) {
            arr[idx].mark = ht.table[i].mark;
            arr[idx].freq = ht.table[i].freq;
            idx++;
        }
    }

    mergeSort(arr, 0, idx - 1);

    cout << "Sorted Marks by Frequency:" << endl;

    for (int i = 0; i < idx; i++) {
        cout << i + 1 << ". " << arr[i].mark << ": " << arr[i].freq << " student" << endl;
    }

    return 0;
}
