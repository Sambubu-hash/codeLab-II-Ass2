#pragma once

#include "ofMain.h"

// Button
// A simple clickable rectangle with a label.
class Button {
public:
	void setup(std::string label, float x, float y, float width, float height);
	void draw(ofTrueTypeFont & font);
	bool isClicked(int mouseX, int mouseY);

	std::string label;

private:
	ofRectangle box;
};
