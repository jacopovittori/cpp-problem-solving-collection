#include <iostream>

using namespace std;

const int COVERAGE_PER_CAN = 12;
const double PRICE_PER_CAN = 24.50;
const double TAX_RATE = 0.05;

// Computes the area of a single rectangular wall
int calculateWallArea(int width, int height) {
    return width * height;
}

// Determines total cans needed, rounding up if there is any leftover area
int calculateCans(int totalArea, int coveragePerCan) {
    int cans = totalArea / coveragePerCan;
    if (totalArea % coveragePerCan != 0) {
        cans++;
    }
    return cans;
}

// Computes subtotal, tax, and final cost, updating reference parameters directly
void calculateCosts(int cans, double pricePerCan, double taxRate, double& subtotal, double& tax, double& total) {
    subtotal = cans * pricePerCan;
    tax = subtotal * taxRate;
    total = subtotal + tax;
}

int main() {
    int wallCount = 0;
    
    // Loop until a valid wall count (1 to 8) is provided
    while (true) {
        cout << "Enter the number of walls (from 1 to 8): ";
        cin >> wallCount;
        if (wallCount >= 1 && wallCount <= 8) break;
        cout << "Invalid input! Must be between 1 and 8." << endl;
    }

    int totalArea = 0;

    // Collect dimensions for each wall and accumulate the total surface area
    for (int i = 1; i <= wallCount; i++) {
        int width, height;
        cout << endl << "--- Wall " << i << " ---" << endl;
        
        // Prompt repeatedly until a positive dimension is entered
        do {
            cout << "Enter width (positive metres): ";
            cin >> width;
            if (width <= 0) {
                cout << "Error: Width must be a positive whole number. Try again." << endl;
            }
        } while (width <= 0);

        do {
            cout << "Enter height (positive metres): ";
            cin >> height;
            if (height <= 0) {
                cout << "Error: Height must be a positive whole number. Try again." << endl;
            }
        } while (height <= 0);

        totalArea += calculateWallArea(width, height);
    }

    // Calculate necessary cans and final financial details
    int cans = calculateCans(totalArea, COVERAGE_PER_CAN);
    double subtotal = 0.0, tax = 0.0, total = 0.0;
    calculateCosts(cans, PRICE_PER_CAN, TAX_RATE, subtotal, tax, total);

    // Display the final project summary
    cout << endl << "==============================" << endl;
    cout << "      SUMMARY     " << endl;
    cout << "==============================" << endl;
    cout << "Total Area: " << totalArea << " m²" << endl;
    cout << "Cans Required: " << cans << endl;
    cout << "Subtotal: €" << subtotal << endl;
    cout << "Tax (5%): €" << tax << endl;
    cout << "Total Cost: €" << total << endl;

    return 0;
}

/*
Explanation 1:
Parameters like width, height, and totalArea are passed by value because they serve as read-only inputs, 
ensuring the original data in main cannot be accidentally changed. On the other hand, subtotal, tax, 
and total in calculateCosts are passed by reference (&) because a C++ function can only return a single 
value through 'return'. Using references lets the function directly modify multiple variables and bring 
those updated values back to main.

Explanation 2:
Integer division automatically drops any decimal fractions, which could easily lead to buying too little 
paint (for example, dividing 25 by 12 yields 2 cans, completely ignoring the leftover square metre). 
The remainder check using the remainder operator catches any leftover space. If a remainder exists, 
incrementing the can count by one ensures we always buy enough paint to cover every single square metre.
*/

/*
Test 1: 
Input:
    number of walls: 2
    wall 1: width = 4, height = 3
    wall 2: width = 6, height = 4
output:
    Total Area: 36 m²
    Cans Required: 3
    Subtotal: €73.50
    Tax (5%): €3.68
    Total Cost: €77.18

Test 2:
Input:
    number of walls: 2
    wall 1: width = 5, height = 5
    wall 2: width = 3, height = 4
output:
    Total Area: 37 m²
    Cans Required: 4
    Subtotal: €98.00
    Tax (5%): €4.90
    Total Cost: €102.90

Test 3:
Input:
    number of walls: 2
    wall 1: width = -3, height = 4
    wall 2: width = 5, height = 0
output:
    Error: Width must be a positive whole number. Try again.
    Error: Height must be a positive whole number. Try again.
*/