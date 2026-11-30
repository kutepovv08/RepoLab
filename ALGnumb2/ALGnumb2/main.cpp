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

int main() {
    setlocale(LC_ALL, "Russian");
    std::string text = "std::move_iterator is an iterator adaptor which behaves exactly like the underlying iterator";
    std::string pattern = "tor";

    int firstIdx = findFirst(text, pattern);
    std::cout << "Первое вхождение: " << firstIdx << "\n";

    std::vector<int> res = findAll(text, pattern);
    std::cout << "Все вхождения: ";
    for (int idx : res) std::cout << idx << " ";
    std::cout << "\n";
    return 0;
}
