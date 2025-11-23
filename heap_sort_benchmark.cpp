#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

// Maintains heap property for subtree rooted at index i
void heapify(vector<int>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;

    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

// Heapsort algorithm for an integer array
void heapSort(vector<int>& arr) {
    int n = arr.size();
    // Build max heap
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }
    // Extract elements from heap one by one
    for (int i = n - 1; i >= 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

// Generate random integer array
vector<int> generateRandom(int n) {
    vector<int> arr(n);
    for (int &x : arr) x = rand();
    return arr;
}

// Generate reverse sorted integer array
vector<int> generateReverseSorted(int n) {
    vector<int> arr(n);
    for(int i = 0; i < n; ++i) arr[i] = n - i;
    return arr;
}

// Generate sorted integer array
vector<int> generateSorted(int n) {
    vector<int> arr(n);
    for(int i = 0; i < n; ++i) arr[i] = i + 1;
    return arr;
}

// Measure time for heapsort
double timeHeapSort(vector<int> arr) {
    auto start = chrono::high_resolution_clock::now();
    heapSort(arr);
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> diff = end - start;
    return diff.count();
}

int main() {
    srand(time(nullptr));
    vector<int> sizes = {1000, 5000, 10000, 20000, 50000};
    ofstream fout("heap_sort_times.csv");
    fout << "size,random,reverse_sorted,sorted\n";

    for (int n : sizes) {
        auto arr1 = generateRandom(n);
        auto arr2 = generateReverseSorted(n);
        auto arr3 = generateSorted(n);

        double t1 = timeHeapSort(arr1);
        double t2 = timeHeapSort(arr2);
        double t3 = timeHeapSort(arr3);

        fout << n << "," << t1 << "," << t2 << "," << t3 << "\n";
        cout << "Size " << n << ": " << t1 << " ms (random), "
             << t2 << " ms (reverse sorted), " << t3 << " ms (sorted)\n";
    }
    fout.close();
    return 0;
}
