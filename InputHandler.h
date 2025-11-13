#pragma once

class InputHandler {
	bool isW = false;
	bool isA = false;
	bool isS = false;
	bool isD = false;

	bool isEscape = false;
	bool isEnter = false;
	
	bool isArrowUp = false;
	bool isArrowLeft = false;
	bool isArrowDown  = false;
	bool isArrowRight = false;

	bool isPlus = false;
	bool isMinus = false;

	void reset() {
		isW = isA = isS = isD =
			isEscape = isEnter =
			isArrowDown = isArrowLeft = isArrowRight = isArrowUp =
			isPlus = isMinus
			= false;

	}
};