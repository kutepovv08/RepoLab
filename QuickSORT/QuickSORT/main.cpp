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

int main() {
    cout << "Проект быстрой сортировки Хоара запущен." << endl;
    return 0;
}
