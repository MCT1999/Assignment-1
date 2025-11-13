#pragma once
#include "GameObject.h"

using namespace std;


class goTowerBullet : public GameObject {
public:
	GameObject& target;
	int loopsBeforeDeactivation;


	goTowerBullet(PaintHandler painthandler, GameObject& targetRef) : GameObject(painthandler), target(targetRef) {
		GameObject::GameObject(ph);
		loopsBeforeDeactivation = 240;
		diameter = 30;
		drag = 0.9;
		setVel(1, 1);
	}
	// Like goBullet, we create a descdendent of GameObject.
	// However, we give it an addition argument to be done when constructed.


	std::string getType() override {	// Print out what type of GO this will be.
		return "goTowerBullet";
	}

	void update() override {
		GameObject::update();

		addVel(coords_simpleMoveTo(target));

		if (loopsBeforeDeactivation <= 0) {		// if the couter is at 0...
			health = 0;							// lower it's health.
			loopsBeforeDeactivation = 0;
		}
		loopsBeforeDeactivation--;				// Lower the loop counter.
	}

	virtual bool isColliding(GameObject& other) {
		unsigned int xdistance = (xpos > other.xpos) ? (xpos - other.xpos) : (other.xpos - xpos);	// Absolute Distance
		unsigned int ydistance = (ypos > other.ypos) ? (ypos - other.ypos) : (other.ypos - ypos);	// 
		if (diameter + other.diameter < xdistance) { return false; }								// The typical checks games tend to use are closer, but seem more expensive.
		if (diameter + other.diameter < ydistance) { return false; }

		if (other.getType() == "goPlayer") {			// If it has been touched by a goBullet...
			
			other.xvel += xvel / 4;						// Give it some of the momentum.
			other.yvel += yvel / 4;			
			health = 0;									// Kill this object.!
			other.health -= 1;							// Lower the other object's health by one.
			
			return true;								// return that it has been hit!
		}
		else if (other.getType() == "goBullet" || other.getType() == "goHomingBullet") {			// If it has been touched by a goBullet...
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