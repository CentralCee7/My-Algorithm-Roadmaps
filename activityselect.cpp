#include <iostream>
#include <algorithm>   // stable_sort
using namespace std;

struct Activity {
    char name;         // A, B, C, ...
    int start, finish; // the activity runs from start to finish
};

// Sorting rule: the activity that finishes EARLIER comes first
bool byFinish(const Activity &a, const Activity &b) {
    return a.finish < b.finish;
}

// Greedy: always pick the activity that finishes first and
// does not overlap with the last activity we picked.
int activitySelection(Activity act[], int n) {
    stable_sort(act, act + n, byFinish);       // GREEDY CHOICE: earliest finish first
    int count = 1;                             // the first one is always selected
    int last = 0;                              // index of the last selected activity
    cout << "Selected: " << act[0].name;
    for (int i = 1; i < n; i++) {              // look at the rest, one by one
        if (act[i].start >= act[last].finish) {  // starts after the last one ends?
            count++;                           // yes: no overlap, select it
            last = i;                          // it becomes the last selected
            cout << " " << act[i].name;
        }                                      // no: it overlaps, skip it
    }
    cout << endl;
    return count;
}

int main() {
    Activity act[] = {{'A', 5, 9}, {'B', 1, 4}, {'C', 3, 5}, {'D', 0, 6}, {'E', 5, 7}, {'F', 8, 12},
                      {'G', 6, 10}, {'H', 8, 11}, {'I', 2, 14}, {'J', 12, 16}, {'K', 3, 9}};
    int n = 11;
    int total = activitySelection(act, n);
    cout << "Maximum number of activities = " << total << endl;
    return 0;
}
