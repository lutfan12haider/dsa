#include <iostream>
#include <vector>
#include <stack>
using namespace std;

struct Package {
    string id;
    int time;
};

class MinHeap {
public:
    vector<Package> heap;

    void insert(Package p) {
        heap.push_back(p);
        int i = heap.size() - 1;

        while (i != 0 && heap[(i - 1) / 2].time > heap[i].time) {
            swap(heap[i], heap[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }

    void heapify(int i) {
        int smallest = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;

        if (l < heap.size() && heap[l].time < heap[smallest].time)
            smallest = l;

        if (r < heap.size() && heap[r].time < heap[smallest].time)
            smallest = r;

        if (smallest != i) {
            swap(heap[i], heap[smallest]);
            heapify(smallest);
        }
    }

    Package extractMin() {
        Package root = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        heapify(0);
        return root;
    }
};

int main() {
    MinHeap h;

    h.insert({"pkg1", 45});
    h.insert({"pkg2", 20});
    h.insert({"pkg3", 35});
    h.insert({"pkg4", 10});
    h.insert({"pkg5", 50});
    h.insert({"pkg6", 30});
    h.insert({"pkg7", 25});

    cout << "First 3 Packages to Process (Earliest Arrival): ";

    for (int i = 0; i < 3; i++) {
        Package p = h.extractMin();
        cout << p.id << " ";
    }

    stack<Package> st;

    for (int i = 0; i < h.heap.size(); i++)
        st.push(h.heap[i]);

    cout << endl;
    cout << "Remaining Packages (Latest Arrival): ";

    while (!st.empty()) {
        cout << st.top().id << " ";
        st.pop();
    }

    return 0;
}
