#include <iostream>
#include <vector>

using namespace std;

// Функция проверки отсортированного массива на упорядоченность (по ТЗ)
bool isSorted(const vector<int>& a) {
    for (size_t i = 1; i < a.size(); ++i) {
        if (a[i] < a[i - 1]) {
            return false; // Нашли нарушение порядка
        }
    }
    return true; // Массив успешно отсортирован
}

int main() {
    cout << "Проект лабораторной работы №3 запущен." << endl;

    // Временный тест для проверки функции isSorted
    vector<int> test = { 1, 2, 3, 5, 4 };
    if (!isSorted(test)) {
        cout << "Проверка корректности работает: массив не упорядочен!" << endl;
    }

    return 0;
}
