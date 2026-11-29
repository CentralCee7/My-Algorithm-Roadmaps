#include <iostream>
#include <vector>
#include <cmath>     // For abs()
#include <algorithm> // For swap()

using namespace std;

// Partition function modified to compare distance from target T
int partition(vector<int>& arr, int low, int high, int T) {
    int pivot = arr[high];          // Pick the last element as the pivot
    int pivotDist = abs(pivot - T); // Pivot's distance from target T
    int i = low - 1;                // Boundary for elements closer to T than pivot

    // Scan through the subarray from low to high - 1
    for (int j = low; j < high; j++) {
        // Core modification: compare |arr[j] - T| instead of arr[j]
        if (abs(arr[j] - T) < pivotDist) {
            i++;
            swap(arr[i], arr[j]);   // Move closer reading to the left side
        }
    }

    // Place the pivot right after all elements closer to T
    swap(arr[i + 1], arr[high]);
    return i + 1;                   // Return the pivot's final index
}

// Standard recursive Quick Sort passing T down to partition
void quickSort(vector<int>& arr, int low, int high, int T) {
    if (low < high) {
        int pi = partition(arr, low, high, T); // Partition around pivot

        quickSort(arr, low, pi - 1, T);        // Sort left half (closer to T)
        quickSort(arr, pi + 1, high, T);       // Sort right half (farther from T)
    }
}

int main() {
    int n, T;

    // Step 1: Read number of readings (n) and target temperature (T)
    cin >> n >> T;

    vector<int> readings(n);

    // Step 2: Read all n temperature readings
    for (int i = 0; i < n; i++) {
        cin >> readings[i];
    }

    // Step 3: Sort readings by distance |x - T| using modified Quick Sort
    quickSort(readings, 0, n - 1, T);

    // Step 4: Print output in the exact required format (no trailing space)
    cout << "Closest first:";
    for (int i = 0; i < n; i++) {
        cout << " " << readings[i];
    }
    cout << "\n";

    return 0;
}
