#include <iostream>
#include <vector>
#include <climits>
using namespace std;

struct Subarray {
    int left;
    int right;
    int sum;
};

Subarray minCrossingSubarray(const vector<int>& A, int low, int mid, int high) {
    int leftSum = INT_MAX;
    int sum = 0;
    int minLeft = mid;
    for (int i = mid; i >= low; i--) {
        sum += A[i];
        if (sum < leftSum) {
            leftSum = sum;
            minLeft = i;
        }
    }

    int rightSum = INT_MAX;
    sum = 0;
    int minRight = mid + 1;
    for (int j = mid + 1; j <= high; j++) {
        sum += A[j];
        if (sum < rightSum) {
            rightSum = sum;
            minRight = j;
        }
    }

    return {minLeft, minRight, leftSum + rightSum};
}

Subarray minSubarray(const vector<int>& A, int low, int high) {
    if (low == high) {
        return {low, high, A[low]};
    }

    int mid = low + (high - low) / 2;
    Subarray leftRes = minSubarray(A, low, mid);
    Subarray rightRes = minSubarray(A, mid + 1, high);
    Subarray crossRes = minCrossingSubarray(A, low, mid, high);

    if (leftRes.sum <= rightRes.sum && leftRes.sum <= crossRes.sum) {
        return leftRes;
    } else if (rightRes.sum <= leftRes.sum && rightRes.sum <= crossRes.sum) {
        return rightRes;
    } else {
        return crossRes;
    }
}

int main() {
    int n;
    cin >> n;

    vector<int> A(n);
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }

    Subarray worst = minSubarray(A, 0, n - 1);

    cout << "Worst streak sum = " << worst.sum << "\n";
    cout << "Period: A[" << worst.left << ".." << worst.right << "] =";
    for (int i = worst.left; i <= worst.right; i++) {
        cout << " " << A[i];
    }
    cout << "\n";

    return 0;
}