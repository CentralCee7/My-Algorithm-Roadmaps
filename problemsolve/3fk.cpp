#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Item {
    int id;
    double value;
    double weight;
    double ratio;
};

bool compareItems(const Item& a, const Item& b) {
    return a.ratio > b.ratio;
}

double loadTruck(vector<Item>& items, double capacity) {
    double totalValue = 0.0;
    for (auto& item : items) {
        if (capacity <= 0) break;
        if (item.weight <= 0) continue;

        if (item.weight <= capacity) {
            totalValue += item.value;
            capacity -= item.weight;
            item.weight = 0;
            item.value = 0;
        } else {
            double fraction = capacity / item.weight;
            double takenValue = item.value * fraction;
            totalValue += takenValue;
            item.weight -= capacity;
            item.value -= takenValue;
            capacity = 0;
        }
    }
    return totalValue;
}

int main() {
    int n;
    double W1, W2;
    cin >> n >> W1 >> W2;

    vector<Item> items(n);
    for (int i = 0; i < n; i++) {
        cin >> items[i].id >> items[i].value >> items[i].weight;
        items[i].ratio = items[i].value / items[i].weight;
    }

    sort(items.begin(), items.end(), compareItems);

    double truck1Value = loadTruck(items, W1);
    double truck2Value = loadTruck(items, W2);

    cout << fixed << setprecision(2);
    cout << "Truck 1 value = " << truck1Value << "\n";
    cout << "Truck 2 value = " << truck2Value << "\n";
    cout << "Combined maximum value = " << (truck1Value + truck2Value) << "\n";

    return 0;
}