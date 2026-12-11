#include "Greenhouse.h"

bool isReadingValid(double temperature, double humidity) {
    return (temperature >= -10.0 && temperature <= 60.0) && 
           (humidity >= 0.0 && humidity <= 100.0);
}

bool ventilationNeeded(double temperature) {
    return temperature > 28.0;
}

bool ventilationNeeded(double temperature, double humidity) {
    return temperature > 28.0 || humidity > 75.0;
}

void updateStatistics(double temperature, int& validCount, double& temperatureTotal, double& highestTemperature) {
    if (validCount == 0) {
        highestTemperature = temperature;
    } else if (temperature > highestTemperature) {
        highestTemperature = temperature;
    }
    temperatureTotal += temperature;
    validCount++;
}