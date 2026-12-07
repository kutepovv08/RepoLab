#include <iostream>
#include <vector>

using namespace std;

bool isSorted(const vector<int>& a) {
    for (size_t i = 1; i < a.size(); ++i) {
        if (a[i] < a[i - 1]) return false;
    }
    return true;
}

void sift2(vector<int>& a, int n, int i) {
    int j = 2 * i + 1;
    int x = a[i];
    bool f = true;

    while (j < n && f) {
        if (j + 1 < n && a[j + 1] > a[j]) {
            j = j + 1;
        }
        if (a[j] > x) {
            a[i] = a[j];
            i = j;
            j = 2 * i + 1;
        }
        else {
            f = false;
        }
    }
    a[i] = x;
}

void heapSort(vector<int>& a) {
    int n = a.size();
    for (int i = n / 2 - 1; i >= 0; --i) {
        sift2(a, n, i);
    }
    for (int i = n - 1; i >= 1; --i) {
        swap(a[0], a[i]);
        sift2(a, i, 0);
    }
}

int main() {
    vector<int> test = { 4, 10, 3, 5, 1 };
    heapSort(test);
    if (isSorted(test)) {
        cout << "Алгоритм Heapsort успешно протестирован." << endl;
    }
    return 0;
}
