#include <iostream>
#include <vector>
#include <numeric>
#include <random>
#include <climits>
#include <chrono>  
#include <iomanip> 

using namespace std;

struct TspResult {
    int totalCost;
    vector<int> path;
    double durationMs;
    long long stepsCount;
};

bool Deikstra(int P[], int n) {
    int i = n - 2;
    while (i >= 0 && P[i] >= P[i + 1]) {
        i--;
    }

    if (i < 0) return false;

    int j = n - 1;
    while (P[i] >= P[j]) {
        j--;
    }

    int temp = P[i];
    P[i] = P[j];
    P[j] = temp;

    int left = i + 1;
    int right = n - 1;
    while (left < right) {
        int t = P[left];
        P[left] = P[right];
        P[right] = t;
        left++;
        right--;
    }

    return true;
}

void generateRandomCosts(vector<vector<int>>& costMatrix, int totalCities, int minCost, int maxCost) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(minCost, maxCost);

    for (int i = 0; i < totalCities; i++) {
        for (int j = 0; j < totalCities; j++) {
            if (i == j) {
                costMatrix[i][j] = 0;
            }
            else {
                costMatrix[i][j] = dist(gen);
            }
        }
    }
}

TspResult runExactSearch(const vector<vector<int>>& costMatrix, int totalCities, int startCity, int mode) {
    auto startTime = std::chrono::high_resolution_clock::now();

    vector<int> cities;
    for (int i = 0; i < totalCities; i++) {
        if (i != startCity) {
            cities.push_back(i);
        }
    }
    int count = cities.size();

    // сорт пузырьком
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (cities[j] > cities[j + 1]) {
                int t = cities[j];
                cities[j] = cities[j + 1];
                cities[j + 1] = t;
            }
        }
    }

    TspResult result;
    result.totalCost = (mode == 0) ? INT_MAX : -1;
    result.stepsCount = 0;

    vector<int> bestSubPath(count);

    do {
        result.stepsCount++;

        int currentCost = 0;
        int lastCity = startCity;

        for (int i = 0; i < count; i++) {
            int nextCity = cities[i];
            currentCost += costMatrix[lastCity][nextCity];
            lastCity = nextCity;
        }
        currentCost += costMatrix[lastCity][startCity];

        if (mode == 0) {
            if (currentCost < result.totalCost) {
                result.totalCost = currentCost;
                for (int i = 0; i < count; i++) bestSubPath[i] = cities[i];
            }
        }
        else {
            if (currentCost > result.totalCost) {
                result.totalCost = currentCost;
                for (int i = 0; i < count; i++) bestSubPath[i] = cities[i];
            }
        }

    } while (Deikstra(cities.data(), count));

    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed = endTime - startTime;
    result.durationMs = elapsed.count();

    result.path.push_back(startCity);
    for (int i = 0; i < count; i++) {
        result.path.push_back(bestSubPath[i]);
    }
    result.path.push_back(startCity);

    return result;
}

// ЭВРИСТИЧЕСКИЙ АЛГОРИТМ (Ближайший сосед)
TspResult runHeuristicSearch(const vector<vector<int>>& costMatrix, int totalCities, int startCity) {
    auto startTime = std::chrono::high_resolution_clock::now();

    vector<bool> visited(totalCities, false);

    TspResult result;
    result.totalCost = 0;
    result.stepsCount = totalCities;
    result.path.resize(totalCities + 1);

    int current = startCity;
    result.path[0] = startCity;
    visited[startCity] = true;

    for (int step = 1; step < totalCities; step++) {
        int nearestCity = -1;
        int minEdge = INT_MAX;

        for (int i = 0; i < totalCities; i++) {
            if (!visited[i] && costMatrix[current][i] < minEdge) {
                minEdge = costMatrix[current][i];
                nearestCity = i;
            }
        }

        visited[nearestCity] = true;
        result.path[step] = nearestCity;
        result.totalCost += minEdge;
        current = nearestCity;
    }

    result.totalCost += costMatrix[current][startCity];
    result.path[totalCities] = startCity;

    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed = endTime - startTime;
    result.durationMs = elapsed.count();

    return result;
}

void executeTestRound(int totalCities, int startCity, int minVal, int maxVal, int roundId) {
    vector<vector<int>> costMatrix(totalCities, vector<int>(totalCities));

    generateRandomCosts(costMatrix, totalCities, minVal, maxVal);

    TspResult bestExact = runExactSearch(costMatrix, totalCities, startCity, 0);
    TspResult worstExact = runExactSearch(costMatrix, totalCities, startCity, 1);
    TspResult greedyResult = runHeuristicSearch(costMatrix, totalCities, startCity);

    int qualityPercent = 100;
    if (worstExact.totalCost != bestExact.totalCost) {
        qualityPercent = (100 * (worstExact.totalCost - greedyResult.totalCost)) / (worstExact.totalCost - bestExact.totalCost);
    }

    cout << "  Запуск №" << roundId
        << " | Точный Мин: " << setw(4) << bestExact.totalCost
        << " (Время: " << fixed << setprecision(4) << bestExact.durationMs << " мс)"
        << " | Точный Макс: " << setw(4) << worstExact.totalCost
        << " | Шагов перебора: " << setw(7) << bestExact.stepsCount
        << " || Эвристика: " << setw(4) << greedyResult.totalCost
        << " (Время: " << fixed << setprecision(4) << greedyResult.durationMs << " мс)"
        << " | Качество: " << setw(3) << qualityPercent << "%" << endl;
}

int main() {
    setlocale(LC_ALL, "Russian");

    int userCities;
    int startCity = 0;

    cout << "Введите количество городов для теста: ";
    cin >> userCities;

    if (userCities < 2) {
        cout << "Количество городов должно быть не меньше 2!" << endl;
        return 0;
    }

    cout << "\n=== НАЧАЛО ЭКСПЕРИМЕНТОВ ДЛЯ " << userCities << " ГОРОДОВ ===" << endl;
    for (int run = 1; run <= 4; run++) {
        executeTestRound(userCities, startCity, 10, 99, run);
    }

    return 0;
}