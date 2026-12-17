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

void bitwiseSort(vector<int>& a, int l, int r, int k) {
    if (l >= r || k < 0) return;

    int i = l;
    int j = r;
    unsigned int mask = (1U << k);

    if (k == 31) {
        while (i <= j) {
            while (i <= j && (a[i] & mask) != 0) i++;
            while (i <= j && (a[j] & mask) == 0) j--;
            if (i < j) {
                swap(a[i], a[j]);
                i++;
                j--;
            }
        }
    }
    else {
        while (i <= j) {
            while (i <= j && (a[i] & mask) == 0) i++;
            while (i <= j && (a[j] & mask) != 0) j--;
            if (i < j) {
                swap(a[i], a[j]);
                i++;
                j--;
            }
        }
    }

    bitwiseSort(a, l, j, k - 1);
    bitwiseSort(a, i, r, k - 1);
}

int main() {
    vector<int> test = { -12, 5, 0, -3, 8, 1 };
    if (!test.empty()) {
        bitwiseSort(test, 0, test.size() - 1, 31);
    }
    if (isSorted(test)) {
        cout << "“естовый массив успешно отсортирован." << endl;
    }
    return 0;
}
