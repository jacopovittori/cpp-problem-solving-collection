#include <iostream>
#include "Greenhouse.h"

using namespace std;

int main () 
{
    int requestedCount = 0;

    //Read requested count from 1 top 10
    while (true) 
    {
        cout << "Enter the number of greenhouse readings to process (1 to 10): ";
        cin >> requestedCount; 
        if (requestedCount >= 1 && requestedCount <= 10)
        {
            break;
        }
        cout << "Invalid count! Please enter a value between 1 and 10." << endl;
    }

    int validCount = 0;
    double temperatureTotal = 0.0;
    double highestTemperature = 0.0;
    int ventilationRecCount = 0;

    for (int i = 1; i <= requestedCount; i++)
    {
        double temp = 0.0;
        double hum = 0.0;

        //
        while (true) 
        {
            cout << endl << "Reading" << i << " - Enter temperature (-10 to 60 C) and humudity (0 to 100 %): ";
            cin >> temp >> hum;

            if (isReadingValid(temp, hum))
            {
                break;
            }
            cout << "Error: Invalid reading bounds. Temperature must be between -10 and 60, and humidity between 0 and 100. Try again." << endl;
        }
        
        //Use the two-argument overloaded function for the per-reading recomendation
        bool needsVentilation = ventilationNeeded(temp, hum);
        if (needsVentilation) 
        {
            ventilationRecCount++;
            cout << "Recomendation: Ventilation NEEDED." << endl;
        } else {
            cout << "Recomendation: Ventilation NOT needed." << endl; 
        }
        
        //Update running statistics
        updateStatistics(temp, validCount, temperatureTotal, highestTemperature);
    }

    cout << "Total Valid Readings Processed: " << validCount << endl;
    
    if (validCount > 0)
    {
        double averageTemperature = temperatureTotal / validCount;
        cout << "Average Temperature: " << averageTemperature << " °C" << endl;
        cout << "Highest Temperature: " << highestTemperature << " °C" << endl;
    }

    cout << "Total Ventilation Recommendations: " << ventilationRecCount << endl;

    return 0;
}


/*
 * Explanation 1: Separate Responsibilities
 * Dividing the program into three separate files keeps the code clean, modular, 
 * and easy to maintain. 
 * - Greenhouse.h acts as a blueprint, declaring what functions are available.
 * - Greenhouse.cpp holds the actual logic and implementation details.
 * - main.cpp controls the user interaction, input validation, and program flow.
 */

/*
 * Explanation 2: Overloaded Function Selection
 * We selected the two-argument version of ventilationNeeded (temperature and humidity) 
 * because greenhouse safety depends on both environmental factors working together. 
 * This overload allows us to check both conditions in a single call, ensuring 
 * ventilation is triggered if either the temperature or humidity crosses its safety limit.
 */


 /*
 * Test 1: Normal readings
 * Input:
 *   - Number of readings: 1
 *   - Temperature and humidity: 22.0 50.0
 * Output:
 *   - Recommendation: Ventilation NOT needed.
 *
 * Test 2: Temperature-only ventilation
 * Input:
 *   - Number of readings: 1
 *   - Temperature and humidity: 32.5 60.0
 * Output:
 *   - Recommendation: Ventilation NEEDED.
 *
 * Test 3: Humidity-only ventilation
 * Input:
 *   - Number of readings: 1
 *   - Temperature and humidity: 24.0 80.0
 * Output:
 *   - Recommendation: Ventilation NEEDED.
 *
 * Test 4: Invalid reading that must be re-entered
 * Input:
 *   - Number of readings: 1
 *   - Temperature and humidity (first attempt): 75.0 120.0
 *   - Temperature and humidity (second attempt - valid): 20.0 45.0
 * Output:
 *   - Error: Invalid reading bounds. Temperature must be between -10 and 60, and humidity between 0 and 100. Try again.
 *   - Recommendation: Ventilation NOT needed.
 */