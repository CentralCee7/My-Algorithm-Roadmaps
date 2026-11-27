#include <iostream>      // Include standard input/output stream library
#include <vector>        // Include vector container to store valid items
#include <algorithm>     // Include sort function for ordering items by ratio
#include <iomanip>       // Include manipulators like fixed and setprecision for 2 decimal places
using namespace std;     // Use the standard namespace to avoid writing std:: repeatedly

struct Item {            // Define a structure to represent each item
    int id;              // Store the item's ID number
    double value;        // Store the item's total value
    double weight;       // Store the item's total weight
    double ratio;        // Store the value-to-weight ratio (value / weight)
};                       // End of Item structure definition

bool compareItems(const Item& a, const Item& b) {    // Custom comparator function for sorting
    return a.ratio > b.ratio;                        // Return true if item 'a' has a higher ratio than item 'b' (descending order)
}                                                    // End of comparator function

int main() {                                         // Main function where program execution begins
    int n;                                           // Variable to store the total number of items
    double W, maxSingle;                             // Variables for backpack capacity (W) and max allowed single-item weight
    cin >> n >> W >> maxSingle;                      // Read n, W, and maxSingle from standard input

    vector<Item> validItems;                          // Create a vector to hold only items that do not exceed maxSingle

    for (int i = 0; i < n; i++) {                     // Loop through all n input items
        int id;                                       // Temporary variable for the current item's ID
        double val, wt;                               // Temporary variables for the current item's value and weight
        cin >> id >> val >> wt;                       // Read the item's ID, value, and weight

        if (wt <= maxSingle) {                               // Check if the item's weight is within the allowed single-item limit
            validItems.push_back({id, val, wt, val / wt});   // Add valid item with its calculated ratio to the vector
        }                                                    // End of if condition (items with wt > maxSingle are automatically skipped)
    }                                                        // End of input loop

    sort(validItems.begin(), validItems.end(), compareItems); // Sort valid items by highest value/weight ratio first

    double totalWeight = 0.0;                                 // Track the total weight currently loaded into the backpack
    double totalValue = 0.0;                                  // Track the total value accumulated in the backpack
    double remainingCapacity = W;                             // Track how much weight capacity is left in the backpack

    cout << fixed << setprecision(2);                         // Format all floating-point output to 2 decimal places

    for (const auto& item : validItems) {                     // Iterate through each valid item in sorted order
        if (remainingCapacity <= 0) {                         // Check if the backpack is already completely full
            break;                                            // Stop the loop if no capacity remains
        }                                                     // End of capacity check

        if (item.weight <= remainingCapacity) {               // Check if the entire item fits in the remaining space
            cout << "Take all of item " << item.id << "\n";   // Print that the whole item is taken
            totalWeight += item.weight;                       // Add the item's full weight to totalWeight
            totalValue += item.value;                         // Add the item's full value to totalValue
            remainingCapacity -= item.weight;                 // Reduce remaining capacity by the item's weight
        } else {                                              // Otherwise, only a fraction of the item can fit
            double fraction = remainingCapacity / item.weight;                      // Calculate the fraction of the item to take
            cout << "Take " << fraction << " of item " << item.id << "\n";          // Print the fraction taken
            totalWeight += remainingCapacity;                                       // Add the remaining capacity to totalWeight (backpack is now full)
            totalValue += item.value * fraction;                                    // Add the proportional value of the taken fraction
            remainingCapacity = 0;                                                  // Set remaining capacity to 0 since the backpack is full
        }                                                                           // End of else block
    }                                                                               // End of greedy selection loop

    cout << "Total weight used = " << totalWeight << "\n";                          // Print the final total weight used
    cout << "Maximum value = " << totalValue << "\n";                               // Print the final maximum value achieved

    return 0;                                                                           // Return 0 to indicate the program finished successfully
}                                                                                      // End of main function