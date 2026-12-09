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
    }
    return true; 
}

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
    random_device rd;
    mt19937 gen(rd());

    vector<int> sizes = { 10000, 100000, 1000000 };
    vector<pair<int, int>> ranges = { {-10, 10}, {-1000, 1000}, {-100000, 100000} };

    cout << "=== МЕНЮ ТЕСТИРОВАНИЯ АЛГОРИТМА ШЕЛЛА ===" << endl;
    cout << "1 - Сгенерировать НОВЫЕ случайные массивы и запустить тесты" << endl;
    cout << "2 - Запустить тесты ЗАНОВО на существующих файлах массивов" << endl;
    cout << "Выберите действие (1 или 2): ";
    int choice;
    cin >> choice;

    if (choice != 1 && choice != 2) {
        cout << "Неверный выбор. Программа завершена." << endl;
        return 1;
    }

    ofstream report("sorting_report.txt");
    if (choice == 1) {
        report << "ОТЧЕТ ПО ЛАБОРАТОРНОЙ РАБОТЕ №3 (НОВЫЕ СЛУЧАЙНЫЕ МАССИВЫ)\n\n";
        cout << "\nЗапущена генерация новых массивов и проведение тестов..." << endl;
    }
    else {
        report << "ОТЧЕТ ПО ЛАБОРАТОРНОЙ РАБОТЕ №3 (ПОВТОРНЫЙ ТЕСТ НА СТАРЫХ ФАЙЛАХ)\n\n";
        cout << "\nЗапущено чтение старых файлов и повторное тестирование..." << endl;
    }

    int file_counter = 1;

    for (int size : sizes) {
        for (auto r : ranges) {
            int min_val = r.first;
            int max_val = r.second;

            vector<int> base_array(size);
            string filename = "array_" + to_string(file_counter++) + "_" + to_string(size) + ".txt";

            if (choice == 1) {
                uniform_int_distribution<int> dist(min_val, max_val);
                for (int i = 0; i < size; ++i) {
                    base_array[i] = dist(gen);
                }

                ofstream array_file(filename);
                for (int num : base_array) {
                    array_file << num << "\n";
                }
                array_file.close();
            }
            else {
              
                ifstream array_file(filename);
                if (!array_file.is_open()) {
                    cout << "Ошибка: файл " << filename << " не найден для повторного теста! Проверьте папку." << endl;
                    report << "Файл " << filename << " не найден.\n\n";
                    continue;
                }
                int num;
                base_array.clear();
                while (array_file >> num) {
                    base_array.push_back(num);
                }
                array_file.close();
            }

            report << "--------------------------------------------------\n";
            report << "ТЕСТ ФАЙЛА: " << filename << " | Размер = " << size << ", Диапазон = [" << min_val << "; " << max_val << "]\n";
            report << "--------------------------------------------------\n";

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
    cout << "Готово! Результаты записаны в файл 'sorting_report.txt'." << endl;
    return 0;
}
