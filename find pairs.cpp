#include <iostream>
#include <unordered_map>
using namespace std;

int main() {
    int arr[] = {3, 4, 7, 1, 2, 9, 8};
    int n = 7;

    unordered_map<int, pair<int,int>> mp;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {

            int sum = arr[i] + arr[j];

            if (mp.find(sum) == mp.end()) {
                mp[sum] = {arr[i], arr[j]};
            } else {
                int a = mp[sum].first;
                int b = mp[sum].second;

                if (a != arr[i] && a != arr[j] && b != arr[i] && b != arr[j]) {
                    cout << "(" << a << ", " << b << ") and ("
                         << arr[i] << ", " << arr[j] << ")";
                    return 0;
                }
            }
        }
    }

    cout << "No pairs found";
    return 0;
}
