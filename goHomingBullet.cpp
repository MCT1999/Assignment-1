#pragma once
#include "GameObject.h"

using namespace std;


class goHomingBullet : public GameObject {
public:
	GameObject& target;
	int loopsBeforeDeactivation;


	goHomingBullet(PaintHandler painthandler, GameObject& targetRef) : GameObject(painthandler), target(targetRef) {
		GameObject::GameObject(ph);
		loopsBeforeDeactivation = 120;
		diameter = 30;
		drag = 0.7;
		setVel(1, 1);
	}
	// Like goBullet, we create a descdendent of GameObject.
	// However, we give it an addition argument to be done when constructed.


	std::string getType() override {	// Print out what type of GO this will be.
		return "goHomingBullet";
	}

	void update() override {																				// Lower the loop counter, and active the new "health reached zero" function.
		GameObject::update();					// Preform the previous version of update.

		addVel(coords_simpleMoveTo(target));

		if (loopsBeforeDeactivation <= 0) {		// if the couter is at 0...
			health = 0;							// lower it's health.
			loopsBeforeDeactivation = 0;
		}
		loopsBeforeDeactivation--;				// Lower the loop counter.

		//std::cout << "bullet lives!";

	}

	void healthReachedZero() override {

		xpos = ypos = xvel = yvel = 9999;
		health = -1;
		// Banish it.

	}
};


//int main() {
//
//}