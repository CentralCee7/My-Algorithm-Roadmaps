//sample input
//5 1
//D 6 8
//B 3 5
//E 7 9
//A 1 3
//C 4 6
//sample output
//Selected: A C E
//Maximum number of meetings = 3
#include <iostream>
#include <algorithm>
using namespace std;

struct Activity {
    char name;
    int start, finish;
};

bool byFinish(const Activity &a, const Activity &b) {
    return a.finish < b.finish;
}

int activitySelection(Activity act[], int n, int gap) {
    stable_sort(act, act + n, byFinish);

    int count = 1;
    int last = 0;
    cout << "Selected: " << act[0].name;

    for (int i = 1; i < n; i++) {
        if (act[i].start >= act[last].finish + gap) {
            count++;
            last = i;
            cout << " " << act[i].name;
        }
    }
    cout << endl;
    return count;
}

int main() {
    int n, gap;
    cin >> n >> gap;

    Activity act[100];
    for (int i = 0; i < n; i++) {
        cin >> act[i].name >> act[i].start >> act[i].finish;
    }

    int total = activitySelection(act, n, gap);
    cout << "Maximum number of meetings = " << total << endl;

    return 0;
}