#include <iostream>             // enables cin, cout, endl
#include <climits>              // enables INT_MIN
#include <vector>               // enables dynamic vector arrays
using namespace std;            // omit std:: prefix

struct Result {                 // stores best range and sum
    int low, high, sum;         // start index, end index, profit sum
};                              // end of struct

Result maxCrossing(const vector<int>& A, int low, int mid, int high) { // crosses mid
    int leftSum = INT_MIN, sum = 0, maxLeft = mid; // left init
    for (int i = mid; i >= low; i--) { // scan left from mid
        sum += A[i];            // accumulate left sum
        if (sum > leftSum) { leftSum = sum; maxLeft = i; } // update best
    }                           // end of left loop

    int rightSum = INT_MIN, maxRight = mid + 1; // right init
    sum = 0;                    // reset running sum
    for (int j = mid + 1; j <= high; j++) { // scan right from mid+1
        sum += A[j];            // accumulate right sum
        if (sum > rightSum) { rightSum = sum; maxRight = j; } // update best
    }                           // end of right loop
    return {maxLeft, maxRight, leftSum + rightSum}; // return crossing
}                               // end of maxCrossing

Result maxSubarray(const vector<int>& A, int low, int high) { // D&C max subarray
    if (low == high) return {low, high, A[low]}; // base: 1 element
    int mid = low + (high - low) / 2; // midpoint index
    Result L = maxSubarray(A, low, mid);       // best in left half
    Result R = maxSubarray(A, mid + 1, high);  // best in right half
    Result C = maxCrossing(A, low, mid, high); // best crossing mid
    if (L.sum >= R.sum && L.sum >= C.sum) return L; // pick L
    if (R.sum >= L.sum && R.sum >= C.sum) return R; // pick R
    return C;                   // pick C
}                               // end of maxSubarray

int main() {                    // program entry point
    int n;                      // number of days
    cin >> n;                   // read n

    vector<int> A(n);           // array of daily net profits/losses
    for (int i = 0; i < n; i++) cin >> A[i]; // read daily profits/losses

    Result best = maxSubarray(A, 0, n - 1); // solve on A[0..n-1]

    cout << "Max profit = " << best.sum << endl; // print maximum sum
    cout << "Period: A[" << best.low << ".." << best.high << "] ="; // print index range
    for (int i = best.low; i <= best.high; i++) { // loop over best subarray
        cout << " " << A[i];    // print each element in the period
    }                           // end of print loop
    cout << endl;               // newline

    return 0;                   // successful program termination
}                               // end of main