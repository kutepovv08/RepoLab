#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <string>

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
    vector<int> sizes = { 10000, 100000, 1000000 };
    vector<string> ranges = { "10", "1000", "100000" };

    ofstream report("bitwise_sorting_report.txt");
    if (!report.is_open()) return 1;

    report << "ÎÒ×ÅÒ ÏÎ ËÀÁÎÐÀÒÎÐÍÎÉ ÐÀÁÎÒÅ ¹6 (ÏÎÁÈÒÎÂÀß ÑÎÐÒÈÐÎÂÊÀ)\n\n";
    cout << "×òåíèå ôàéëîâ èç ËÐ3 è çàïóñê ïîáèòîâîé ñîðòèðîâêè..." << endl;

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
                if (!test_array.empty()) {
                    bitwiseSort(test_array, 0, test_array.size() - 1, 31);
                }
                auto end = chrono::high_resolution_clock::now();

                chrono::duration<double, milli> duration = end - start;
                total_time += duration.count();

                if (!isSorted(test_array)) {
                    all_ok = false;
                }
            }

            double avg_time = total_time / 3.0;
            report << " Ïîáèòîâàÿ ñîðòèðîâêà | Âðåìÿ (ñð. èç 3): " << avg_time << " ìñ | Ñòàòóñ: " << (all_ok ? "ÓÑÏÅØÍÎ" : "ÎØÈÁÊÀ") << "\n\n";
        }
    }

    report.close();
    cout << "Ãîòîâî! Îò÷åò 'bitwise_sorting_report.txt' óñïåøíî ñîçäàí." << endl;
    return 0;
}
