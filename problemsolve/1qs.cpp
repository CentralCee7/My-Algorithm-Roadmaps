#include <iostream>             // enables cin, cout, endl
#include <utility>              // enables swap(a, b)
using namespace std;            // omit std:: prefix

int partition(int A[], int p, int r) { // Lomuto partition on A[p..r]
    int pivot = A[r];           // choose last element as pivot
    int i = p - 1;              // end of "<= pivot" left zone

    for (int j = p; j < r; j++) { // scan all elements except pivot
        if (A[j] <= pivot) {    // belongs in left zone?
            i++;                // expand left zone by 1
            swap(A[i], A[j]);   // place A[j] inside left zone
        }                       // end of if
    }                           // end of scan loop
    swap(A[i + 1], A[r]);       // put pivot right after left zone
    return i + 1;               // return pivot's final index
}                               // end of partition

void quickSort(int A[], int p, int r) { // recursive Quick Sort
    if (p < r) {                // base check: at least 2 elements
        int q = partition(A, p, r); // divide: pivot lands at q
        quickSort(A, p, q - 1);     // conquer: sort left subarray
        quickSort(A, q + 1, r);     // conquer: sort right subarray
    }                           // 0 or 1 element is already sorted
}                               // end of quickSort

int main() {                    // program entry point
    int n;                      // number of elements
    cin >> n;                   // read n

    int A[100];                 // array to hold elements
    for (int i = 0; i < n; i++) { // read array
        cin >> A[i];            // input each element
    }                           // end of input loop

    quickSort(A, 0, n - 1);     // sort entire array A[0..n-1]
    cout << "Sorted array: ";   // output label
    for (int i = 0; i < n; i++) { // print sorted elements
        cout << A[i] << " ";    // print element with space
    }                           // end of print loop
    cout << endl;               // newline
    return 0;                   // end program
}                               // end of main
