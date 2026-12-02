#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

bool isSorted(const vector<int>& a) {
    for (size_t i = 1; i < a.size(); ++i) {
        if (a[i] < a[i - 1]) return false;
    }
    return true;
}

// Алгоритм сортировки Шелла на основе блок-схем из лекции
void shellSort(vector<int>& a, const vector<int>& h) {
    int n = a.size();
    int t = h.size() - 1;

    for (int i = 0; i <= t; ++i) {
        int s = h[i];
        for (int b = 0; b < s; ++b) {
            for (int j = b + s; j < n; j += s) {
                int x = a[j];
                int k = j - s;
                while (k >= 0 && a[k] > x) {
                    a[k + s] = a[k];
                    k -= s;
                }
                a[k + s] = x;
            }
        }
    }
}

// 1. Стандартные шаги Шелла (n/2)
vector<int> getShellGaps(int n) {
    vector<int> h;
    for (int step = n / 2; step > 0; step /= 2) h.push_back(step);
    if (h.empty() || h.back() != 1) h.push_back(1);
    return h;
}

// 2. Шаги по Кнуту (3h + 1)
vector<int> getKnuthGaps(int n) {
    vector<int> h;
    int step = 1;
    while (step < n) {
        h.push_back(step);
        step = 3 * step + 1;
    }
    vector<int> reversed_h;
    for (int i = h.size() - 1; i >= 0; --i) reversed_h.push_back(h[i]);
    return reversed_h;
}

// 3. Шаги по Сэджвику
vector<int> getSedgewickGaps(int n) {
    vector<int> h;
    int j = 0;
    while (true) {
        int step;
        if (j % 2 == 0) step = 9 * pow(2, j) - 9 * pow(2, j / 2) + 1;
        else step = 8 * pow(2, j) - 6 * pow(2, (j + 1) / 2) + 1;
        if (step >= n) break;
        h.push_back(step);
        j++;
    }
    vector<int> reversed_h;
    for (int i = h.size() - 1; i >= 0; --i) reversed_h.push_back(h[i]);
    if (reversed_h.empty() || reversed_h.back() != 1) reversed_h.push_back(1);
    return reversed_h;
}

int main() {
    vector<int> arr = { 9, 3, 4, 1, 5, 8, 2, 7, 6 };
    vector<int> h = getShellGaps(arr.size());

    shellSort(arr, h);

    if (isSorted(arr)) {
        cout << "Алгоритм сортировки успешно протестирован на базовом массиве!" << endl;
    }
    return 0;
}

