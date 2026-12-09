#include "TextBox.h"

void TextBox::setup(float x, float y, float width, float height) {
	box.set(x, y, width, height);
}

void TextBox::draw(ofTrueTypeFont & font) {
	// White box with a grey border.
	ofSetColor(255);
	ofDrawRectRounded(box, 8);
	ofNoFill();
	ofSetColor(150);
	ofDrawRectRounded(box, 8);
	ofFill();

	float textX = box.x + 12;
	float textY = box.y + box.height / 2 + font.getSize() / 2;

	if (text == "") {
		// Show a hint when the box is empty.
		ofSetColor(160);
		font.drawString("Type a city name...", textX, textY);
	} else {
		ofSetColor(30);
		font.drawString(text, textX, textY);
	}

	// A blinking cursor at the end of the text (on for half of each second).
	if (ofGetElapsedTimeMillis() % 1000 < 500) {
		ofSetColor(30);
		float cursorX = textX + font.stringWidth(text) + 2;
		ofDrawLine(cursorX, box.y + 10, cursorX, box.y + box.height - 10);
	}
}

void TextBox::keyPressed(int key) {
	int length = text.length();

	if (key == OF_KEY_BACKSPACE) {
		// Remove the last letter.
		if (length > 0) {
			text.pop_back();
		}
	} else if (key >= 32 && key <= 126 && length < maxLength) {
		// 32 to 126 are the normal keyboard characters (letters, numbers, symbols).
		text += (char)key;
	}
}
