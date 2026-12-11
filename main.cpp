#include <iostream>
#include <iomanip>

using namespace std; 

/*
 * EXPLANATION 1: Why floating-point instead of integer?
 * Floating-point types are preferred in this solution for two main reasons:
 * 1) The inputs are decimal values (e.g. 7.2 L/100 km and 1.68 per litre).
 *    If they were stored in an int, C++ would truncate the decimal part
 *    (7.2 would become 7 and 1.68 would become 1), causing a loss of data
 *    and a wrong result.
 * 2) The division by 100.0 can produce a fractional result. With integer
 *    operands C++ performs integer division, which discards the remainder.
 *    For example, 245 * 7 / 100 gives 17 with integers, while
 *    245 * 7.2 / 100.0 gives the correct 17.64 litres.
 *
 * EXPLANATION 2: Compiling vs executing
 * Compiling and executing are two complementary steps needed to run a
 * program. The compiling step translates the source code (main.cpp) into
 * machine code for the processor's architecture and produces an executable
 * file (here, "main"); it also catches syntax and type errors, and it is
 * done again only when the source changes. The executing step comes right
 * after: the executable is run by the computer (./main), it can be run as
 * many times as needed with different inputs, and problems that depend on
 * the data, such as invalid user input, appear only at this stage.
 */

int main() {
    // Define constants and initialize variables safely using brace initialization
    constexpr double CONSUMPTION_BASE{100.0};
    double journeyDistance{0.0}; // Zero default keeps a defined value if input fails (e.g. letters), so the <= 0 check rejects it
    double vehicleConsumptionPerHundredKm{0.0};
    double fuelPricePerLitre{0.0};

    // Prompt and read user inputs
    cout << "Enter the journey distance in km: ";
    cin >> journeyDistance;
    
    cout << "Enter the fuel consumption in litres per 100 km: ";
    cin >> vehicleConsumptionPerHundredKm;
    
    cout << "Enter the fuel price per litre: ";
    cin >> fuelPricePerLitre;

    // Validate input data: reject any zero or negative values
    if (journeyDistance <= 0 || vehicleConsumptionPerHundredKm <= 0 || fuelPricePerLitre <= 0) {
        cout << "Error: All inputs must be numbers greater than zero." << endl;
        return 1; 
    }

    // Compute fuel quantity and total cost using the required formula
    double fuelUsed{(journeyDistance * vehicleConsumptionPerHundredKm) / CONSUMPTION_BASE};
    double fuelCost{fuelUsed * fuelPricePerLitre};

    // Display formatted results with two decimal places
    cout << fixed << setprecision(2);
    cout << "Fuel used: " << fuelUsed << " litres" << endl;
    cout << "Fuel cost: €" << fuelCost << endl;

    return 0;
}
/*
 * Test 1: 
    * Input: 245, 7.2, 1.68 
    * output: Fuel used: 17.64 litres, Fuel cost: €29.64
 * Test 2: 
    * Input: 0.5, 7.2, 1.68
    * output: Fuel used: 0.04 litres, Fuel cost: €0.06
 * Test 3: 
    * Input: 245, -7.2, 1.68
    * output: Error: All inputs must be numbers greater than zero.
 * Test 4: 
    * Input: 0, 7.2, 1.68
    * output: Error: All inputs must be numbers greater than zero.
 */