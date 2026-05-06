#include<iostream>
using namespace std;

void heapify(int arr[], int n, int i) {
    int smallest = i;
    int l = 2*i + 1;
    int r = 2*i + 2;

    if(l < n && arr[l] < arr[smallest])
        smallest = l;

    if(r < n && arr[r] < arr[smallest])
        smallest = r;

    if(smallest != i) {
        swap(arr[i], arr[smallest]);
        heapify(arr, n, smallest);
    }
}

void insert(int arr[], int &n, int value) {
    n++;
    arr[n-1] = value;

    int i = n-1;

    while(i > 0 && arr[(i-1)/2] > arr[i]) {
        swap(arr[i], arr[(i-1)/2]);
        i = (i-1)/2;
    }
}

void deleteRoot(int arr[], int &n) {
    arr[0] = arr[n-1];
    n--;
    heapify(arr, n, 0);
}

void print(int arr[], int n) {
    int i;
    for(i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

int main() {
    int arr[100];
    int n = 0;

    insert(arr, n, 10);
    insert(arr, n, 20);
    insert(arr, n, 5);
    insert(arr, n, 30);

    print(arr, n);

    deleteRoot(arr, n);

    print(arr, n);

    return 0;
}
