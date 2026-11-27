#include <iostream>
#include <utility>     // swap
using namespace std;

// DIVIDE step of Quick Sort (Lomuto partition, pivot = last element)
// After it returns q:  A[p..q-1] <= pivot,  A[q] = pivot,  A[q+1..r] > pivot
int partition(int A[], int p, int r) {
    int pivot = A[r];                  // choose the last element as pivot
    int i = p - 1;                     // A[p..i] is the "<= pivot" zone (empty now)
    for (int j = p; j < r; j++) {      // scan every element except the pivot
        if (A[j] <= pivot) {           // A[j] belongs in the left zone
            i++;                       // grow the left zone by one cell
            swap(A[i], A[j]);          // move A[j] into it
        }
    }
    swap(A[i + 1], A[r]);              // put the pivot right after the left zone
    return i + 1;                      // pivot's final index
}

void quickSort(int A[], int p, int r) {
    if (p < r) {                       // 2 or more elements: work to do
        int q = partition(A, p, r);    // DIVIDE: pivot lands at index q
        quickSort(A, p, q - 1);        // CONQUER: sort the left part
        quickSort(A, q + 1, r);        // CONQUER: sort the right part
    }                                  // COMBINE: nothing to do, already sorted
}

int main() {
    int A[] = {8, 15, 4, 30, 25, 7, 18, 12};
    int n = 8;
    quickSort(A, 0, n - 1);
    for (int i = 0; i < n; i++) cout << A[i] << " ";
    cout << endl;
    return 0;
}