#include <iostream>
#include <string>
#include <vector>

void buildShiftTable(const std::string& P, int T[]) {
    int m = P.length();

    for (int i = 0; i < 256; i++) {
        T[i] = m;
    }

    for (int i = 0; i < m - 1; i++) {
        unsigned char c = P[i];
        T[c] = m - 1 - i;
    }
}

int findFirst(const std::string& S, const std::string& P) {
    int n = S.length();
    int m = P.length();

    if (m == 0 || m > n) return -1;

    int T[256];
    buildShiftTable(P, T);

    int i = m - 1;

    while (i < n) {
        int j = m - 1;
        int k = i;

        while (j >= 0 && S[k] == P[j]) {
            j--;
            k--;
        }

        if (j < 0) {
            return i + 1 - m;
        }

        i = i + T[(unsigned char)S[i]];
    }

    return -1;
}

std::vector<int> findAll(const std::string& S, const std::string& P) {
    std::vector<int> result;
    int n = S.length();
    int m = P.length();

    if (m == 0 || m > n) return result;

    int T[256];
    buildShiftTable(P, T);

    int i = m - 1;


    while (i < n) {
        int j = m - 1;
        int k = i;

        while (j >= 0 && S[k] == P[j]) {
            j--;
            k--;
        }

        if (j < 0) {          
            result.push_back(i + 1 - m);
            i = i + T[(unsigned char)S[i]];
        }
        else {
            i = i + T[(unsigned char)S[i]];
        }
    }

    return result;
}

// Задание : Функция получения индексов вхождений в заданном диапазоне
std::vector<int> findInRange(const std::string& S, const std::string& P, int start, int end) {
    std::vector<int> result;
    int n = S.length();
    int m = P.length();

    if (start < 0) start = 0;
    if (end >= n) end = n - 1;
    if (m == 0 || start > end || (end - start + 1) < m) return result;

    int T[256];
    buildShiftTable(P, T);

    int i = start + m - 1;

    while (i <= end) {
        int j = m - 1;
        int k = i;

        while (j >= 0 && S[k] == P[j]) {
            j--;
            k--;
        }

        if (j < 0) {
            result.push_back(i + 1 - m);
            i = i + T[(unsigned char)S[i]];
        }
        else {
            i = i + T[(unsigned char)S[i]];
        }
    }

    return result;
}

int main() {
    setlocale(LC_ALL, "Russian");

    std::string text = "std::move_iterator is an iterator adaptor which behaves exactly like the underlying iterator";
    std::string pattern = "tor";

    std::cout << "=== ТЕСТИРОВАНИЕ АЛГОРИТМА БОЙЕРА-МУРА-ХОРСПУЛА ===\n\n";

    int firstIdx = findFirst(text, pattern);
    std::cout << "Первое вхождение подстроки \"tor\": индекс " << firstIdx << "\n\n";

    std::vector<int> res1 = findInRange(text, pattern, 0, 91);
    std::cout << "Поиск во всем тексте (0, 91), ответ: [";
    for (size_t i = 0; i < res1.size(); i++) {
        std::cout << res1[i] << (i + 1 < res1.size() ? ", " : "");
    }
    std::cout << "]\nСверяем с заданием: [15, 30, 38, 89]\n\n";

    std::vector<int> res2 = findInRange(text, pattern, 17, 91);
    std::cout << "Поиск в диапазоне (17, 91), ответ: [";
    for (size_t i = 0; i < res2.size(); i++) {
        std::cout << res2[i] << (i + 1 < res2.size() ? ", " : "");
    }
    std::cout << "]\nСверяем с заданием: [30, 38, 89]\n\n";

    std::vector<int> res3 = findInRange(text, pattern, 28, 36);
    std::cout << "Поиск в диапазоне (28, 36), ответ: [";
    for (size_t i = 0; i < res3.size(); i++) {
        std::cout << res3[i] << (i + 1 < res3.size() ? ", " : "");
    }
    std::cout << "]\nСверяем с заданием: [30]\n";

    return 0;
}