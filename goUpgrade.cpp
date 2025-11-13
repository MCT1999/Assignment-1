#pragma once
#include "GameObject.h"

using namespace std;


class goUpgrade : public GameObject {
public:
	GameObject& target;
	int& levelRef;

	goUpgrade(PaintHandler painthandler, GameObject& targetRef, int& levelReference) : GameObject(painthandler), target(targetRef), levelRef(levelReference) {
		GameObject::GameObject(ph);
		diameter = 30;
		drag = 1;
		setVel(0, 0);
	}
	// Like goBullet, we create a descdendent of GameObject.
	// However, we give it an addition argument to be done when constructed.


	std::string getType() override {	// Print out what type of GO this will be.
		return "goUpgrade";
	}

	void update() override {
		GameObject::update();
	}

	virtual bool isColliding(GameObject& other) {
		unsigned int xdistance = (xpos > other.xpos) ? (xpos - other.xpos) : (other.xpos - xpos);	// Absolute Distance
		unsigned int ydistance = (ypos > other.ypos) ? (ypos - other.ypos) : (other.ypos - ypos);	// 
		if (diameter + other.diameter < xdistance) { return false; }								// The typical checks games tend to use are closer, but seem more expensive.
		if (diameter + other.diameter < ydistance) { return false; }

		if (other.getType() == "GameObject") {			// If it has been touched by a goBullet...

			std::cout << levelRef << endl;
			levelRef++;									// Upgrade the player!
			std::cout << levelRef << endl;
			health = 0;									// Kill this object.
			return true;								// return that it has been hit!
		}
		return false;									// Still return true; it has been by any other object.


	}

	void healthReachedZero() override {
		xpos = ypos = xvel = yvel = 9999;
		health = -1;
		// Banish it.
	}
};