#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <string>

using namespace std;
// ñîðò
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
    vector<int> sizes = { 10000, 100000, 1000000 };
    vector<string> ranges = { "10", "1000", "100000" };

    ofstream report("heap_sorting_report.txt");
    if (!report.is_open()) return 1;

    report << "ÎÒ×ÅÒ ÏÎ ËÀÁÎÐÀÒÎÐÍÎÉ ÐÀÁÎÒÅ ¹4 (ÏÈÐÀÌÈÄÀËÜÍÀß ÑÎÐÒÈÐÎÂÊÀ)\n\n";
    int file_counter = 1;

    for (int size : sizes) {
        for (const string& range : ranges) {
            string filename = "array_" + to_string(file_counter++) + "_" + to_string(size) + ".txt";
            ifstream array_file(filename);

            if (!array_file.is_open()) {
                cout << "Ôàéë íå íàéäåí: " << filename << endl;
                continue;
            }

            vector<int> base_array;
            int num;
            while (array_file >> num) {
                base_array.push_back(num);
            }
            array_file.close();

            report << "--------------------------------------------------\n";
            report << "ÒÅÑÒ ÔÀÉËÀ: " << filename << " | Ðàçìåð = " << size << "\n";
            report << "--------------------------------------------------\n";

            double total_time = 0;
            bool all_ok = true;

            for (int run = 0; run < 3; ++run) {
                vector<int> test_array = base_array;

                auto start = chrono::high_resolution_clock::now();
                heapSort(test_array);
                auto end = chrono::high_resolution_clock::now();

                chrono::duration<double, milli> duration = end - start;
                total_time += duration.count();

                if (!isSorted(test_array)) {
                    all_ok = false;
                }
            }

            double avg_time = total_time / 3.0;
            report << " Ïèðàìèäàëüíàÿ ñîðòèðîâêà | Âðåìÿ (ñð. èç 3): " << avg_time << " ìñ | Ñòàòóñ: " << (all_ok ? "ÓÑÏÅØÍÎ" : "ÎØÈÁÊÀ") << "\n\n";
        }
    }

    report.close();
    cout << "Ôàéë heap_sorting_report.txt óñïåøíî îáíîâëåí." << endl;
    return 0;
}