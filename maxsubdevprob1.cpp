//Sample Input
//6
//-3 4 -1 5 -6 2
//Sample Output
//Max profit = 8
//Period: A[1..3] = 4 -1 5
#include <iostream>
#include <climits>
using namespace std;

struct Result {
    int low, high, sum;
};

Result maxCrossing(int A[], int low, int mid, int high) {
    int leftSum = INT_MIN;
    int sum = 0;
    int maxLeft = mid;
    for (int i = mid; i >= low; i--) {
        sum += A[i];
        if (sum > leftSum) {
            leftSum = sum;
            maxLeft = i;
        }
    }

    int rightSum = INT_MIN;
    int maxRight = mid + 1;
    sum = 0;
    for (int j = mid + 1; j <= high; j++) {
        sum += A[j];
        if (sum > rightSum) {
            rightSum = sum;
            maxRight = j;
        }
    }

    return {maxLeft, maxRight, leftSum + rightSum};
}

Result maxSubarray(int A[], int low, int high) {
    if (low == high) {
        return {low, high, A[low]};
    }

    int mid = (low + high) / 2;
    Result L = maxSubarray(A, low, mid);
    Result R = maxSubarray(A, mid + 1, high);
    Result C = maxCrossing(A, low, mid, high);

    if (L.sum >= R.sum && L.sum >= C.sum) return L;
    if (R.sum >= L.sum && R.sum >= C.sum) return R;
    return C;
}

int main() {
    int n;
    cin >> n;

    int A[100];
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }

    Result best = maxSubarray(A, 0, n - 1);
    cout << "Max profit = " << best.sum << endl;
    cout << "Period: A[" << best.low << ".." << best.high << "] = ";
    for (int k = best.low; k <= best.high; k++) {
        cout << A[k] << " ";
    }
    cout << endl;

    return 0;
}
