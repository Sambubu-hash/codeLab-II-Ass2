#pragma once

#include "Button.h"
#include "TextBox.h"
#include "WeatherService.h"
#include "HomeHerePanel.h"
#include "ofMain.h"

class ofApp : public ofBaseApp {
public:
	void setup();
	void update();
	void draw();
	void keyPressed(int key);
	void mousePressed(int x, int y, int button);

	// Our own functions
	void startAction(std::string action);
	void runAction();
	bool isValidCity(std::string city);
	std::string showTemp(float celsius);
	void drawWeather();

	// The objects that make up the app
	WeatherService weather; // for normal searches
	HomeHerePanel homeHere; // our unique feature: home vs here
	TextBox searchBox;
	Button searchButton;
	Button setHomeButton;
	Button setHereButton;
	Button unitButton;

	// Fonts in three sizes
	ofTrueTypeFont smallFont;
	ofTrueTypeFont mediumFont;
	ofTrueTypeFont bigFont;

	bool hasWeather = false; // true once a search has worked
	bool useCelsius = true; // false means show Fahrenheit
	std::string message; // error or help message shown to the user

	// What the user asked for: "search", "home" or "here" ("" means nothing).
	// We wait until the "please wait" message has been drawn before doing it,
	// because the window can't redraw while it waits for the API.
	std::string waitingAction = "";
	bool messageDrawn = false;
};
