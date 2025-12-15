#include <iostream>
#include <vector>
#include <ctime>

using namespace std;

long long comparisons, swaps;

/* ---------- Bubble Sort ---------- */
void bubbleSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                swaps++;
            }
        }
    }
}

/* ---------- Selection Sort ---------- */
void selectionSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (a[j] < a[minIdx])
                minIdx = j;
        }
        swap(a[i], a[minIdx]);
        swaps++;
    }
}

/* ---------- Insertion Sort ---------- */
void insertionSort(vector<int>& a) {
    int n = a.size();
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            comparisons++;
            a[j + 1] = a[j];
            swaps++;
            j--;
        }
        a[j + 1] = key;
    }
}

vector<int> generateArray(int n) {
    vector<int> a(n);
    for (int i = 0; i < n; i++)
        a[i] = rand() % 1000;
    return a;
}

void testSort(string name, void (*sortFunc)(vector<int>&), vector<int> a) {
    comparisons = swaps = 0;
    clock_t start = clock();

    sortFunc(a);

    clock_t end = clock();
    double time = double(end - start) / CLOCKS_PER_SEC;

    cout << name
        << " | Porivnian: " << comparisons
        << " | Perestanovok: " << swaps
        << " | Chas: " << time << " s\n";
}

int main() {
    srand(time(0));

    int sizes[3] = { 20, 100, 1000 };

    for (int n : sizes) {
        cout << "\n=== Rozmir masyvu n = " << n << " ===\n";
        vector<int> arr = generateArray(n);

        testSort("Bubble Sort", bubbleSort, arr);
        testSort("Selection Sort", selectionSort, arr);
        testSort("Insertion Sort", insertionSort, arr);
    }

    return 0;
}
