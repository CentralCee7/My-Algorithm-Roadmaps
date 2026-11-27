#include <iostream>
#include <algorithm>   // stable_sort
#include <iomanip>     // setprecision
using namespace std;

struct Item {
    int id;               // item number
    double value, weight; // profit of the whole item and its weight (kg)
};

// Sorting rule: higher value per kg (value / weight) comes first
bool byRatio(const Item &a, const Item &b) {
    return a.value / a.weight > b.value / b.weight;
}

// Greedy: fill the knapsack with the most valuable-per-kg items first.
// If an item does not fit completely, take only the part that fits.
double fractionalKnapsack(Item items[], int n, double W) {
    stable_sort(items, items + n, byRatio);    // GREEDY CHOICE: best value per kg first
    double remaining = W;                      // free space left in the knapsack
    double total = 0;                          // value collected so far
    for (int i = 0; i < n && remaining > 0; i++) {   // stop when the knapsack is full
        if (items[i].weight <= remaining) {           // the whole item fits
            remaining -= items[i].weight;
            total += items[i].value;
            cout << "Take all of item " << items[i].id << endl;
        } else {                                      // only a part of it fits
            double fraction = remaining / items[i].weight;
            total += items[i].value * fraction;
            cout << "Take " << fraction << " of item " << items[i].id << endl;
            remaining = 0;                            // the knapsack is now full
        }
    }
    return total;
}

int main() {
    Item items[] = {{1, 10, 2}, {2, 5, 3}, {3, 15, 5}, {4, 7, 7}, {5, 6, 1}, {6, 18, 4}, {7, 3, 1}};
    int n = 7;
    double W = 15;
    cout << fixed << setprecision(2);
    double best = fractionalKnapsack(items, n, W);
    cout << "Maximum value = " << best << endl;
    return 0;
}
