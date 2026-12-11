#ifndef GREENHOUSE_H
#define GREENHOUSE_H

// Validates temperature and humidity bounds
bool isReadingValid(double temperature, double humidity);

// Overloaded ventilation check: temperature-only
bool ventilationNeeded(double temperature);

// Overloaded ventilation check: temperature and humidity
bool ventilationNeeded(double temperature, double humidity);

// Updates running statistics using pass-by-reference
void updateStatistics(double temperature, int& validCount, double& temperatureTotal, double& highestTemperature);

#endif