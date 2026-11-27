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
    int leftSum = INT_MIN, sum = 0, maxLeft = mid;
    for (int i = mid; i >= low; i--) {
        sum += A[i];
        if (sum > leftSum) {
            leftSum = sum;
            maxLeft = i;
        }
    }

    int rightSum = INT_MIN, maxRight = mid + 1;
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

    int price[100], diff[100];
    for (int i = 0; i < n; i++) {
        cin >> price[i];
    }

    for (int i = 0; i < n - 1; i++) {
        diff[i] = price[i + 1] - price[i];
    }

    Result best = maxSubarray(diff, 0, n - 2);

    if (best.sum <= 0) {
        cout << "No profitable trade possible" << endl;
    } else {
        int buyDay = best.low;
        int sellDay = best.high + 1;
        cout << "Buy on day " << buyDay << " (price " << price[buyDay] << ")" << endl;
        cout << "Sell on day " << sellDay << " (price " << price[sellDay] << ")" << endl;
        cout << "Maximum profit = " << best.sum << endl;
    }

    return 0;
}