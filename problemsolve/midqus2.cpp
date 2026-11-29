#include <iostream>
#include <vector>
#include <algorithm> // For std::sort
#include <iomanip>   // For std::fixed and std::setprecision
#include <cmath>     // For std::fabs

using namespace std;

// Struct to keep each supply's original index alongside its value and weight
struct Supply {
    int id;        // 1-based item number (1 to n)
    double value;  // Total usefulness value
    double weight; // Total weight in kg
};

// Custom bool comparator required by the problem
bool compareSupplies(const Supply& a, const Supply& b) {
    double ratioA = a.value / a.weight; // Value per kg of supply a
    double ratioB = b.value / b.weight; // Value per kg of supply b

    // Rule 1: Higher value per kg goes first
    // Using 1e-9 avoids floating-point precision bugs when comparing decimals
    if (fabs(ratioA - ratioB) > 1e-9) {
        return ratioA > ratioB;
    }

    // Rule 2: Tie-breaker — if value per kg is equal, lighter supply goes first
    return a.weight < b.weight;
}

int main() {
    int n;
    double W;

    // Step 1: Read number of supplies (n) and truck capacity (W)
    cin >> n >> W;

    vector<Supply> items(n);

    // Step 2: Read value and weight for each supply and store its original 1-based ID
    for (int i = 0; i < n; i++) {
        items[i].id = i + 1;
        cin >> items[i].value >> items[i].weight;
    }

    // Step 3: Sort supplies using the custom bool comparator
    sort(items.begin(), items.end(), compareSupplies);

    double remainingCapacity = W; // Tracks how much weight the truck can still hold
    double totalValue = 0.0;      // Accumulates total usefulness value loaded

    // Format all floating-point outputs (f and Total value) to 2 decimal places
    cout << fixed << setprecision(2);

    // Step 4: Greedy selection loop
    for (int i = 0; i < n; i++) {
        // Stop immediately if the truck is full (prevents printing "Take 0.00 of item...")
        if (remainingCapacity <= 1e-9) {
            break;
        }

        if (items[i].weight <= remainingCapacity) {
            // Case A: Entire supply fits in the truck
            cout << "Take all of item " << items[i].id << "\n";
            totalValue += items[i].value;
            remainingCapacity -= items[i].weight;
        } else {
            // Case B: Only a fraction of the supply fits
            double fraction = remainingCapacity / items[i].weight;
            cout << "Take " << fraction << " of item " << items[i].id << "\n";
            totalValue += items[i].value * fraction;
            remainingCapacity = 0.0; // Truck is now completely full
        }
    }

    // Step 5: Print the final total value
    cout << "Total value = " << totalValue << "\n";

    return 0;
}