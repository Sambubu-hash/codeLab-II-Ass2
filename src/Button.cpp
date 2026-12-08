#include "Button.h"

void Button::setup(std::string newLabel, float x, float y, float width, float height) {
	label = newLabel;
	box.set(x, y, width, height);
}

void Button::draw(ofTrueTypeFont & font) {
	// Lighter blue when the mouse is over the button.
	if (box.inside(ofGetMouseX(), ofGetMouseY())) {
		ofSetColor(80, 160, 240);
	} else {
		ofSetColor(30, 120, 220);
	}
	ofDrawRectRounded(box, 8);

	// Draw the label in the middle of the button.
	ofSetColor(255);
	float textX = box.x + (box.width - font.stringWidth(label)) / 2;
	float textY = box.y + box.height / 2 + font.getSize() / 2;
	font.drawString(label, textX, textY);
}

bool Button::isClicked(int mouseX, int mouseY) {
	return box.inside(mouseX, mouseY);
}
