#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <fstream>
#include <string>
#include <cmath>

using namespace std;

bool isSorted(const vector<int>& a) {
    for (size_t i = 1; i < a.size(); ++i) {
        if (a[i] < a[i - 1]) {
            return false;
        }
        return true;
    }
}
    void shellSort(vector<int>&a, const vector<int>&h) {
        int n = a.size();
        int t = h.size() - 1;

        for (int i = 0; i <= t; ++i) {
            int s = h[i];
            for (int b = 0; b < s; ++b) {

                // Прямая вставка внутри подпоследовательности 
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

    vector<int> getShellGaps(int n) {
        vector<int> h;
        for (int step = n / 2; step > 0; step /= 2) {
            h.push_back(step);
        }
        if (h.empty() || h.back() != 1) h.push_back(1);
        return h;
    }

    vector<int> getKnuthGaps(int n) {
        vector<int> h;
        int step = 1;
        while (step < n) {
            h.push_back(step);
            step = 3 * step + 1;
        }
        vector<int> reversed_h;
        for (int i = h.size() - 1; i >= 0; --i) {
            reversed_h.push_back(h[i]);
        }
        return reversed_h;
    }

    vector<int> getSedgewickGaps(int n) {
        vector<int> h;
        int j = 0;
        while (true) {
            int step;
            if (j % 2 == 0) {
                step = 9 * pow(2, j) - 9 * pow(2, j / 2) + 1;
            }
            else {
                step = 8 * pow(2, j) - 6 * pow(2, (j + 1) / 2) + 1;
            }
            if (step >= n) break;
            h.push_back(step);
            j++;
        }
        vector<int> reversed_h;
        for (int i = h.size() - 1; i >= 0; --i) {
            reversed_h.push_back(h[i]);
        }
        if (reversed_h.empty() || reversed_h.back() != 1) reversed_h.push_back(1);
        return reversed_h;
    }

    int main() {
        // (ГСПЧ)
        mt19937 gen(1337);

        vector<int> sizes = { 10000, 100000, 1000000 };
        vector<pair<int, int>> ranges = { {-10, 10}, {-1000, 1000}, {-100000, 100000} };

        ofstream report("sorting_report.txt");
        cout << "Генерация массивов и проведение тестов..." << endl;
        report << "ОТЧЕТ ПО ЛАБОРАТОРНОЙ РАБОТЕ №3\n\n";

        int file_counter = 1;

        for (int size : sizes) {
            for (auto r : ranges) {
                int min_val = r.first;
                int max_val = r.second;

                // Генерируем случайный массив
                uniform_int_distribution<int> dist(min_val, max_val);
                vector<int> base_array(size);
                for (int i = 0; i < size; ++i) {
                    base_array[i] = dist(gen);
                }


                string filename = "array_" + to_string(file_counter++) + "_" + to_string(size) + ".txt";
                ofstream array_file(filename);
                for (int num : base_array) {
                    array_file << num << "\n";
                }
                array_file.close();

                report << "--------------------------------------------------\n";
                report << "ТЕСТ: Размер = " << size << ", Диапазон = [" << min_val << "; " << max_val << "]\n";
                report << "--------------------------------------------------\n";

                // Тестируем 3 алгоритма шагов
                for (int alg = 1; alg <= 3; ++alg) {
                    vector<int> h;
                    string alg_name;
                    if (alg == 1) { h = getShellGaps(size); alg_name = "Шелл (n/2)"; }
                    else if (alg == 2) { h = getKnuthGaps(size); alg_name = "Кнут (3h+1)"; }
                    else { h = getSedgewickGaps(size); alg_name = "Сэджвик"; }

                    double total_time = 0;
                    bool all_ok = true;


                    for (int run = 0; run < 3; ++run) {
                        vector<int> test_array = base_array;

                        auto start = chrono::high_resolution_clock::now();
                        shellSort(test_array, h);
                        auto end = chrono::high_resolution_clock::now();

                        chrono::duration<double, milli> duration = end - start;
                        total_time += duration.count();

                        if (!isSorted(test_array)) {
                            all_ok = false;
                        }
                    }

                    double avg_time = total_time / 3.0;
                    report << " Алгоритм шаг.: " << alg_name << " | Время (ср. из 3): " << avg_time << " мс | Статус сортировки: " << (all_ok ? "УСПЕШНО" : "ОШИБКА") << "\n";
                }
                report << "\n";
            }
        }

        report.close();
        cout << "Готово! Сгенерированные массивы и файл отчета 'sorting_report.txt' созданы." << endl;
        return 0;
    }
