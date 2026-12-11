#include <iostream>
using namespace std;

/*
 * Explanation 1:
 * The complete clearance rule evaluates whether all safety conditions are met simultaneously. 
 * We use the logical AND operator (&&) to combine the checks because a failure in any single 
 * rule means the flight cannot be approved. Specifically, the battery must be at least 30%, 
 * the wind speed must not exceed 35 km/h, visibility must be at least 500 metres, and the 
 * location must not be restricted (which we check by negating the locationRestricted flag).
 *
 * Explanation 2:
 * Independent if statements are much better than an if/else-if chain for this task 
 * because an else-if structure stops executing as soon as it finds the first true condition. 
 * Since our goal is to report every single failed safety rule simultaneously, separate if 
 * statements ensure that every condition is checked independently, allowing the user 
 * to see all violations at once rather than just the first one.
 */

int main() 
{
    // Declare variables for user inputs
    int batteryPercentage{0};
    double windSpeed_Km_h{0.0};
    double visibility_m{0.0};
    char locationInput{' '};
    bool locationRestricted{false};
    bool isCleared{true};

    // Read user inputs
    cout << "Enter battery percentage (0-100): ";
    cin >> batteryPercentage;

    cout << "Enter wind speed in km/h: ";
    cin >> windSpeed_Km_h;

    cout << "Enter visibility in meters: ";
    cin >> visibility_m;

    cout << "Is the location restricted? (Y/N): ";
    cin >> locationInput;

    // Validate all inputs: check if any value is out of range or invalid
    if (batteryPercentage < 0 || batteryPercentage > 100 || 
        windSpeed_Km_h < 0 || 
        visibility_m < 0 || 
        (locationInput != 'Y' && locationInput != 'y' && locationInput != 'N' && locationInput != 'n')) 
    {
        cout << "Error: Invalid input data." << endl;
        return 1; // Exit with error code
    }

    // Convert location input to boolean
    if (locationInput == 'Y' || locationInput == 'y') 
    {
        locationRestricted = true;
    }
    else 
    {
        locationRestricted = false;
    }

    // Check conditions for safe flying
    if (batteryPercentage < 30)
    {
        cout << "Battery percentage is below 30%. Please charge the battery before flying." << endl;
        isCleared = false;
    }

    if (windSpeed_Km_h > 35) 
    {
        cout << "Wind speed is above 35 km/h. It is not safe to fly." << endl;
        isCleared = false;
    }

    if (visibility_m < 500) 
    {
        cout << "Visibility is below 500 meters. It is not safe to fly." << endl;
        isCleared = false;
    }

    if (locationRestricted) 
    {
        cout << "The location is restricted." << endl;
        isCleared = false;
    }

    // Final clearance decision message
    if (isCleared)
    {
        cout << "Flight clearance granted!" << endl;
    }
    else 
    {
        cout << "Flight clearance denied due to safety violations." << endl;
    }
    
    return 0;
}

/*
 * Test 1 (cleared flight):
 *     Input:
 *     Enter battery percentage (0-100): 50
 *     Enter wind speed in km/h: 20
 *     Enter visibility in meters: 1000
 *     Is the location restricted? (Y/N): N
 *     Output:
 *     Flight clearance granted!
 *
 * Test 2 (denied flight due to two failed rules):
 *     Input:
 *     Enter battery percentage (0-100): 25
 *     Enter wind speed in km/h: 40
 *     Enter visibility in meters: 600
 *     Is the location restricted? (Y/N): N
 *     Output:
 *     Battery percentage is below 30%. Please charge the battery before flying.
 *     Wind speed is above 35 km/h. It is not safe to fly.
 *     Flight clearance denied due to safety violations.
 *
 * Test 3 (invalid input):
 *     Input:
 *     Enter battery percentage (0-100): 110
 *     Enter wind speed in km/h: -5
 *     Enter visibility in meters: 300
 *     Is the location restricted? (Y/N): X
 *     Output:
 *     Error: Invalid input data.
 */