#pragma once
#include "GameObject.h"

using namespace std;


class goBoss : public GameObject {



public:
	GameObject& target;
	int loopsBeforeDeactivation;


	goBoss(PaintHandler painthandler, GameObject& targetRef) : GameObject(painthandler), target(targetRef) {
		GameObject::GameObject(ph);
		health = 1;
		drag = 0.5;



	}
	// Like goBullet, we create a descdendent of GameObject.
	// However, we give it an addition argument to be done when constructed.


	std::string getType() override {	// Print out what type of GO this will be.
		return "goBoss";
	}

	void update() override {
		GameObject::update();

		addVel(coords_simpleMoveTo(target));
		
	}

	virtual bool isColliding(GameObject& other) {
		unsigned int xdistance = (xpos > other.xpos) ? (xpos - other.xpos) : (other.xpos - xpos);	// Absolute Distance
		unsigned int ydistance = (ypos > other.ypos) ? (ypos - other.ypos) : (other.ypos - ypos);	// 
		if (diameter + other.diameter < xdistance) { return false; }								// The typical checks games tend to use are closer, but seem more expensive.
		if (diameter + other.diameter < ydistance) { return false; }

		else if (other.getType() == "goBullet" || other.getType() == "goHomingBullet") {			// If it has been touched by a goBullet...
			
			health += -1;
			other.health += -1;					// Both health drops to 0!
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