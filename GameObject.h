#pragma once
#include "GamesEngineeringBase.h"			// not nessecary, as it now takes PaintHandler.
#include "HandlerPaint.h"
#include "myPair.cpp"
#include <iostream>
// Pragma once means that this file will only be included once in a single compilation.
// That means that if this file is included multiple times in different files, the compiler will only process it once.

struct GameObject {
	int xpos = 5;	// Position, where they are
	int ypos = 5;

	int xvel = 5;	// Direction, where they want to move
	int yvel = 5;


	int health = 1;
	bool active = true;
	int speed = 1;
	
	bool isSpawning;
	std::string isSpawningInformation;

	double drag = 0.95;		// Every frame, an object will lose 5% speed.
	//float drag = 0.99;	// Every frame, an object will lose 1% of its speed


	unsigned int diameter = 33;						// diameter, 
	int colors[3] = { 200,200,200 };		// Color, what color it is;

	//GamesEngineeringBase::Image sprite;		// What sprite is associated with it.
	GamesEngineeringBase::Image *spriteRef;		// What sprite is associated with it.
	PaintHandler& ph;					// uses the "global" painting functions.

	GameObject(PaintHandler painthandler) : ph(painthandler)  {						// DIRTY HACK: Make the ph take the PaintHandler within itself.
		health = 1;
		isSpawning = false;

	}

	

	// Constructor with Position and Velocity.
	//GameObject(int xposition, int yposition, int xvelocity, int yvelocity, int diameterRadius) {
	//	setPos(xposition, yposition);
	//	setVel(xvelocity, yvelocity);
	//	diameter = diameterRadius;
	//	sprite.load("resources/fail.png");
	//}

	//// Constructor with Position and without Velocity.
	//GameObject(int xposition, int yposition, int diameterRadius) {
	//	setPos(xposition, yposition);
	//	diameter = diameterRadius;
	//	sprite.load("resources/fail.png");
	//}

	// Basic Destructor.
	~GameObject() = default;

	void setMostValues(int x, int y, int diam, int xvelocity, int yvelocity) {
		xpos = x;
		ypos = y;
		diameter = diam;
		xvel = xvelocity;
		yvel = yvelocity;
	}

	virtual std::string getType() {	// Print out what type of GO this will be.
		return "GameObject";
	}

	void setPos(int x, int y) {		// Set it's position.
		xpos = x;
		ypos = y;
	}

	void setVel(int x, int y) {		// Set it's velocity.
		xvel = x;
		yvel = y;
	}

	void addVel(int x, int y) {
		xvel += x;
		yvel += y;
	}

	void addVel(myPair xy) {
		xvel += xy.first;
		yvel += xy.second;
	}

	//void setImage(std::string filename) {
	//	//sprite.load(filenameHand);
	//	sprite.load("resources/" + filename);
	//}

	void setImageWithReference(GamesEngineeringBase::Image* referencedImage) {
		spriteRef = referencedImage;	// Get a pointer for Imagehanders[x].
	}

	void setcolors(int r, int g, int b) {
		colors[0] = r;
		colors[1] = g;
		colors[2] = b;
	}

	virtual bool isColliding(GameObject& other) {
		unsigned int xdistance = (xpos > other.xpos) ? (xpos - other.xpos) : (other.xpos - xpos);	// Absolute Distance
		unsigned int ydistance = (ypos > other.ypos) ? (ypos - other.ypos) : (other.ypos - ypos);	// 
		if (diameter + other.diameter < xdistance) { return false ;}								// The typical checks games tend to use are closer, but seem more expensive.
		if (diameter + other.diameter < ydistance) { return false; }								// As such, my check is faster but potentially less accurate.
		else return true;

		// !(xdistance > diameter + other_diameter || ydistance > diameter + other_diameter);
		// Apparently this might be faster? Test later
	}




	virtual void update() {
		xpos += xvel;
		ypos += yvel;

		xvel *= drag;
		yvel *= drag;

		bounceOffBorders();
		//neverCrossBorders();
		//loopAroundBorders();
	}

	void behavior() {}


	void paint(GamesEngineeringBase::Window& c) {

		int xtemp = spriteRef->width / 2;
		int ytemp = spriteRef->height / 2;

		int xOffset = xpos - xtemp;				// Get the current position, and mnius half the sprite's dimentions.
		int yOffset = ypos - ytemp;				// This will center the sprite.

		for (unsigned int i = 0; i < spriteRef->width; i++) {
			for (unsigned int j = 0; j < spriteRef->height; j++) {
				ph.safeDraw(i + xOffset, j + yOffset, spriteRef->alphaAt(i, j), spriteRef->at(i, j)[0], spriteRef->at(i, j)[1], spriteRef->at(i, j)[2], c);
			}
		}

		ph.drawHollowCircle(xpos, ypos, diameter, colors[0], colors[1], colors[2], c);
		ph.drawHollowRect(xpos - diameter, ypos - diameter, diameter*2, diameter * 2, colors[0], colors[1], colors[2], c);

	}

	bool getactive() {
		if (active == false) {
			return false;
		}
		if (health >= 0) {				//
			healthReachedZero();
			active = false;
		}

		if (active == false) return true;
		return false;
	}


	/******************************
	Below are functions for coords.
	******************************/  

	myPair coords_simpleMoveTo(GameObject& other) {
		myPair change(0,0);												// Allows for carndial movement. N, NE, E, SE, S, SW, S
		
		if (xpos > other.xpos)		change.first = -1 * speed;
		else if (xpos < other.xpos) change.first = 1 * speed;
		if (ypos > other.ypos)		change.second = -1 * speed;
		else if (ypos < other.ypos) change.second = 1 * speed;

		return change;
	}

	myPair coords_ComplexMoveTo(GameObject& other) {					// Allows for non-carndial movement. 360 movement.
		myPair complex = coords_getDistanceTrue(other);	// Get true different of position.

		double newFirst;
		double newSecond;

		if (complex.first >= 0) newFirst = complex.first;	// Get absolute value (keep as positive).
		else { newFirst = -complex.first; }					// Get absolute value (set to positive).
		if (complex.second >= 0) newSecond = complex.second;
		else { newSecond = -complex.second; }

		double highest;
		if (newFirst >= newSecond) {			
			highest = newFirst;			// Get the highest number
		}
		else {
			highest = newSecond;		// Get the highest number
		}

		if (highest != 0) {	// Using zero causes a diviing by 0 error.
			complex.first = complex.first / highest;	
			complex.second = complex.second / highest;	// Divide old number by the (absolute) biggest one.
		}

		return complex;
	}

	myPair coords_getDistanceAbsolute(GameObject& other) {				// Get the distance. It non-absolute, and can handle negatives.
		myPair distance;												

		if (xpos > other.xpos)		distance.first = xpos - other.xpos;
		else if (xpos < other.xpos) distance.first = other.xpos - xpos;
		else distance.first = 0;

		if (ypos > other.ypos)		distance.second = ypos - other.ypos;
		else if (ypos < other.ypos) distance.second = other.ypos - ypos;
		else distance.second = 0;

		return distance;
	}

	myPair coords_getDistanceTrue(GameObject& other) {					// Get the distance. it is absolute, and will always be positive.
		myPair distance;												

		distance.first = other.xpos - xpos;
		distance.second = other.ypos - ypos;

		return distance;
	}

	//int coords_getDistanceAbsoluteIncludingDiameter(GameObject& other) {
	//	myPair temp = coords_getDistanceAbsolute(other);
	//	if (temp.first < 0) { ; }				// If the distance is positive.
	//	if (temp.first > 0)		{ ; }
	//	
	//	if (temp.second < 0) { ; }
	//	if (temp.second > 0)	{ ; }

	//}

	//int coords_getDistanceTrueIncludingDiameter(GameObject& other) {
	//	myPair temp = coords_getDistanceTrue(other);
	//	if (temp.first < 0) { temp.first -= diameter + other.diameter;  }				// If the distance is positive.
	//	if (temp.first > 0) { temp.first += diameter + other.diameter; }

	//	if (temp.second < 0) { ; }
	//	if (temp.second > 0) { ; }

	//	return std::sqrt((temp.first * temp.first) + (temp.second * temp.second));
	//}

	/******************************
	Below are functions that need external information.
	******************************/

	void setPosRandom();
	// This must be set from outside, as WIDTH and HEIGHT are not defined here.

	void loopAroundBorders();
	// This must be set from outside, as WIDTH and HEIGHT are not defined here.

	void bounceOffBorders();
	// This must be set from outside, as WIDTH and HEIGHT are not defined here.

	void neverCrossBorders();
	// This must be set from outside, as WIDTH and HEIGHT are not defined here.

	virtual void healthReachedZero() { 
		/*xpos = ypos = 99,999;
		xvel = yvel = 0;*/
	}
	// Having this filled is optional. However, it should be set per object type.

	//void paint();
	// This must be set from outside, as you cannot using any of the draw() functions here.
	// This will require some smarts and planning.
};

//int main() {
//	// To run this, you must comment all of GameObject's Children!
//	// If THIS has a main() THEY all have a main()!
//
//	int width = 10;
//	int height = 10;
//	GamesEngineeringBase::Window canvas;
//	canvas.create(width, height, "GameObject Test");
//	PaintHandler ph(canvas, 10, 10);
//
//
//	//int x1 = 10;
//	//int y1 = -10;
//	//int x2 = 12;
//	//int y2 = -12;
//	//int x3 = 13;
//	//int y3 = -103;
//	//int x4 = 1;
//	//int y4 = -1;
//
//	GameObject temp1(ph);
//	GameObject temp2(ph);
//	GameObject temp3(ph);
//	GameObject temp4(ph);
//	GameObject temp5(ph);
//	GameObject temp6(ph);
//
//	temp1.setPos(5, 5);			temp1.diameter = 5;
//	temp2.setPos(10, 10);		temp2.diameter = 5;
//	temp3.setPos(15, 15);		temp3.diameter = 5;
//	temp4.setPos(14, 16);		temp4.diameter = 5;
//	temp5.setPos(0, 0);			temp5.diameter = 5;
//	temp6.setPos(-5, -5);		temp6.diameter = 5;
//
//	temp1.isColliding(temp2);
//	temp3.isColliding(temp4);
//	temp5.isColliding(temp6);
//
//	std::cout << "All objects have a diamter of 5. \n\n" << std::endl;
//
//	std::cout << "temp1 = 5,5		|		temp2 = 10, 10" << std::endl;;	
//	std::cout << "\tcoords_getDistanceTrue:   \t" << temp1.coords_getDistanceTrue(temp2).first << ", " << temp1.coords_getDistanceTrue(temp2).second << std::endl;;
//	std::cout << "\tcoords_getDistanceAbsolute:\t" << temp1.coords_getDistanceAbsolute(temp2).first << ", " << temp1.coords_getDistanceAbsolute(temp2).second << std::endl << std::endl;
//	
//	std::cout << "temp3 = 15,15		|		temp4 = 14, 16" << std::endl;;
//	std::cout << "\tcoords_getDistanceTrue:   \t" << temp3.coords_getDistanceTrue(temp4).first << ", " << temp3.coords_getDistanceTrue(temp4).second << std::endl;;
//	std::cout << "\tcoords_getDistanceAbsolute:\t" << temp3.coords_getDistanceAbsolute(temp4).first << ", " << temp3.coords_getDistanceAbsolute(temp4).second << std::endl << std::endl;
//	
//	std::cout << "temp5 = 0, 0		|		temp6 = -5, -5" << std::endl;;
//	std::cout << "\tcoords_getDistanceTrue:   \t" << temp5.coords_getDistanceTrue(temp6).first << ", " << temp5.coords_getDistanceTrue(temp6).second << std::endl;;
//	std::cout << "\tcoords_getDistanceAbsolute:\t" << temp5.coords_getDistanceAbsolute(temp6).first << ", " << temp5.coords_getDistanceAbsolute(temp6).second << std::endl << std::endl;
//
//	std::cout << "temp6 = -5, -5	|		temp5 = 0, 0" << std::endl;;
//	std::cout << "\tcoords_getDistanceTrue:   \t" << temp6.coords_getDistanceTrue(temp5).first << ", " << temp6.coords_getDistanceTrue(temp5).second << std::endl;;
//	std::cout << "\tcoords_getDistanceAbsolute:\t" << temp6.coords_getDistanceAbsolute(temp5).first << ", " << temp6.coords_getDistanceAbsolute(temp5).second << std::endl << std::endl;
//
//}