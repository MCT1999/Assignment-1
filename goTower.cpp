#pragma once
#include "GameObject.h"
#include <print>

using namespace std;


class goTower : public GameObject {



public:
	GameObject& target;
	int loopsBeforeCreatingBullets = 200;
	int loopsBeforeCreatingBulletsCounter;

	goTower(PaintHandler painthandler, GameObject& targetRef) : GameObject(painthandler), target(targetRef) {
		GameObject::GameObject(ph);
		loopsBeforeCreatingBulletsCounter = 0;

	}
	// Like goBullet, we create a descdendent of GameObject.
	// However, we give it an addition argument to be done when constructed.


	std::string getType() override {	// Print out what type of GO this will be.
		return "goTower";
	}

	void update() override {
		GameObject::update();

		if (loopsBeforeCreatingBulletsCounter < loopsBeforeCreatingBullets) {		// While the counter has yet to count up to it's number...
			loopsBeforeCreatingBulletsCounter++;									// ...Count up.
			//std::cout << (loopsBeforeCreatingBulletsCounter) << endl;
		}

		if (loopsBeforeCreatingBulletsCounter >= loopsBeforeCreatingBullets) {		// If you have counted up high enough...
			loopsBeforeCreatingBulletsCounter = 0;									// Reset the counter, and create!

			isSpawning = true;
			isSpawningInformation = "goTowerBullet";
			//cout << "Set Spawning Changed!" << endl;
		}

	}

	virtual bool isColliding(GameObject& other) {
		unsigned int xdistance = (xpos > other.xpos) ? (xpos - other.xpos) : (other.xpos - xpos);	// Absolute Distance
		unsigned int ydistance = (ypos > other.ypos) ? (ypos - other.ypos) : (other.ypos - ypos);	// 
		if (diameter + other.diameter < xdistance) { return false; }								// The typical checks games tend to use are closer, but seem more expensive.
		if (diameter + other.diameter < ydistance) { return false; }

		if (other.getType() == "goBullet" || other.getType() == "goHomingBullet") {			// If it has been touched by a goBullet...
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