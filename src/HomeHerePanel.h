#pragma once

#include "WeatherService.h"
#include "ofMain.h"

// HomeHerePanel
// Our unique feature for people living abroad.
// It always shows two cities side by side: "home" (where you're from)
// and "here" (where you live now), and compares them.
// The two cities are saved in bin/data/settings.json so they are
// remembered next time the app opens.
class HomeHerePanel {
public:
	void setup();
	void update();
	void draw(ofTrueTypeFont & smallFont, ofTrueTypeFont & mediumFont,
		ofTrueTypeFont & bigFont, bool useCelsius);

	// Change a city. Returns true if the weather for it was found.
	bool setHome(std::string city);
	bool setHere(std::string city);

	std::string errorMessage; // explains what went wrong, if anything

private:
	void loadSettings();
	void saveSettings();
	void refresh();
	void drawCity(std::string title, std::string city, WeatherService & weather, bool loaded,
		float x, ofTrueTypeFont & smallFont, ofTrueTypeFont & mediumFont,
		ofTrueTypeFont & bigFont, bool useCelsius);
	std::string compareTemps(bool useCelsius);
	std::string compareTimes();
	int minutesOfDay(std::string localTime);

	// Two WeatherService objects - the same class we use for searching,
	// reused once for each city.
	WeatherService homeWeather;
	WeatherService hereWeather;

	std::string homeCity;
	std::string hereCity;
	bool homeLoaded = false; // true if the last update for this city worked
	bool hereLoaded = false;

	float lastRefreshTime = 0; // in seconds since the app started
	float refreshEverySeconds = 10 * 60; // 10 minutes
};
