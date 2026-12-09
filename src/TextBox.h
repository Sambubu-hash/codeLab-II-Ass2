#pragma once

#include "ofMain.h"

// TextBox
// A box the user can type into.
// openFrameworks doesn't include one, so we make our own.
class TextBox {
public:
	void setup(float x, float y, float width, float height);
	void draw(ofTrueTypeFont & font);
	void keyPressed(int key);

	std::string text;

private:
	ofRectangle box;
	int maxLength = 40;
};
