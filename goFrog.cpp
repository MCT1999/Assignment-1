#pragma once
#include "GameObject.h"

using namespace std;


class goFrog : public GameObject {



public:
	GameObject& target;
	int loopsBeforeHop;
	int loopsBeforeHopCounter;


	goFrog(PaintHandler painthandler, GameObject& targetRef) : GameObject(painthandler), target(targetRef) {
		GameObject::GameObject(ph);
		loopsBeforeHop = loopsBeforeHopCounter = 120;
		speed = 4;	
		drag = 0.9999;

	}
	// Like goChaser, we create a descdendent of GameObject.
	// However, we give ley it move after an interval.


	std::string getType() override {	// Print out what type of GO this will be.
		return "goFrog";
	}

	void update() override {
		xpos += xvel;
		ypos += yvel;

		if (xvel > 0) xvel -= 1;		// Change drag for something less intensive.
		if (yvel > 0) yvel -= 1;
		if (xvel < 0) xvel += 1;		// Change drag for something less intensive.
		if (yvel < 0) yvel += 1;

		if (loopsBeforeHopCounter <= 0) {		// if the couter is at 0...
			myPair temp = coords_getDistanceTrue(target);
			//std::cout << temp.first<< ", " << temp.second << std::endl;

			temp.first /= speed;
			temp.second /= speed;
			//std::cout << temp.first << ", " << temp.second << std::endl;


			addVel(temp.first/speed, temp.second/speed);
			loopsBeforeHopCounter = loopsBeforeHop;
		}
		loopsBeforeHopCounter--;				// Lower the loop counter.

		bounceOffBorders();
	}

	virtual bool isColliding(GameObject& other) {
		unsigned int xdistance = (xpos > other.xpos) ? (xpos - other.xpos) : (other.xpos - xpos);	// Absolute Distance
		unsigned int ydistance = (ypos > other.ypos) ? (ypos - other.ypos) : (other.ypos - ypos);	// 
		if (diameter + other.diameter < xdistance) { return false; }								// The typical checks games tend to use are closer, but seem more expensive.
		if (diameter + other.diameter < ydistance) { return false; }

		if (other.getType() == "goBullet" || other.getType() == "goHomingBullet") {			// If it has been touched by a goBullet...
			std::cout << "Touching frog!" << std::endl;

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