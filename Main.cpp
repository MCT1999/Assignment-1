#include "GamesEngineeringBase.h"
#include <iostream>
#include <chrono>
#include <thread>
#include "ImageHandler.cpp"
#include "InputHandler.h"
#include "TileReaderHandler.cpp"
#include "newVector.cpp"

#include "GameObject.h"
#include "goBoss.cpp"
#include "goBullet.cpp"
#include "goChaser.cpp"
#include "goFrog.cpp"
#include "goHomingBullet.cpp"
#include "goTarget.cpp"
#include "goTower.cpp"
#include "goTowerBullet.cpp"
#include "goUpgrade.cpp"



//				640 x 480				1280 x 720				1920 x 1080					2560 x 1440

GamesEngineeringBase::Window canvas;				// The Cornerstone (rewrite later)

int WINDOW_WIDTH = 640;					// Size of the window.
int WINDOW_HEIGHT = 560;

int TOTAL_WIDTH = 1344;		// Size of the World.
int TOTAL_HEIGHT = 1344;

int WINDOW_X = 30;							// Put the window slightly away from the top left corner.
int WINDOW_Y = 30;

const unsigned int FRAMERATE = 60;					// Frames per second
const unsigned int FRAMELENGTH_MILLIS = 16;			// ~16 ms per frame
const unsigned int FRAMELENGTH_NANOS = 16666666;	// ~16,666,666 ns per frame
unsigned int fpsTimeCounter = 0;						// Stores how long it takes from frame (in either seconds or miliseconds.)
unsigned int fpsFrameCounter = 0;						// Counts the number of frames (goes from 0/1 to 60, then returns)

const auto timeStartTime = std::chrono::high_resolution_clock::now();
unsigned int timeNumberOfLoops = 0;						// How many loops has elapsed.


newVector<GameObject*>* newlistofobjects;					// Contains all the GOs as references.
PaintHandler ph(canvas, WINDOW_WIDTH, WINDOW_HEIGHT);		// Manages all the paint functions.
InputHandler inputs;
ImageHandler ih;


GameObject goPlayer(ph);										// GO, Player:	Moves with WASD.
int playerLevelNew = 1;											// GO, Player:	Current level. Changed by goUpgrades.
int playerLevelOld = 1;											// GO, Player:	Current level. Checked against the new.
int playerScore = 0;		
int playerMoveSpeed = 3;										// GO, Player:	Current movespeed .
int whatGOisClosestToThePlayer = 0;								// GO, Player:	What Index is nearest.
int whatGOisClosestToThePlayerTimer = 60;						// GO, Player:	Time before checking nearest GO.
goBullet soleBullet(ph);										// GO, Bullet:	The Player's atack: goes for the nearest target, then disspears.
goChaser chaser1(ph, goPlayer);									// GO, Chaser:	Running down the player

int loopsBeforePlayersShooting = 120;
int loopsBeforePlayersShootingCounter = 120;
int loopsBeforeMonsterSpawnCurrentRate = 500;
int loopsBeforeMonsterSpawnMinimumRate = 150;
int loopsBeforeMonsterSpawnCounter = 400;

///////////////////////////////////////////////////////////////////


//void moveTheWindow(char DirectionCharacter) {				// Legacy, we move the window to center on the character.
//	switch (DirectionCharacter)
//	{
//	case 'U':
//		//if (WINDOW_Y - WINDOW_HEIGHT >= 0) break;
//		
//		WINDOW_Y--;
//		break;
//	case 'D':
//		WINDOW_Y++;
//		break;
//	case 'L':
//		WINDOW_X--;
//		break;
//	case 'R':
//		WINDOW_X++;
//		break;
//
//	default:
//		break;
//	}
//}

//void createBulletFromPlayer() {
//	newlistofobjects->push(new Bullet(ph));
//	(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setPos(goPlayer.xpos, goPlayer.ypos);
//	(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setImageWithReference(ih[3]);
//	(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setVel(goPlayer.xvel - 20 + ((rand() % 5) - 2), goPlayer.yvel + ((rand() % 5) - 2));
//	(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->drag = 1;
//	(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->diameter = 35;
//}

void createObjectfromObject(GameObject* creator) {
	// All gameObjects have two variables called "isSpawning" and "isSpawningInformation".

	if (creator->isSpawningInformation == "goChaser") {
		//std::cout << "Should be making a goChaser now!" << std::endl;
		//newlistofobjects->push(new goChaser(ph, goPlayer));
		//(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setPos(creator->xpos, creator->ypos);							// Make it at the creator's position.
		//(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setImageWithReference(ih.getSpriteRef(3));	//

		//(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setVel(1, 1);
		//(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->drag = 1;
		//(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->diameter = 35;
	}
	else {
		std::cout << "Wrong Word!" << std::endl;
	}
}

myPair randomEdgePosition() {
	myPair value;
	switch (rand() % 4) {		// Coinfli[p on whether you get a tower or a chaser.
	case 1:
		value.first = 0;		// Meaning spawning at the world' border coord of x
		value.second = 1 + (rand() % TOTAL_HEIGHT - 1);
		break;
	case 2:
		value.first = TOTAL_WIDTH;		// Meaning spawning at the world' border coord of x
		value.second = 1 + (rand() % TOTAL_HEIGHT - 1);
		break;
	case 3:
		value.second = 0;		// Meaning spawning at the world' border coord of x
		value.first = 1 + (rand() % TOTAL_WIDTH - 1);
		break;
	case 4:
		value.second = TOTAL_HEIGHT;		// Meaning spawning at the world' border coord of x
		value.first = 1 + (rand() % TOTAL_WIDTH - 1);
		break;

		return value;
	}
}

myPair randomNonScreenPosition() {
	int x, y;						// Initialise in the same line.
	bool isOutside= false;			

	while (isOutside== false) {
		x = rand() % TOTAL_WIDTH;
		if (x < WINDOW_X || x > WINDOW_X+WINDOW_WIDTH)		// Make sure they're out of view.
			isOutside= true;
	}

	isOutside= false;

	while (isOutside == false) {
		y = rand() % TOTAL_HEIGHT;
		if (y < WINDOW_Y || y > WINDOW_Y + WINDOW_HEIGHT)	// Make sure they're out of view.
			isOutside = true;
	}
	return myPair(x, y);
}


// # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # // 

void GameObject::loopAroundBorders() {
	if (xpos < 0) xpos = TOTAL_WIDTH - 1;				// If you cross a border, reappear at the other side.
	if (xpos >= TOTAL_WIDTH) xpos = 0;
	if (ypos < 0) ypos = TOTAL_HEIGHT - 1;
	if (ypos >= TOTAL_HEIGHT) ypos = 0;
}


void GameObject::bounceOffBorders() {						// If you cross a border, invert your momentum.
	// Bounce off the borders of the screen.
	if (xpos <= 0 || xpos >= TOTAL_WIDTH) xvel = -xvel;
	if (ypos <= 0 || ypos >= TOTAL_HEIGHT) yvel = -yvel;
}

void GameObject::setPosRandom() {
	xpos = rand() % TOTAL_WIDTH;
	ypos = rand() % TOTAL_HEIGHT;
}

void GameObject::neverCrossBorders() {						// If you cross a border, te3leport back to the edge
	if (xpos >= TOTAL_WIDTH + 1) {
		xpos = TOTAL_WIDTH - 1;
		//xvel = 0;
	}
	else if (xpos < -11) {
		xpos = 0;
		//xvel = 0;
	}

	if (ypos >= TOTAL_HEIGHT + 1) {
		ypos = TOTAL_HEIGHT - 1;
		//yvel = 0;
	}
	else if (ypos < 0 - 1) {
		ypos = 0;
		//yvel = 0;
	}



}

// These must be set from here, as TOTAL_WIDTH and TOTAL_HEIGHT cannot be done in GameObject.




// # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # //

// # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # //


int main() {
	GamesEngineeringBase::Window canvas;												// MAJOR:	CREATE THE CANVAS.
	canvas.create(TOTAL_WIDTH, TOTAL_HEIGHT, "Hello World");


	GamesEngineeringBase::XBoxController xbc;
	xbc.activate(0);	// Might Work?

	GamesEngineeringBase::SoundManager sm;
	sm.loadMusic("audio/sng_tristram.wav");		// READ HERE FOR AN EXAMPLANTION!
	sm.loadMusic("audio/sng_caves.wav");			// Each Soundmanager needs to .load sounds or songs to play it.
	sm.loadMusic("audio/sng_dintro.wav");		// You can only have a single song playing per soundmanager.
	sm.load("audio/snd_bump.wav");				// The difference is that music repeats while sounds don't.
	sm.load("audio/snd_egg.wav");
	sm.load("audio/snd_item.wav");				// However, you CAN play multiple sounds at once.

	ImageHandler ih;
	TileReaderHandler trh;
	InputHandler inputs;
	PaintHandler ph(canvas, WINDOW_WIDTH, WINDOW_HEIGHT);

	//newVector <GameObject*> newlistofobjects;												// MAJOR:	CREATE THE GO LIST
	newVector<GameObject*>* newlistofobjects = new newVector<GameObject*>;					// Create a referenced list. This list contains references to GOs.

	int middleofworld[2] = { TOTAL_WIDTH / 2, TOTAL_HEIGHT / 2 };
	int middleofscreen[2] = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };


	GameObject goPlayer(ph);			// Player plane:	Moves with WASD.
	goPlayer.setPos(middleofworld[0], middleofworld[1]);
	goPlayer.setVel(0, 0);
	goPlayer.diameter = 40;
	//goPlayer.setImage("im_plane_1.png");
	goPlayer.setImageWithReference(ih.getSpriteRef(1));
	goPlayer.setcolors(255, 0, 255);
	newlistofobjects->push(&goPlayer);


	//goChaser goChaser1(ph, goPlayer);
	//goChaser1.setPos(middleofworld[0] - 300, middleofworld[1] - 100);
	//goChaser1.setVel(1, 1);
	//goChaser1.setImageWithReference(ih.getSpriteRef(1));
	//newlistofobjects->push(&goChaser1);


	//goTower goTower1(ph, goPlayer);			// NPC Plane:		Bounces around.
	//goTower1.setPos(200, 200);
	//goTower1.setVel(0, 0);
	//goTower1.diameter = 40;
	//goTower1.setImageWithReference(ih.getSpriteRef(4));
	//goTower1.setcolors(255, 255, 0);
	//newlistofobjects->push(&goTower1);
	//goTower1.drag = 1;


	//goFrog goFrog1(ph, goPlayer);			// NPC Plane:		Bounces around.
	//goFrog1.setPos(middleofworld[0] + 300, middleofworld[1] - 100);
	//goFrog1.setImageWithReference(ih.getSpriteRef(2));
	//newlistofobjects->push(&goFrog1);

	//goUpgrade goUpgrade1(ph, goPlayer, playerLevelNew);						// NPC Plane:		Upgrades the player when touched.
	//goUpgrade1.setPos(800, 800);
	//goUpgrade1.setImageWithReference(ih.getSpriteRef(5));
	//newlistofobjects->push(&goUpgrade1);


	//goBoss goBoss1(ph, goPlayer);			// NPC Plane:		Bounces around.
	//goBoss1.setPos(400, 400);
	//goBoss1.setVel(1, 1);
	//goBoss1.setImageWithReference(ih.getSpriteRef(0));  // Pass pointer to image at index 1
	//newlistofobjects->push(&goBoss1);
	//goBoss1.drag = 1;

	//goTarget g6(ph);			// NPC Plane:		Bounces around.
	//g6.setPos(500, 500);
	//g6.setVel(1, 1);
	//g6.setImageWithReference(ih.getSpriteRef(2));
	//newlistofobjects->push(&g6);
	//g6.drag = 1;

	//goTarget g7(ph);			// NPC Plane:		Bounces around.
	//g7.setPos(600, 600);
	//g7.setVel(1, 1);
	//g7.setImageWithReference(ih.getSpriteRef(2));
	//newlistofobjects->push(&g7);
	//g7.drag = 1;

	//goTarget g8(ph);			// NPC Plane:		Bounces around.
	//g8.setPos(700, 700);
	//g8.setVel(1, 1);
	//g8.setImageWithReference(ih.getSpriteRef(2));
	//newlistofobjects->push(&g8);
	//g8.drag = 1;


	/*const int failedknotnumberOfPoints = 12;						/ These are for vector graphics.
	int failedknotCoordData[failedknotnumberOfPoints][2] = {		// experiment for fun, little practical use.
		{0, 0}, {1, 2},
		{ -1, 2}, {0, 4},
		{2, 1}, {-2, 1},
		{0, 0}, {-1, 2},
		{2, 1}, {0, 4},
		{-2, 1}, {1, 2}
	};
	bool failedknotDrawFromLastPoint[failedknotnumberOfPoints] = {
		false, true, true, true, true, true,
		true, true, true, true, true, true
	};

	const int hexxagramNOP = 7;
	int hexxagramCD[hexxagramNOP][2] = {
		{3, 6},
		{5, 2},
		{7, 6},
		{3, 3},
		{5, 7},
		{7, 3},
		{3, 6},
	};
	bool hexxagramDFLP[hexxagramNOP] = {
		true, true, true, true,
		true, true,	true,
	};*/



	bool running = true;																							// MAJOR:	PRE FLIGHT CHECKS & TAKEOFF														
	auto timeStartTime = std::chrono::high_resolution_clock::now();		// Note when the program started.
	auto timePreviousTime = timeStartTime - timeStartTime;

	std::cout << "timeStartTime: " << timeStartTime.time_since_epoch().count() << std::endl;
	std::cout << "timePreviousTime: " << timePreviousTime.count() << std::endl;

	while (running) {																								// ~MAJOR
		{
			if (canvas.keyPressed(VK_ESCAPE)) {																	// Exit the forever loop with escape.
				running = false;
			}


			// ~MAJOR:	Take Keyboard inputs that move sprite1/L.
			if (canvas.keyPressed('W'))			goPlayer.ypos -= playerMoveSpeed;
			if (canvas.keyPressed('S'))			goPlayer.ypos += playerMoveSpeed;
			if (canvas.keyPressed('A'))			goPlayer.xpos -= playerMoveSpeed;
			if (canvas.keyPressed('D'))			goPlayer.xpos += playerMoveSpeed;

			// ~MAJOR:	Take Keyboard inputs that Shoot new goBullet.

			/*if (canvas.keyPressed(VK_LEFT)) {
				if (loopsBeforePlayersShootingCounter >= loopsBeforePlayersShooting) {

					loopsBeforePlayersShootingCounter = 0;
					newlistofobjects->push(new goBullet(ph));
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setPos(goPlayer.xpos, goPlayer.ypos);
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setImageWithReference(ih[3]);
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setVel(goPlayer.xvel - 20 + ((rand() % 5) - 2), goPlayer.yvel + ((rand() % 5) - 2));
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->drag = 1;
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->diameter = 35;
				}
			};
			if (canvas.keyPressed(VK_RIGHT)) {
				if (loopsBeforePlayersShootingCounter >= loopsBeforePlayersShooting) {

					loopsBeforePlayersShootingCounter = 0;
					newlistofobjects->push(new goBullet(ph));
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setPos(goPlayer.xpos, goPlayer.ypos);
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setImageWithReference(ih.getSpriteRef(3));
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setVel(goPlayer.xvel + 20 + ((rand() % 5) - 2), goPlayer.yvel + ((rand() % 5) - 2));
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->drag = 1;
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->diameter = 35;
				}
			}
			if (canvas.keyPressed(VK_UP)) {
				if (loopsBeforePlayersShootingCounter >= loopsBeforePlayersShooting) {

					loopsBeforePlayersShootingCounter = 0;
					newlistofobjects->push(new goBullet(ph));
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setPos(goPlayer.xpos, goPlayer.ypos);
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setImageWithReference(ih[3]);
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setVel(goPlayer.xvel + ((rand() % 5) - 2), goPlayer.yvel - 20 + ((rand() % 5) - 2));
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->drag = 1;
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->diameter = 35;
				}
			};
			if (canvas.keyPressed(VK_DOWN)) {
				if (loopsBeforePlayersShootingCounter >= loopsBeforePlayersShooting) {

					loopsBeforePlayersShootingCounter = 0;
					newlistofobjects->push(new goBullet(ph));
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setPos(goPlayer.xpos, goPlayer.ypos);
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setImageWithReference(ih[3]);
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setVel(goPlayer.xvel + ((rand() % 5) - 2), goPlayer.yvel + 20 + ((rand() % 5) - 2));
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->drag = 1;
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->diameter = 35;
				}
			};*/


			/*if (canvas.keyPressed('I'))				moveTheWindow('U');
			if (canvas.keyPressed('J'))				moveTheWindow('L');
			if (canvas.keyPressed('K'))				moveTheWindow('D');
			if (canvas.keyPressed('L'))				moveTheWindow('R');*/
			if (canvas.keyPressed(VK_OEM_MINUS)) {											// ~MAJOR:	Take Keyboard inputs that alter the window & the world.
				WINDOW_WIDTH--; WINDOW_HEIGHT--;
			}
			if (canvas.keyPressed(VK_OEM_PLUS)) {
				WINDOW_WIDTH++; WINDOW_HEIGHT++;
			}
			if (canvas.keyPressed('9')) {
				TOTAL_WIDTH--; TOTAL_HEIGHT--;
			}
			if (canvas.keyPressed('0')) {
				TOTAL_WIDTH++; TOTAL_HEIGHT++;
			}
		}

		auto loopCurrent = std::chrono::high_resolution_clock::now();
		/* ^^Starting time above to deal with framerate^^ */
		canvas.clear();


		WINDOW_X = goPlayer.xpos - WINDOW_WIDTH / 2;		// Set the window to always be fixated on the goPlayer.
		WINDOW_Y = goPlayer.ypos - WINDOW_HEIGHT / 2;
		/*
		1.	A virtual camera that follows the player-controlled (hero) character at its centre
		*/

		//{



		//	ph.drawFilledRectangle(50, 600, 50, 50, 255, 0, 255, canvas);
		//	ph.drawHollowRect(150, 600, 50, 50, 0, 255, 0, canvas);
		//	ph.drawFilledCircle(250, 600, 25, 0, 0, 255, canvas);
		//	ph.drawHollowCircle(350, 600, 25, 255, 255, 0, canvas);

		//	ph.drawHollowHeart(50, 400, 5, canvas);
		//	ph.drawFilledHeart(100, 400, 5, canvas);

		//	ph.writeString(50, 500, 10, "0123", canvas);

		//	ph.drawVector(50, 200, failedknotnumberOfPoints, failedknotCoordData, failedknotDrawFromLastPoint, 20, 255, 255, 255, canvas);
		//	ph.drawVector(50, 300, hexxagramNOP, hexxagramCD, hexxagramDFLP, 20, 0, 100, 255, canvas);

		//}																							//



		//newVector<GameObject*>* templist = new newVector<GameObject*>;					// Create a referenced list. This list contains references to GOs.
		//

		//for (size_t i = 0; i < newlistofobjects->getCurrentSize(); i++) {																					// ~MAJOR:	Delete GOs.	
		//	if (	(*newlistofobjects)[i]->getAlive() == false) {
		//		templist->push(		*newlistofobjects[i]	);
		//		std::cout << "Dead[" << i << "]" << std::endl;
		//		//delete (*newlistofobjects)[i];
		//	}
		//}

		/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
																																										// ~MAJOR:	Active Check().
		for (size_t i = 0; i < newlistofobjects->getCurrentSize(); i++) {			// Go through every GO in the vector.

			if ((*newlistofobjects)[i]->health == 0) {				// If the object SHOULD die...
				(*newlistofobjects)[i]->healthReachedZero();		// Active it's deathrattle.
				(*newlistofobjects)[i]->health = -1;				// Set it to be not just dying, but dead and inert.
			}
		}



		/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
																																					// ~MAJOR:	Spawn Random GOs out of sight.
		loopsBeforeMonsterSpawnCounter--;					// Reduce the spawn counter.

		/*
			2.	A number of NPCs that attack the character.
				a.	Generated randomly outside of camera view.
				b.	At least 4 different character types that differ in appearance, health and speed.
		*/

		if (loopsBeforeMonsterSpawnCounter <= 0) {											// If the monster spawn counter is at 0...
			loopsBeforeMonsterSpawnCounter = loopsBeforeMonsterSpawnCurrentRate;		// Reset the counter.

			if (loopsBeforeMonsterSpawnCounter > loopsBeforeMonsterSpawnMinimumRate)		// So long as the rate isn't below the minimum...
				loopsBeforeMonsterSpawnCurrentRate -= 50;									// Reduce the time between spawns.

			int temp = rand() % 5 + 1;

			if (temp == 1) {		// Coinfli[p on whether you get a tower or a chaser.
				// goChaser
				newlistofobjects->push(new goChaser(ph, goPlayer));
				myPair positionPair = randomNonScreenPosition();
				(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setPos(positionPair.first, positionPair.second);
				(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setImageWithReference(ih[3]);
				(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setVel(0, 0);
				(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->drag = 1;
				(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->diameter = 35;

				/*
				d.	General NPC behaviour that directs them directly towards the player
				*/
			}
			else if (temp == 2) {
				// goTower
				newlistofobjects->push(new goTower(ph, goPlayer));
				myPair positionPair = randomNonScreenPosition();
				(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setPos(positionPair.first, positionPair.second);
				(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setImageWithReference(ih[2]);
				(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setVel(0, 0);
				(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->drag = 1;
				(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->diameter = 35;

				/*
				e.	One NPC behaviour makes it static but launches projectiles
				*/
			}
			else if (temp == 3) {
				// goFrog yourself!
				newlistofobjects->push(new goFrog(ph, goPlayer));
				myPair positionPair = randomNonScreenPosition();
				(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setPos(positionPair.first, positionPair.second);
				(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setImageWithReference(ih[2]);
			}
			else if (temp == 4) {															// 4d	A powerup that increases either the speed of the linear attack
				// Upgrade!
				newlistofobjects->push(new goUpgrade(ph, goPlayer, playerLevelNew));
				myPair positionPair = randomNonScreenPosition();
				(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setPos(positionPair.first, positionPair.second);
				(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setImageWithReference(ih[5]);

			}
			else if (temp == 5) {
				// goBoss!
				newlistofobjects->push(new goBoss(ph, goPlayer));
				myPair positionPair = randomNonScreenPosition();
				(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setPos(positionPair.first, positionPair.second);
				(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setImageWithReference(ih[0]);

			}
		}

		// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //
																																										// ~MAJOR:	Spawning Checks().
		for (size_t i = 0; i < newlistofobjects->getCurrentSize(); i++) {			// Go through every GO in the vector.




			if ((*newlistofobjects)[i]->health == -1) {		// If it is dead...
				continue;									// ...It should be inert.

			}
			/*if ((*newlistofobjects)[i]->isSpawning) {
				std::cout << "Found a spawning object!" << std::endl;
				createObjectfromObject((*newlistofobjects)[i]);
			}*/

			if ((*newlistofobjects)[i]->getType() == "goTower") {
				/*
				e.	One NPC behaviour makes it static but launches projectiles
				*/
				if ((*newlistofobjects)[i]->isSpawning == true) {

					(*newlistofobjects)[i]->isSpawning = false;			// This needs to go at the top.

					newlistofobjects->push(new goTowerBullet(ph, goPlayer));
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setPos((*newlistofobjects)[i]->xpos, (*newlistofobjects)[i]->ypos);					// Make it at the creator's position.
					(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setImageWithReference(ih.getSpriteRef(0));	//

				}
			}
		}
		/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
																																										// ~MAJOR:	Player Shooting().
		
		// 3c	Hero projectiles vs NPCs
		// 4a	A linear attack that targets closest NPC (has cooldown) – the attack runs automatically all the time 

		if (loopsBeforePlayersShootingCounter >= loopsBeforePlayersShooting) {

			loopsBeforePlayersShootingCounter = 0;					// reset the counter.
			whatGOisClosestToThePlayer = -1;					// Find the nearest appropriate target.
			int currentMinimunDistance = 9990;

			for (size_t i = 0; i < newlistofobjects->getCurrentSize(); i++) {			// Go through every GO in the vector.

				if ((*newlistofobjects)[i]->health == -1) {		// If it is dead...
					continue;									// ...It should be inert.
				}
				if ((*newlistofobjects)[i]->getType() == "GameObject") continue;
				if ((*newlistofobjects)[i]->getType() == "goHomingBullet") continue;

				myPair fastDistanceBetween = (*newlistofobjects)[0]->coords_getDistanceAbsolute(*(*newlistofobjects)[i]);
				if (fastDistanceBetween.first + fastDistanceBetween.second < currentMinimunDistance) {
					whatGOisClosestToThePlayer = i;
					currentMinimunDistance = fastDistanceBetween.first + fastDistanceBetween.second;
				}
			}
			if (whatGOisClosestToThePlayer == -1)		// If there were no enemies, dont bother shooting.
			{
				continue;
			}


			// New, homing bullet creation.
			newlistofobjects->push(new goHomingBullet(ph, *(*newlistofobjects)[whatGOisClosestToThePlayer]));	// Create homing bullet here.
			(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setPos(goPlayer.xpos, goPlayer.ypos);
			(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setImageWithReference(ih[3]);
			(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->setVel(goPlayer.xvel + ((rand() % 5)), goPlayer.yvel + ((rand() % 5)));
			(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->drag = 1;
			(*newlistofobjects)[newlistofobjects->getCurrentSize() - 1]->diameter = 35;
		}


		/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
																																										// ~MAJOR:	Upgrade checks().

		if (playerLevelNew != playerLevelOld) {
			playerLevelOld = playerLevelNew;

			std::cout << "Upgrading to level";


			goPlayer.health++;						// Restore some health.
			loopsBeforePlayersShooting -= 90;		// Lower the amount of time between shots.

			switch (playerLevelNew) {
			case 2:
				std::cout << "2!" << std::endl;
				break;

			case 3:
				std::cout << "3!" << std::endl;
				break;

			case 4:
				std::cout << "4!" << std::endl;
				break;
			}
		}


		/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
																																										// ~MAJOR:	Update().
		if (!canvas.keyPressed(VK_SPACE)) {										// Check that we aren't pausing using space.
			for (size_t i = 0; i < newlistofobjects->getCurrentSize(); i++) {

				if ((*newlistofobjects)[i]->health == -1) {		// If it is dead...
					continue;									// ...It should be inert.
				}


				(*newlistofobjects)[i]->update();							// Update it using it's behavior.

			}
		}
		//std::cout << "updated() finshed successfully!" << std::endl;																				
		/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
																																										// ~MAJOR:	Collisions().
		for (size_t i = 0; i < newlistofobjects->getCurrentSize(); i++) {							// Go through each object.

			if ((*newlistofobjects)[i]->health == -1) {		// If it is dead...
				continue;									// ...It should be inert.
			}

			bool hasCollided = false;																// Get a boolean to see if it has collided at least once.

			for (size_t j = 0; j < newlistofobjects->getCurrentSize(); j++) {						// Go through every other object.

				if (i != j) {																		// Check itsn't colliding with itself
					if ((*newlistofobjects)[i]->isColliding(*(*newlistofobjects)[j])) {		// if it is touching...
						hasCollided = true;															// Note it has collided.
						(*newlistofobjects)[j]->colors[0] = 255;		// mark the other object	// Mark it with a color
						//std::cout << i << " collided with " << j << std::endl;
					}
				}
			}
			(*newlistofobjects)[i]->colors[0] = hasCollided ? 255 : 0;
		}
		/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
																																										// ~MAJOR:	New Paint().
		//std::cout << "new paint() started!";					
		// 

		//paintTerrainSpritelist(canvas, trh);
		//paintAllTerrainFromFile(canvas, trh);
		paintAllTerrainFromFileAtLocation(canvas, trh, WINDOW_X / 32, WINDOW_Y / 32, (WINDOW_WIDTH + WINDOW_X) / 32, (WINDOW_Y + WINDOW_HEIGHT) / 32);		// Divided by 32 cause that how wide the tiles are



		//ph.drawGrid(1, 1, TOTAL_WIDTH * 1, TOTAL_HEIGHT * 1, 10, 10, 110, canvas);											// Show the world's bounds in BLUE
		//ph.drawFilledCircle(middleofworld[0], middleofworld[1], 50, 0, 0, 150, canvas);					// Blue circle,		center of the world.
		//ph.drawFilledRectangle(0, 0, 50, 50, 0, 0, 150, canvas);				// Blue Rectangle,	topleft of the world.	


		//ph.drawGrid(WINDOW_X, WINDOW_Y, WINDOW_WIDTH * 1, WINDOW_HEIGHT * 1, 110, 10, 10, canvas);								// Show the window's bounds in RED.
		//ph.drawFilledCircle(WINDOW_X + WINDOW_WIDTH / 2, WINDOW_Y + WINDOW_HEIGHT / 2, 40, 100, 0, 0, canvas);					// Red circle,		center of the window.
		//ph.drawFilledRectangle(WINDOW_X, WINDOW_Y, 40, 40, 100, 0, 0, canvas);				// Red Rectangle,	topleft of the window.




		for (size_t i = 0; i < newlistofobjects->getCurrentSize(); i++) {

			if ((*newlistofobjects)[i]->health == -1) {		// If it is dead...
				continue;									// ...It should be inert.
			}


			int windowTop = WINDOW_Y + 1;						// Get the dimensions of the window.
			int windowBottom = WINDOW_Y + WINDOW_HEIGHT - 1;
			int windowLeft = WINDOW_X + 1;
			int windowRight = WINDOW_X + WINDOW_WIDTH - 1;

			if ((*newlistofobjects)[i]->xpos >= windowLeft && (*newlistofobjects)[i]->xpos <= windowRight) {			// Check if the object is in the window.
				if ((*newlistofobjects)[i]->ypos >= windowTop && (*newlistofobjects)[i]->ypos <= windowBottom) {
					(*newlistofobjects)[i]->paint(canvas);
				}
			}
		}
		//std::cout << "\new painted() finshed successfully!" << std::endl;
		/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */














		// New Frame Check

		auto timeCurrentTime = std::chrono::high_resolution_clock::now() - timeStartTime;
		auto timeElapsedTime = timeCurrentTime - timePreviousTime;
		//std::cout << "timeCurrentTime.count() - timePreviousTime.count()  = timeElapsedTime.count():\t\t\t";
		//std::cout << timeCurrentTime.count() << " - " << timePreviousTime.count() << " = " << timeElapsedTime.count() << "?" << std::endl;
		//std::cout << "FRAMELENGTH_NANOS -  timeElapsedTime.count()  = sleepfor(x):\t\t\t";
		//std::cout << FRAMELENGTH_NANOS << " - " << timeElapsedTime.count() << " = " << FRAMELENGTH_NANOS - timeElapsedTime.count() << "?" << std::endl;
		//ph.writeString(1000, 10, 20, std::to_string(FRAMELENGTH_NANOS - timeElapsedTime.count()), canvas);

		if (FRAMELENGTH_NANOS > timeElapsedTime.count()) {
			//std::this_thread::sleep_for(std::chrono::milliseconds(FRAMELENGTH_NANOS > timeElapsedTime.count()));		// Wait the extra time.
		}
		if (timeNumberOfLoops % 60 == 0) {
			std::cout << "Running quickly, slowing the frame rate for consistancy." << std::endl;

		}































		//auto timeTotalElapsed = std::chrono::high_resolution_clock::now(); 	// Get the new, total time elapsed in long.
		//auto timeElapsedSinceLastFrame = timePreviousFramesTime - timePreviousFramesTime;

		//std::cout << timeTotalElapsed.time_since_epoch().count()  << " - ";
		//std::cout << timeElapsedSinceLastFrame.time_since_epoch().count()  << " > 16 = ";
		//std::cout << (((timeTotalElapsed.time_since_epoch().count()-timeStartTime.time_since_epoch().count()) - timeSinceLastFrame.time_since_epoch().count() - timeStartTime.time_since_epoch().count()) > 16) << std::endl;



		//std::cout << "EACH_FRAME (" << EACH_FRAME << ") - ";
		//std::cout << "timeElapsedSinceLastFrame (" << timeElapsedSinceLastFrame.count() << ") = " << EACH_FRAME - timePreviousFramesTime.count() << std::endl;

		//if (timeTotalElapsed.time_since_epoch().count() - timePreviousFramesTime.time_since_epoch().count() > 16)
		//{
		//	std::this_thread::sleep_for(std::chrono::milliseconds(EACH_FRAME - timeElapsedSinceLastFrame.count()));		// Wait the extra time.
		//}

		// Beta Ending time.


		//std::cout << "[timeElapsedTime]" << timeElapsedTime << std::endl;


		//if (timeElapsedTime < EACH_FRAME) {															// If MORE that 1666 milis has passed...
		//	std::this_thread::sleep_for(std::chrono::milliseconds(EACH_FRAME - timeElapsedTime));		// Wait the extra time.
		//}																							// If MORE than 1666 milis has passed...
		//else { /* Don't wait, so do nothing here! */ }													// Move on!


		//if (timeNumberOfLoops % 60 == 0) {
		//	ph.drawFilledHeart(10, 10, 10, canvas);
		//	std::cout << "Full 60 loop no." << timeNumberOfLoops/60 << std::endl;
		//}

		/*if (elapsed < FRAME_DELAY)	std::this_thread::sleep_for(std::chrono::milliseconds(FRAME_DELAY - elapsed));
		fpsFrameCounter += 1;
		fpsTimeCounter += elapsed;
		if (fpsFrameCounter == 60) {
			std::cout << "[fpsTimeCounter]" << fpsTimeCounter << std::endl;
			std::cout << newlistofobjects->getCurrentSize() << std::endl;
			std::cout << " " << std::endl;
			fpsFrameCounter = 0;
			fpsTimeCounter = 0;
		}*/

		if (loopsBeforePlayersShootingCounter < loopsBeforePlayersShooting) {
			loopsBeforePlayersShootingCounter++;
		}
		// increase the loops between shots the player can take.


		timeNumberOfLoops++;			// Show that the number of loops has increased.
		canvas.present();
		timePreviousTime = std::chrono::high_resolution_clock::now() - timeStartTime;		// Set the time, so you know how much time have passed between this frame and the next frame.
	}

	canvas.clear();

	return 0;
}
