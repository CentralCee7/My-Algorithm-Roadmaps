#include <iostream>
#include <climits>     // INT_MIN
using namespace std;

struct Result {        // one subarray A[low..high] and its sum
    int low, high, sum;
};

// Best subarray that CROSSES the middle: it must use A[mid] and A[mid+1]
Result maxCrossing(int A[], int low, int mid, int high) {
    int leftSum = INT_MIN, sum = 0, maxLeft = mid;
    for (int i = mid; i >= low; i--) {          // grow leftwards from mid
        sum += A[i];
        if (sum > leftSum) { leftSum = sum; maxLeft = i; }
    }
    int rightSum = INT_MIN, maxRight = mid + 1;
    sum = 0;
    for (int j = mid + 1; j <= high; j++) {     // grow rightwards from mid+1
        sum += A[j];
        if (sum > rightSum) { rightSum = sum; maxRight = j; }
    }
    return {maxLeft, maxRight, leftSum + rightSum};
}

Result maxSubarray(int A[], int low, int high) {
    if (low == high)                            // BASE: one element
        return {low, high, A[low]};
    int mid = (low + high) / 2;                 // DIVIDE
    Result L = maxSubarray(A, low, mid);        // CONQUER: best in left half
    Result R = maxSubarray(A, mid + 1, high);   // CONQUER: best in right half
    Result C = maxCrossing(A, low, mid, high);  // best that crosses mid
    if (L.sum >= R.sum && L.sum >= C.sum) return L;   // COMBINE: keep the best
    if (R.sum >= L.sum && R.sum >= C.sum) return R;
    return C;
}

int main() {
    int A[] = {-2, 1, -3, 4, -1, 2, 1, -5};
    int n = 8;
    Result best = maxSubarray(A, 0, n - 1);
    cout << "Max sum = " << best.sum << ", A[" << best.low << ".." << best.high << "] = ";
    for (int k = best.low; k <= best.high; k++) cout << A[k] << " ";
    cout << endl;
    return 0;
}
