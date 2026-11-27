#include <iostream>
#include <vector>
#include <climits>
using namespace std;

struct Subarray {
    int left;
    int right;
    long long sum;
};

Subarray maxCrossingSubarray(const vector<long long>& diff, int low, int mid, int high) {
    long long leftSum = LLONG_MIN;
    long long sum = 0;
    int maxLeft = mid;
    for (int i = mid; i >= low; i--) {
        sum += diff[i];
        if (sum > leftSum) {
            leftSum = sum;
            maxLeft = i;
        }
    }

    long long rightSum = LLONG_MIN;
    sum = 0;
    int maxRight = mid + 1;
    for (int j = mid + 1; j <= high; j++) {
        sum += diff[j];
        if (sum > rightSum) {
            rightSum = sum;
            maxRight = j;
        }
    }

    return {maxLeft, maxRight, leftSum + rightSum};
}

Subarray maxSubarray(const vector<long long>& diff, int low, int high) {
    if (low == high) {
        return {low, high, diff[low]};
    }

    int mid = low + (high - low) / 2;
    Subarray leftRes = maxSubarray(diff, low, mid);
    Subarray rightRes = maxSubarray(diff, mid + 1, high);
    Subarray crossRes = maxCrossingSubarray(diff, low, mid, high);

    if (leftRes.sum >= rightRes.sum && leftRes.sum >= crossRes.sum) {
        return leftRes;
    } else if (rightRes.sum >= leftRes.sum && rightRes.sum >= crossRes.sum) {
        return rightRes;
    } else {
        return crossRes;
    }
}

int main() {
    int n;
    cin >> n;

    vector<long long> price(n);
    for (int i = 0; i < n; i++) {
        cin >> price[i];
    }

    if (n < 2) {
        cout << "No profitable trade possible\n";
        return 0;
    }

    vector<long long> diff(n - 1);
    for (int i = 0; i < n - 1; i++) {
        diff[i] = price[i + 1] - price[i];
    }

    Subarray best = maxSubarray(diff, 0, n - 2);

    if (best.sum <= 0) {
        cout << "No profitable trade possible\n";
    } else {
        int buyDay = best.left;
        int sellDay = best.right + 1;
        cout << "Buy on day " << buyDay << " (price " << price[buyDay] << ")\n";
        cout << "Sell on day " << sellDay << " (price " << price[sellDay] << ")\n";
        cout << "Maximum profit = " << best.sum << "\n";
    }

    return 0;
}