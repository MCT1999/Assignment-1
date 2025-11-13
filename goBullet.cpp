#pragma once
#include "GameObject.h"
//#include "GamesEngineeringBase.h"		// not nessecary, as it now takes PaintHandler.


using namespace std;


class goBullet : public GameObject {
public:
	int loopsBeforeDeactivation;


	goBullet(PaintHandler painthandler): GameObject(painthandler) {
		GameObject::GameObject(ph);
		loopsBeforeDeactivation = 120;
			
	}	// Using it;s parent constructor, rebuild the new with the old.


	std::string getType() override {	// Print out what type of GO this will be.
		return "goBullet";
	}

	void update() override {																				// Lower the loop counter, and active the new "health reached zero" function.
		GameObject::update();					// Preform the previous version of update.
		
		//std::cout << loopsBeforeDeactivation << std::endl;
		
		if (loopsBeforeDeactivation <= 0) {		// if the couter is at 0...
			health = 0;							// lower it's health.
			loopsBeforeDeactivation = 0;
		}
		loopsBeforeDeactivation--;				// Lower the loop counter.

	}

	void healthReachedZero() override {

		xpos = ypos = xvel = yvel = 9999;
		// Banish it.

	}
};


//int main() {
//
//}