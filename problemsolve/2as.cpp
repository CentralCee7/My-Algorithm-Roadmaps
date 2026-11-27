#include <iostream>             // enables cin, cout, endl
#include <algorithm>            // enables stable_sort
using namespace std;            // omit std:: prefix

struct Activity {               // stores one meeting
    char name;                  // meeting label
    int start, finish;          // start and finish hours
};                              // end of struct

bool byFinish(const Activity &a, const Activity &b) { // sort rule
    return a.finish < b.finish; // earliest finish time first
}                               // end of comparator

int activitySelection(Activity act[], int n, int gap) { // with gap
    stable_sort(act, act + n, byFinish); // sort by finish time
    int count = 1;              // always select first meeting
    int last = 0;               // index of last selected meeting
    cout << "Selected: " << act[0].name; // print first meeting

    for (int i = 1; i < n; i++) { // scan remaining meetings
        if (act[i].start >= act[last].finish + gap) { // check gap rule
            count++;            // meeting fits after cleanup break
            last = i;           // update last selected index
            cout << " " << act[i].name; // print meeting label
        }                       // skip if it overlaps cleanup break
    }                           // end of loop
    cout << endl;               // newline after names
    return count;               // return total selected
}                               // end of activitySelection

int main() {                    // program entry point
    int n, gap;                 // meeting count and cleanup gap
    cin >> n >> gap;            // read n and gap

    Activity act[100];          // array for meetings
    for (int i = 0; i < n; i++) { // read meeting details
        cin >> act[i].name >> act[i].start >> act[i].finish; // input
    }                           // end of input loop

    int total = activitySelection(act, n, gap); // run greedy scheduler
    cout << "Maximum number of meetings = " << total << endl; // print
    return 0;                   // end program
}            