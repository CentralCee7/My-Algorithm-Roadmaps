#include <iostream>             // enables cin, cout, endl
#include <algorithm>            // enables stable_sort
using namespace std;            // omit std:: prefix

struct Activity {               // stores one seminar
    char name;                  // single-letter label (A, B, ...)
    int start, finish;          // start and finish times
};                              // end of struct

bool byFinish(const Activity &a, const Activity &b) { // sort rule
    return a.finish < b.finish; // earliest finish time comes first
}                               // end of comparator

int activitySelection(Activity act[], int n) { // greedy selector
    stable_sort(act, act + n, byFinish); // sort by earliest finish
    int count = 1;              // first activity is always picked
    int last = 0;               // index of last selected activity
    cout << "Selected: " << act[0].name; // print first activity

    for (int i = 1; i < n; i++) { // check remaining activities
        if (act[i].start >= act[last].finish) { // no overlap?
            count++;            // increment selected count
            last = i;           // update last selected index
            cout << " " << act[i].name; // print selected name
        }                       // skip if overlapping
    }                           // end of loop
    cout << endl;               // finish the line
    return count;               // return maximum count
}                               // end of activitySelection

int main() {                    // program entry point
    int n;                      // number of seminars
    cin >> n;                   // read n

    Activity act[100];          // array for up to 100 activities
    for (int i = 0; i < n; i++) { // read each seminar
        cin >> act[i].name >> act[i].start >> act[i].finish; // input
    }                           // end of input loop

    int total = activitySelection(act, n); // run greedy algorithm
    cout << "Maximum number of activities = " << total << endl; // print
    return 0;                   // end program
}                               // end of main