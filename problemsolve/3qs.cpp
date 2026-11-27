#include <iostream>             // enables cin, cout, endl
#include <utility>              // enables swap(a, b)
using namespace std;            // omit std:: prefix

int partition(int A[], int p, int r) { // standard Lomuto partition
    int pivot = A[r];           // choose last element as pivot
    int i = p - 1;              // end of "<= pivot" zone

    for (int j = p; j < r; j++) { // scan A[p..r-1]
        if (A[j] <= pivot) {    // element belongs on left
            i++;                // grow left zone
            swap(A[i], A[j]);   // swap into left zone
        }                       // end of if
    }                           // end of loop
    swap(A[i + 1], A[r]);       // move pivot to final index
    return i + 1;               // return pivot index q
}                               // end of partition

int quickSelect(int A[], int p, int r, int target) { // finds A[target]
    if (p == r) return A[p];    // base case: only one element left

    int q = partition(A, p, r); // pivot lands at its true sorted index
    if (q == target) {          // pivot IS the k-th smallest!
        return A[q];            // return it immediately
    } else if (target < q) {    // target lies in the left half
        return quickSelect(A, p, q - 1, target); // search left only
    } else {                    // target lies in the right half
        return quickSelect(A, q + 1, r, target); // search right only
    }                           // end of if-else
}                               // end of quickSelect

int main() {                    // program entry point
    int n, k;                   // array size and rank k (1-based)
    cin >> n >> k;              // read n and k

    int A[100];                 // array of integers
    for (int i = 0; i < n; i++) { // read elements
        cin >> A[i];            // input each element
    }                           // end of input loop

    int ans = quickSelect(A, 0, n - 1, k - 1); // k-1 converts to 0-based
    cout << "K-th smallest element = " << ans << endl; // print result
    return 0;                   // end program
}                               // end of main
