#include <iostream>             // enables cin, cout, endl
#include <algorithm>            // enables stable_sort
#include <iomanip>              // enables fixed and setprecision
using namespace std;            // lets us omit std:: prefix

struct Item {                   // custom type for one cargo item
    int id;                     // item ID number
    double value, weight;       // double avoids integer division
};                              // end of Item struct

bool byRatio(const Item &a, const Item &b) {  // sort rule
    return a.value / a.weight > b.value / b.weight; // higher ratio first
}                               // end of comparator

double fractionalKnapsack(Item items[], int n, double W) { // greedy fn
    stable_sort(items, items + n, byRatio);   // sort best ratio first
    double remaining = W;       // free weight left in truck
    double total = 0;           // total profit collected so far

    for (int i = 0; i < n && remaining > 0; i++) { // stop when full
        if (items[i].weight <= remaining) {   // whole item fits?
            remaining -= items[i].weight;     // reduce free space
            total += items[i].value;          // add full profit
            cout << "Take all of item " << items[i].id << endl; // log
        } else {                // only a fraction fits
            double frac = remaining / items[i].weight; // fraction taken
            total += items[i].value * frac;   // add partial profit
            cout << "Take " << frac << " of item " << items[i].id << endl;
            remaining = 0;      // truck is now completely full
        }                       // end of if-else
    }                           // end of greedy loop
    return total;               // return maximum value
}                               // end of fractionalKnapsack

int main() {                    // program entry point
    int n;                      // number of items
    double W;                   // maximum truck capacity
    cin >> n >> W;              // read n and W

    Item items[100];            // array to store up to 100 items
    for (int i = 0; i < n; i++) { // read each item
        cin >> items[i].id >> items[i].value >> items[i].weight; // input
    }                           // end of input loop

    cout << fixed << setprecision(2); // print 2 decimal places
    double best = fractionalKnapsack(items, n, W); // run greedy algo
    cout << "Maximum value = " << best << endl;     // print result
    return 0;                   // end program normally
}                               // end of main