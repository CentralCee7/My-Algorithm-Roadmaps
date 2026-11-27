#include <iostream>             // enables cin, cout, endl
#include <algorithm>            // enables stable_sort
using namespace std;            // omit std:: prefix

struct Activity {               // stores one activity
    char name;                  // activity label
    int start, finish;          // start and finish times
};                              // end of struct

bool byFinish(const Activity &a, const Activity &b) { // sort rule
    return a.finish < b.finish; // earliest finish first
}                               // end of comparator

int main() {                    // program entry point
    int n;                      // number of activities
    cin >> n;                   // read n

    Activity act[100];          // array of activities
    bool used[100];             // tracks if activity i is scheduled
    for (int i = 0; i < n; i++) { // read input and reset flags
        cin >> act[i].name >> act[i].start >> act[i].finish; // input
        used[i] = false;        // not yet assigned to any room
    }                           // end of input loop

    stable_sort(act, act + n, byFinish); // sort once by finish time
    int done = 0;               // number of activities scheduled so far
    int rooms = 0;              // total rooms opened so far

    while (done < n) {          // repeat until all activities fit
        rooms++;                // open a new room
        int lastFinish = -1;    // no activity in this room yet
        cout << "Room " << rooms << ":"; // print room header

        for (int i = 0; i < n; i++) { // greedy pass for this room
            if (!used[i] && act[i].start >= lastFinish) { // fits?
                used[i] = true;       // mark as scheduled
                done++;               // one more activity done
                lastFinish = act[i].finish; // update room end time
                cout << " " << act[i].name; // print activity name
            }                   // end of if
        }                       // end of greedy pass
        cout << endl;           // end line for this room
    }                           // end of while loop

    cout << "Total rooms required = " << rooms << endl; // final count
    return 0;                   // end program
}                               // end of main