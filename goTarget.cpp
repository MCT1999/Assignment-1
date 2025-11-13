#pragma once
#include "GameObject.h"
#include "myPair.cpp"


using namespace std;


class goTarget : public GameObject {
public:

	goTarget(PaintHandler painthandler) : GameObject(painthandler) {
		GameObject::GameObject(ph);
	}

	std::string getType() override {	// Print out what type of GO this will be.
		return "goTarget";
	}

	virtual bool isColliding(GameObject& other) {
		unsigned int xdistance = (xpos > other.xpos) ? (xpos - other.xpos) : (other.xpos - xpos);	// Absolute Distance
		unsigned int ydistance = (ypos > other.ypos) ? (ypos - other.ypos) : (other.ypos - ypos);	// 
		if (diameter + other.diameter < xdistance) { return false; }								// The typical checks games tend to use are closer, but seem more expensive.
		if (diameter + other.diameter < ydistance) { return false; }

		if (other.getType() == "goBullet") {			// If it has been touched by a goBullet...
			health = other.health = 0;					// Both health drops to 0!
			return true;								// return that it has been hit!
		}
		return true;									// Still return true; it has been by any other object.
		

	}

	void healthReachedZero() override {
		xpos = ypos = xvel = yvel = 9999;
		health = -1;
		// Banish it.
	}
};