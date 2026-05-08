#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <iomanip>
#include <functional>
#include <windows.h>

using namespace std;

void bubble_sort(vector<int>& arr) {
    size_t n = arr.size();
    for (size_t i = 0; i < n; ++i) {
        bool swapped = false;
        for (size_t j = 0; j < n - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void quicksort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = low - 1;
        for (int j = low; j < high; ++j) {
            if (arr[j] <= pivot) {
                ++i;
                swap(arr[i], arr[j]);
            }
        }
        swap(arr[i + 1], arr[high]);
        int pi = i + 1;
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

void quicksort_wrapper(vector<int>& arr) {
    if (!arr.empty()) quicksort(arr, 0, arr.size() - 1);
}

vector<int> merge_sort(const vector<int>& arr) {
    if (arr.size() <= 1) return arr;
    size_t mid = arr.size() / 2;
    vector<int> left(arr.begin(), arr.begin() + mid);
    vector<int> right(arr.begin() + mid, arr.end());
    left = merge_sort(left);
    right = merge_sort(right);
    vector<int> result;
    size_t i = 0, j = 0;
    while (i < left.size() && j < right.size()) {
        if (left[i] <= right[j]) result.push_back(left[i++]);
        else result.push_back(right[j++]);
    }
    while (i < left.size()) result.push_back(left[i++]);
    while (j < right.size()) result.push_back(right[j++]);
    return result;
}

vector<int> merge_sort_wrapper(vector<int> arr) {
    return merge_sort(arr);
}

void builtin_sort(vector<int>& arr) {
    sort(arr.begin(), arr.end());
}

int linear_search(const vector<int>& arr, int target) {
    for (size_t i = 0; i < arr.size(); ++i)
        if (arr[i] == target) return i;
    return -1;
}
int binary_search_custom(const vector<int>& arr, int target) {
    int left = 0, right = arr.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

vector<int> generate_array(size_t size) {
    vector<int> arr(size);
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 1000000);
    for (size_t i = 0; i < size; ++i) arr[i] = dis(gen);
    return arr;
}
double benchmark_sorting(function<void(vector<int>&)> sort_func, size_t size, int reps = 3) {
    double total = 0;
    for (int r = 0; r < reps; ++r) {
        auto arr = generate_array(size);
        auto start = chrono::high_resolution_clock::now();
        sort_func(arr);
        auto end = chrono::high_resolution_clock::now();
        total += chrono::duration<double, milli>(end - start).count();
    }
    return total / reps;
}
double benchmark_sorting_copy(function<vector<int>(vector<int>)> sort_func, size_t size, int reps = 3) {
    double total = 0;
    for (int r = 0; r < reps; ++r) {
        auto arr = generate_array(size);
        auto start = chrono::high_resolution_clock::now();
        sort_func(arr);
        auto end = chrono::high_resolution_clock::now();
        total += chrono::duration<double, milli>(end - start).count();
    }
    return total / reps;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    cout << fixed << setprecision(2);
    vector<size_t> sizes = { 1000, 5000, 10000, 50000, 100000 };

    cout << "======================================================================" << endl;
    cout << "РЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ C++ (время в миллисекундах)" << endl;
    cout << "======================================================================" << endl;
    cout << endl;
    cout << "--- АЛГОРИТМЫ СОРТИРОВКИ ---" << endl << endl;

    cout << left << setw(22) << "Алгоритм" << "| ";
    for (auto s : sizes) cout << right << setw(10) << s << " | ";
    cout << endl;
    cout << string(90, '-') << endl;

    cout << left << setw(22) << "Пузырьковая" << "| ";
    for (auto s : sizes) {
        double t = benchmark_sorting(bubble_sort, s, 2);
        cout << right << setw(10) << t << " | ";
    }
    cout << endl;

    cout << left << setw(22) << "Быстрая" << "| ";
    for (auto s : sizes) {
        double t = benchmark_sorting(quicksort_wrapper, s, 3);
        cout << right << setw(10) << t << " | ";
    }
    cout << endl;

    cout << left << setw(22) << "Слиянием" << "| ";
    for (auto s : sizes) {
        double t = benchmark_sorting_copy(merge_sort_wrapper, s, 3);
        cout << right << setw(10) << t << " | ";
    }
    cout << endl;

    cout << left << setw(22) << "std::sort" << "| ";
    for (auto s : sizes) {
        double t = benchmark_sorting(builtin_sort, s, 3);
        cout << right << setw(10) << t << " | ";
    }
    cout << endl;

    cout << endl << "--- АЛГОРИТМЫ ПОИСКА (на массиве 100000 элементов) ---" << endl << endl;

    auto arr = generate_array(100000);
    auto sorted_arr = arr;
    sort(sorted_arr.begin(), sorted_arr.end());

    double linear_total = 0;
    for (int i = 0; i < 100; ++i) {
        auto start = chrono::high_resolution_clock::now();
        linear_search(arr, -1);
        auto end = chrono::high_resolution_clock::now();
        linear_total += chrono::duration<double, milli>(end - start).count();
    }
    cout << "Линейный поиск (худший случай): " << linear_total / 100 << " мс" << endl;

    double binary_total = 0;
    for (int i = 0; i < 1000; ++i) {
        int target = sorted_arr[rand() % sorted_arr.size()];
        auto start = chrono::high_resolution_clock::now();
        binary_search_custom(sorted_arr, target);
        auto end = chrono::high_resolution_clock::now();
        binary_total += chrono::duration<double, milli>(end - start).count();
    }
    cout << "Бинарный поиск:                 " << binary_total / 1000 << " мс" << endl;

    cout << endl << "======================================================================" << endl;
    cout << "ГОТОВО" << endl;

    system("pause");
    return 0;
}