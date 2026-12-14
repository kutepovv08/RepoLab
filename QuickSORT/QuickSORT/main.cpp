#include <iostream>
#include <vector>

using namespace std;

bool isSorted(const vector<int>& a) {
    for (size_t i = 1; i < a.size(); ++i) {
        if (a[i] < a[i - 1]) {
            return false;
        }
    }
    return true;
}

void quickSortHoare3(vector<int>& a, int l, int r) {
    if (l >= r) return;

    int i = l;
    int j = r;
    int x = a[(l + r) / 2];

    while (i <= j) {
        while (i <= r && a[i] < x) i++;
        while (j >= l && a[j] > x) j--;

        if (i <= j) {
            swap(a[i], a[j]);
            i++;
            j--;
        }
    }

    if (l < j) quickSortHoare3(a, l, j);
    if (i < r) quickSortHoare3(a, i, r);
}

int main() {
    vector<int> test = { 34, 12, 55, 4, 99, 12, 1 };
    if (!test.empty()) {
        quickSortHoare3(test, 0, test.size() - 1);
    }
    if (isSorted(test)) {
        cout << "Тестовый массив успешно отсортирован алгоритмом Хоара." << endl;
    }
    return 0;
}
