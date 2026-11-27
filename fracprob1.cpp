//4 9
//1 60 5
//2 40 2
//3 40 4
//4 24 3
//Take all of item 2
//Take all of item 1
//Take 0.50 of item 3
//Maximum value = 120.00
#include <iostream>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Item {
    int id;
    double value, weight;
};

bool byRatio(const Item &a, const Item &b) { 
    return a.value / a.weight > b.value / b.weight;
}

double fractionalKnapsack(Item items[], int n, double W) {
    stable_sort(items, items + n, byRatio);
    double remaining = W;
    double total = 0;

    for (int i = 0; i < n && remaining > 0; i++) {
        if (items[i].weight <= remaining) {
            remaining -= items[i].weight;
            total += items[i].value;
            cout << "Take all of item " << items[i].id << endl;
        } else {
            double fraction = remaining / items[i].weight;
            total += items[i].value * fraction;
            cout << "Take " << fraction << " of item " << items[i].id << endl;
            remaining = 0;
        }
    }
    return total;
}

int main() {
    int n;
    double W;
    cin >> n >> W;

    Item items[100];
    for (int i = 0; i < n; i++) {
        cin >> items[i].id >> items[i].value >> items[i].weight;
    }

    cout << fixed << setprecision(2);
    double best = fractionalKnapsack(items, n, W);
    cout << "Maximum value = " << best << endl;

    return 0;
}