#pragma once

#include "WeatherData.h"
#include "ofMain.h"

// WeatherService
// This class talks to the WeatherAPI website.
// It sends a request for a city, reads the JSON reply,
// and stores the result in a WeatherData struct.
class WeatherService {
public:
	// Loads the API key from bin/data/config.json.
	// Returns true if a key was found.
	bool loadApiKey();

	// Asks the API for the weather in a city.
	// Returns true if it worked, false if something went wrong.
	bool getWeather(std::string city);

	WeatherData data; // the latest weather we received
	std::string errorMessage; // explains what went wrong, if anything

private:
	std::string apiKey;
};
