#pragma once

#include <string>
#include <vector>

// WeatherData.h
// These structs hold the weather information we read from the API.
// They only store data - they don't do anything themselves.

// The forecast for one day.
struct DayForecast {
	std::string date; // e.g. "2026-11-26"
	float maxTempC = 0;
	float minTempC = 0;
	std::string condition; // e.g. "Light rain"
};

// The current weather for a location, plus the forecast.
struct WeatherData {
	std::string city;
	std::string country;
	std::string localTime;
	float tempC = 0;
	float feelsLikeC = 0;
	std::string condition; // e.g. "Partly cloudy"
	int humidity = 0; // percent
	float windKph = 0;
	std::vector<DayForecast> forecast;
};
