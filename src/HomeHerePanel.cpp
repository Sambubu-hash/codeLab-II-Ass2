#include "HomeHerePanel.h"

//--------------------------------------------------------------
void HomeHerePanel::setup() {
	// Each WeatherService needs the API key.
	homeWeather.loadApiKey();
	hereWeather.loadApiKey();

	// Load the saved cities and get their weather straight away.
	loadSettings();
	refresh();
}

//--------------------------------------------------------------
void HomeHerePanel::update() {
	// Get fresh weather for both cities every 10 minutes.
	if (ofGetElapsedTimef() - lastRefreshTime > refreshEverySeconds) {
		refresh();
	}
}

//--------------------------------------------------------------
void HomeHerePanel::refresh() {
	if (homeCity != "") {
		homeLoaded = homeWeather.getWeather(homeCity);
	}
	if (hereCity != "") {
		hereLoaded = hereWeather.getWeather(hereCity);
	}
	lastRefreshTime = ofGetElapsedTimef();
}

//--------------------------------------------------------------
bool HomeHerePanel::setHome(std::string city) {
	// Only keep the new city if the API can find it.
	if (homeWeather.getWeather(city)) {
		homeCity = city;
		homeLoaded = true;
		saveSettings();
		return true;
	}
	errorMessage = homeWeather.errorMessage;
	return false;
}

//--------------------------------------------------------------
bool HomeHerePanel::setHere(std::string city) {
	if (hereWeather.getWeather(city)) {
		hereCity = city;
		hereLoaded = true;
		saveSettings();
		return true;
	}
	errorMessage = hereWeather.errorMessage;
	return false;
}

//--------------------------------------------------------------
void HomeHerePanel::loadSettings() {
	if (ofFile::doesFileExist("settings.json")) {
		ofJson settings = ofLoadJson("settings.json");
		homeCity = settings.value("homeCity", "");
		hereCity = settings.value("hereCity", "");
	}
}

//--------------------------------------------------------------
void HomeHerePanel::saveSettings() {
	ofJson settings;
	settings["homeCity"] = homeCity;
	settings["hereCity"] = hereCity;
	ofSavePrettyJson("settings.json", settings);
}

//--------------------------------------------------------------
void HomeHerePanel::draw(ofTrueTypeFont & smallFont, ofTrueTypeFont & mediumFont,
	ofTrueTypeFont & bigFont, bool useCelsius) {
	// Background panel
	ofSetColor(255, 255, 255, 50);
	ofDrawRectRounded(40, 180, 920, 150, 12);

	// Home on the left, here on the right
	drawCity("HOME", homeCity, homeWeather, homeLoaded, 40,
		smallFont, mediumFont, bigFont, useCelsius);
	drawCity("LIVING IN", hereCity, hereWeather, hereLoaded, 500,
		smallFont, mediumFont, bigFont, useCelsius);

	// A line down the middle
	ofSetColor(255, 120);
	ofDrawLine(500, 195, 500, 315);

	// The comparison line underneath, only when both cities have weather
	ofSetColor(255);
	if (homeLoaded && hereLoaded) {
		mediumFont.drawString(compareTemps(useCelsius) + "   |   " + compareTimes(), 40, 362);
	}
}

//--------------------------------------------------------------
void HomeHerePanel::drawCity(std::string title, std::string city, WeatherService & weather,
	bool loaded, float x, ofTrueTypeFont & smallFont,
	ofTrueTypeFont & mediumFont, ofTrueTypeFont & bigFont,
	bool useCelsius) {
	ofSetColor(255);

	if (city == "") {
		// No city chosen yet - explain how to choose one.
		smallFont.drawString(title, x + 25, 210);
		smallFont.drawString("Type a city and click", x + 25, 250);
		smallFont.drawString("\"Set as Home\" or \"Set as Here\".", x + 25, 275);
		return;
	}
	if (!loaded) {
		// Keep the error short so it fits in half of the panel.
		smallFont.drawString(title, x + 25, 210);
		mediumFont.drawString(city, x + 25, 245);
		smallFont.drawString("Couldn't get the weather right now.", x + 25, 280);
		smallFont.drawString("The app will try again in 10 minutes.", x + 25, 305);
		return;
	}

	WeatherData & w = weather.data;
	// The country goes on the small title line, so long names like
	// "United States of America" still fit.
	smallFont.drawString(title + " - " + w.country, x + 25, 210);
	mediumFont.drawString(w.city, x + 25, 245);

	// Temperature in the chosen unit
	float temp = w.tempC;
	std::string unit = "°C";
	if (!useCelsius) {
		temp = w.tempC * 9 / 5 + 32;
		unit = "°F";
	}
	bigFont.drawString(ofToString(round(temp)) + unit, x + 25, 310);

	smallFont.drawString(w.condition, x + 215, 280);
	// localTime is like "2026-11-28 9:05" - we only show the time part.
	std::string time = ofSplitString(w.localTime, " ").back();
	smallFont.drawString("Local time: " + time, x + 215, 308);
}

//--------------------------------------------------------------
std::string HomeHerePanel::compareTemps(bool useCelsius) {
	WeatherData & home = homeWeather.data;
	WeatherData & here = hereWeather.data;

	// Use the same rounded numbers that are shown on screen,
	// so the difference always matches what the user can see.
	float homeTemp = home.tempC;
	float hereTemp = here.tempC;
	std::string unit = "°C";
	if (!useCelsius) {
		homeTemp = homeTemp * 9 / 5 + 32;
		hereTemp = hereTemp * 9 / 5 + 32;
		unit = "°F";
	}

	// How much warmer home is (a negative number means colder).
	int difference = round(homeTemp) - round(hereTemp);

	if (difference > 0) {
		return home.city + " is " + ofToString(difference) + unit + " warmer than " + here.city;
	} else if (difference < 0) {
		return home.city + " is " + ofToString(-difference) + unit + " colder than " + here.city;
	} else {
		return home.city + " and " + here.city + " are the same temperature";
	}
}

//--------------------------------------------------------------
std::string HomeHerePanel::compareTimes() {
	WeatherData & home = homeWeather.data;
	WeatherData & here = hereWeather.data;

	int difference = minutesOfDay(home.localTime) - minutesOfDay(here.localTime);

	// If the two cities are on different dates, the difference can come out
	// as, say, -23 hours instead of +1 hour, so we correct it.
	if (difference > 12 * 60) {
		difference = difference - 24 * 60;
	}
	if (difference < -12 * 60) {
		difference = difference + 24 * 60;
	}

	// Round to the nearest half hour, because the two clocks may not have
	// been read at exactly the same moment.
	float hours = round(difference / 30.0) / 2.0;

	if (hours > 0) {
		return home.city + " is " + ofToString(hours) + "h ahead";
	} else if (hours < 0) {
		return home.city + " is " + ofToString(-hours) + "h behind";
	} else {
		return "Same time zone";
	}
}

//--------------------------------------------------------------
int HomeHerePanel::minutesOfDay(std::string localTime) {
	// localTime looks like "2026-11-28 9:05". We want the part after the
	// space ("9:05"), split at the ":" into hours and minutes.
	std::vector<std::string> dateAndTime = ofSplitString(localTime, " ");
	if (dateAndTime.size() < 2) {
		return 0;
	}
	std::vector<std::string> parts = ofSplitString(dateAndTime[1], ":");
	if (parts.size() < 2) {
		return 0;
	}
	return ofToInt(parts[0]) * 60 + ofToInt(parts[1]);
}
