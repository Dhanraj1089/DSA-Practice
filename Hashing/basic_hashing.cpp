#include <iostream>
#include <unordered_map>
using namespace std;

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];
    unordered_map<int, int> frequency;

    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        frequency[arr[i]]++;
    }

    cout << "\nFrequency of elements:\n";
    for (auto &it : frequency) {
        cout << it.first << " -> " << it.second << endl;
    }

    int query;
    cout << "\nEnter number to find frequency: ";
    cin >> query;

    cout << "Frequency of " << query << " is "
         << frequency[query] << endl;

    return 0;
}
