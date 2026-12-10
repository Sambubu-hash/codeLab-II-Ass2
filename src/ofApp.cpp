#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {
	ofSetWindowTitle("Weather App");
	ofSetFrameRate(60);

	// Load the computer's normal sans-serif font in three sizes.
	smallFont.load(OF_TTF_SANS, 14);
	mediumFont.load(OF_TTF_SANS, 20);
	bigFont.load(OF_TTF_SANS, 48);

	// Place the text box and buttons (x, y, width, height).
	searchBox.setup(40, 80, 420, 50);
	searchButton.setup("Search", 470, 80, 110, 50);
	setHomeButton.setup("Set as Home", 590, 80, 150, 50);
	setHereButton.setup("Set as Here", 750, 80, 140, 50);
	unitButton.setup("°C", 900, 80, 60, 50);

	// Load the API key. Without one, the app can't get any weather.
	if (weather.loadApiKey()) {
		message = "Search for any city, or set your home city and the city you live in.";
	} else {
		message = "No API key found. Copy config.example.json to config.json and add your key.";
	}

	// Load the saved home and here cities and get their weather.
	homeHere.setup();
}

//--------------------------------------------------------------
void ofApp::update() {
	// Do a waiting action, but only after the "please wait" message has been drawn.
	if (waitingAction != "" && messageDrawn) {
		runAction();
	}

	// Lets the home/here panel refresh itself every 10 minutes.
	homeHere.update();
}

//--------------------------------------------------------------
void ofApp::draw() {
	// Blue sky gradient for the background.
	ofBackgroundGradient(ofColor(70, 150, 230), ofColor(170, 210, 245), OF_GRADIENT_LINEAR);

	// Title
	ofSetColor(255);
	mediumFont.drawString("Weather App - Home & Away", 40, 55);

	// Search area
	searchBox.draw(mediumFont);
	searchButton.draw(mediumFont);
	setHomeButton.draw(smallFont);
	setHereButton.draw(smallFont);
	unitButton.draw(mediumFont);

	// Message line (help text or an error)
	ofSetColor(255);
	smallFont.drawString(message, 40, 160);

	// Our unique feature: home vs here, always on screen
	homeHere.draw(smallFont, mediumFont, bigFont, useCelsius);

	// Only draw the search result once we have one.
	if (hasWeather) {
		drawWeather();
	}

	// If an action is waiting, the "please wait" message has now been drawn.
	if (waitingAction != "") {
		messageDrawn = true;
	}
}

//--------------------------------------------------------------
void ofApp::drawWeather() {
	WeatherData & w = weather.data;

	// Panel for the searched city's current weather
	ofSetColor(255, 255, 255, 50);
	ofDrawRectRounded(40, 385, 920, 190, 12);

	ofSetColor(255);
	mediumFont.drawString(w.city + ", " + w.country, 65, 425);
	smallFont.drawString("Local time: " + w.localTime, 65, 452);
	bigFont.drawString(showTemp(w.tempC), 65, 525);
	mediumFont.drawString(w.condition, 65, 560);

	// Extra details on the right
	smallFont.drawString("Feels like: " + showTemp(w.feelsLikeC), 640, 470);
	smallFont.drawString("Humidity: " + ofToString(w.humidity) + "%", 640, 505);
	smallFont.drawString("Wind: " + ofToString(w.windKph) + " km/h", 640, 540);

	// One small card for each forecast day
	int numberOfDays = w.forecast.size();
	for (int i = 0; i < numberOfDays; i++) {
		DayForecast & day = w.forecast[i];
		float x = 40 + i * 310; // move each card 310 pixels to the right

		ofSetColor(255, 255, 255, 50);
		ofDrawRectRounded(x, 590, 300, 130, 12);

		ofSetColor(255);
		mediumFont.drawString(day.date, x + 20, 625);
		mediumFont.drawString(showTemp(day.maxTempC) + " / " + showTemp(day.minTempC), x + 20, 662);
		smallFont.drawString(day.condition, x + 20, 698);
	}
}

//--------------------------------------------------------------
void ofApp::startAction(std::string action) {
	std::string city = ofTrim(searchBox.text); // remove spaces at the start and end

	// Check the input before using the API.
	if (!isValidCity(city)) {
		return; // isValidCity has already set the message
	}

	// Show a "please wait" message now; update() does the action on the next frame.
	if (action == "search") {
		message = "Searching...";
	} else {
		message = "Getting the weather for " + city + "...";
	}
	waitingAction = action;
	messageDrawn = false;
}

//--------------------------------------------------------------
void ofApp::runAction() {
	std::string city = ofTrim(searchBox.text);

	if (waitingAction == "search") {
		if (weather.getWeather(city)) {
			hasWeather = true;
			message = "Showing weather for " + weather.data.city + ".";
		} else {
			hasWeather = false;
			message = weather.errorMessage;
		}
	} else if (waitingAction == "home") {
		if (homeHere.setHome(city)) {
			message = "Home city saved.";
		} else {
			message = homeHere.errorMessage;
		}
	} else if (waitingAction == "here") {
		if (homeHere.setHere(city)) {
			message = "Current city saved.";
		} else {
			message = homeHere.errorMessage;
		}
	}

	waitingAction = ""; // the action is finished
}

//--------------------------------------------------------------
bool ofApp::isValidCity(std::string city) {
	if (city == "") {
		message = "Please type a city name first.";
		return false;
	}

	// Allow letters, spaces and the characters - ' , .
	// (city names like "Stoke-on-Trent" or "St. John's")
	for (char c : city) {
		bool allowed = isalpha(c) || c == ' ' || c == '-' || c == '\'' || c == ',' || c == '.';
		if (!allowed) {
			message = "City names can only contain letters, spaces and - ' , .";
			return false;
		}
	}
	return true;
}

//--------------------------------------------------------------
std::string ofApp::showTemp(float celsius) {
	// Round to a whole number and add the right unit.
	if (useCelsius) {
		return ofToString(round(celsius)) + "°C";
	} else {
		float fahrenheit = celsius * 9 / 5 + 32;
		return ofToString(round(fahrenheit)) + "°F";
	}
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key) {
	if (key == OF_KEY_RETURN) {
		startAction("search");
	} else {
		searchBox.keyPressed(key);
	}
}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button) {
	if (searchButton.isClicked(x, y)) {
		startAction("search");
	}
	if (setHomeButton.isClicked(x, y)) {
		startAction("home");
	}
	if (setHereButton.isClicked(x, y)) {
		startAction("here");
	}

	if (unitButton.isClicked(x, y)) {
		// Switch between Celsius and Fahrenheit.
		useCelsius = !useCelsius;
		if (useCelsius) {
			unitButton.label = "°C";
		} else {
			unitButton.label = "°F";
		}
	}
}
