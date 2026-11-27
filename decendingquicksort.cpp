// sample input
//6 3
//12 45 7 30 18 25
// sample output
//Sorted scores: 45 30 25 18 12 7
//Top 3 scores: 45 30 25
#include <iostream>
#include <utility>
using namespace std;

int partition(int A[], int p, int r) {
    int pivot = A[r];
    int i = p - 1;

    for (int j = p; j < r; j++) {
        if (A[j] >= pivot) {
            i++;
            swap(A[i], A[j]);
        }
    }
    swap(A[i + 1], A[r]);
    return i + 1;
}

void quickSort(int A[], int p, int r) {
    if (p < r) {
        int q = partition(A, p, r);
        quickSort(A, p, q - 1);
        quickSort(A, q + 1, r);
    }
}

int main() {
    int n, k;
    cin >> n >> k;

    int A[100];
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }

    quickSort(A, 0, n - 1);

    cout << "Sorted scores: ";
    for (int i = 0; i < n; i++) {
        cout << A[i] << " ";
    }
    cout << endl;

    cout << "Top " << k << " scores: ";
    for (int i = 0; i < k; i++) {
        cout << A[i] << " ";
    }
    cout << endl;

    return 0;
}