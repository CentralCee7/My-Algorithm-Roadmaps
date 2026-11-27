#include <iostream>             // enables cin, cout, endl
#include <utility>              // enables swap(a, b)
using namespace std;            // omit std:: prefix

int partition(int A[], int p, int r) { // descending Lomuto partition
    int pivot = A[r];           // pick last element as pivot
    int i = p - 1;              // end of ">= pivot" left zone

    for (int j = p; j < r; j++) { // scan elements before pivot
        if (A[j] >= pivot) {    // ">=" puts larger scores on left
            i++;                // grow left zone
            swap(A[i], A[j]);   // move larger score to left zone
        }                       // end of if
    }                           // end of loop
    swap(A[i + 1], A[r]);       // place pivot after larger scores
    return i + 1;               // return pivot's final index
}                               // end of partition

void quickSort(int A[], int p, int r) { // recursive Quick Sort
    if (p < r) {                // 2 or more elements to sort
        int q = partition(A, p, r); // partition around pivot
        quickSort(A, p, q - 1);     // sort left (larger) half
        quickSort(A, q + 1, r);     // sort right (smaller) half
    }                           // end of base check
}                               // end of quickSort

int main() {                    // program entry point
    int n, k;                   // total scores and top-k count
    cin >> n >> k;              // read n and k

    int A[100];                 // array of student scores
    for (int i = 0; i < n; i++) { // read scores
        cin >> A[i];            // input score
    }                           // end of input loop

    quickSort(A, 0, n - 1);     // sort scores descending

    cout << "Sorted scores: ";  // label for full list
    for (int i = 0; i < n; i++) cout << A[i] << " "; // print all
    cout << endl;               // newline

    cout << "Top " << k << " scores: "; // label for top k
    for (int i = 0; i < k; i++) cout << A[i] << " "; // print first k
    cout << endl;               // newline
    return 0;                   // end program
}                               // end of main