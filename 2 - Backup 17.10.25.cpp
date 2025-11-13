#include "GamesEngineeringBase.h"
#include "GameObject.cpp"
#include <iostream>
#include <vector>
#include <random>	// Faster, Better random number generator.  Even if it is SCARILY close to mt1999.
#include <chrono>
#include <thread>

const unsigned int WIDTH = 1280;
const unsigned int HEIGHT = 720;

const unsigned int TARGET_FPS = 60;					// 60 frames per second.
const unsigned int FRAME_DELAY = 1000 / TARGET_FPS;	// 16 milliseconds per frame.
unsigned int fpsTimeCounter = 0;	// Stores how long it takes from frame (in either seconds or miliseconds.)
unsigned int fpsFrameCounter = 0;	// Counts the number of frames (goes from 0/1 to 60, then returns)

/***************************************************/

void GameObject::setPosRandom() {
	xpos = rand() % WIDTH;
	ypos = rand() % HEIGHT;
}
// This must be set from outside, as WIDTH and HEIGHT cannot be done in GameObject.

void GameObject::loopAroundBorders() {
	if (xpos < 0) xpos = WIDTH - 1;
	if (xpos >= WIDTH) xpos = 0;
	if (ypos < 0) ypos = HEIGHT - 1;
	if (ypos >= HEIGHT) ypos = 0;
}

void GameObject::bounceOffBorders() {
	// Bounce off the borders of the screen.
	if (xpos < 0 || xpos >= WIDTH) xvel = -xvel;
	if (ypos < 0 || ypos >= HEIGHT) yvel = -yvel;
}

/***************************************************/

void safeDraw(unsigned int x, unsigned int y, unsigned char r, unsigned char g, unsigned char b, GamesEngineeringBase::Window& c) {
	if (x > WIDTH || y > HEIGHT) return;
	c.draw(x, y, r, g, b);
}
// Draw a pixel at (x,y) with color (r,g,b), but only if it's on the screen.	
// THIS ONED IS VERT IMPORTANT!
// If you try to draw outside the screen, the program will crash.


void createNoiseColor(GamesEngineeringBase::Window& c) {
	for (int i = 0; i < WIDTH * HEIGHT; i++) {
		c.draw(i, rand() % 256, rand() % 256, rand() % 256);
	}
	// Create random colored noise.
}

void createNoiseGray(GamesEngineeringBase::Window& c) {

	std::mt19937 rng(std::random_device{}()); // Mersenne Twister random number generator.
	std::uniform_int_distribution<int> dist(0, 255);

	for (int y = 0; y < HEIGHT; ++y) {
		for (int x = 0; x < WIDTH; ++x) {
			unsigned char grey = static_cast<unsigned char>(dist(rng));
			c.draw(x, y, grey, grey, grey);
		}
	}
	// Create white noise.
	// This has a hnumber of speed improvements.
}

void drawFilledRectangle(int x, int y, int w, int h, unsigned char r, unsigned char g, unsigned char b, GamesEngineeringBase::Window& c) {
	for (int i = x; i < x + w; i++) {
		for (int j = y; j < y + h; j++) {
			safeDraw(i, j, r, g, b, c);
			//c.draw(i, j, r, g, b);
		}
	}
	// Draw a filled rectangle at (x,y) with width w and height h and color (r,g,b).
}

void drawHollowRect(int x, int y, int w, int h, unsigned char r, unsigned char g, unsigned char b, GamesEngineeringBase::Window& c) {
	for (int i = x; i < x + w; i++) {
		c.draw(i, y, r, g, b);
		c.draw(i, y + h - 1, r, g, b);
	}
	for (int j = y; j < y + h; j++) {
		c.draw(x, j, r, g, b);
		c.draw(x + w - 1, j, r, g, b);
	}
	// Draw a hollow rectangle at (x,y) with width w and height h and color (r,g,b).
}

void drawFilledCircle(int centerX, int centerY, int radius, unsigned char r, unsigned char g, unsigned char b, GamesEngineeringBase::Window& c) {
	for (int y = -radius; y <= radius; y++) {
		for (int x = -radius; x <= radius; x++) {
			if (x * x + y * y <= radius * radius) {
				safeDraw(centerX + x, centerY + y, r, g, b, c);
				//c.draw(centerX + x, centerY + y, r, g, b);
			}
		}
	}
	// Draw a filled circle at (centerX, centerY) with the given radius and color (r,g,b).
}

void drawHollowCircle(int centerX, int centerY, int radius, unsigned char r, unsigned char g, unsigned char b, GamesEngineeringBase::Window& c) {
	for (int angle = 0; angle < 360; angle++) {
		int x = static_cast<int>(radius * cos(angle * 3.14159 / 180));
		int y = static_cast<int>(radius * sin(angle * 3.14159 / 180));
		c.draw(centerX + x, centerY + y, r, g, b);
	}
	// Draw a hollow circle at (centerX, centerY) with the given radius and color (r,g,b).
}

void drawHeart(int x, int y, int size, GamesEngineeringBase::Window& c) {

	int heartArray[24][2] = {
		{1,0}, 		{2,0},		{3,1},			//	Each of these are points on the pixel art for a heart.
		{4,2},		{5,1},		{6,0},			// Be careful when setting the position and size!
		{7,0},		{8,1},		{8,2},			// If they go over the edge of the screen, the program will crash.
		{8,3},		{8,4},		{8,5},
		{7,6},		{6,7},		{5,8},
		{4,8},		{3,8},		{2,7},
		{1,6},		{0,5},		{0,4},
		{0,3},		{0,2},		{0,1}
	};
	for (int i = 0; i < sizeof(heartArray) / sizeof(heartArray[0] + 1); i++) {
		//drawFilledRectangle(x + heartArray[i][0] * 20, y + heartArray[i][1] * 20, 20, 20, 255, 0, 0, c);
		drawFilledRectangle(x + heartArray[i][0] * size, y + heartArray[i][1] * size, size, size, 255, 0, 0, c);
	}
}

void spreadingPixels(int r, int g, int b, GamesEngineeringBase::Window c) {
	// Start in roughly the middle of the screen, and spread outwards.
	std::vector<std::pair<int, int>> positions;
	// Get  a random position in the middle of the screen.
	positions.push_back(std::make_pair(WIDTH / 2, HEIGHT / 2));


}

void drawFrameCounter(unsigned int counter, GamesEngineeringBase::Window c) {
	safeDraw(1, 1, counter, 0, 0, c);
	//drawFilledRectangle(1, 1, 50, 50, counter, 0, 0, c);
	// This doesnt work, even though it really should.
}

int main() {

	GamesEngineeringBase::Window canvas;
	canvas.create(WIDTH, HEIGHT, "Hello World");
	// int Width, int Height, string window_name, float zoom, 
	// bool window_fullscreen, int window_x, int window_y



	GameObject g1;
	g1.setPos(WIDTH / 2, HEIGHT / 2);		// ¬Make this use a reference
	g1.setVel(1, 1);


	bool running = true;
	while (running) {
		auto frameStart = std::chrono::high_resolution_clock::now();
		/* ^^Starting time above to deal with framerate^^ */
		canvas.clear();


		// Play with the following functions:
		// canvas.draw(360, 240, 255, 0, 0);
		// canvas.draw(int x, int y, unisgned char r, ubisgned char g, unsigned char b);
		// draw(int pixelindex, unisgned char r, ubisgned char g, unsigned char b)



		//createNoiseColor(canvas);
		//createNoiseGray(canvas);
		//drawFilledRectangle(0, 0, WIDTH, HEIGHT, 200, 0, 200, canvas);

		drawFilledRectangle(100, 100, 100, 100, 255, 0, 255, canvas);
		drawHollowRect(250, 100, 100, 100, 0, 255, 0, canvas);
		drawFilledCircle(400, 100, 50, 0, 0, 255, canvas);
		drawHollowCircle(550, 100, 50, 255, 255, 0, canvas);
		drawHeart(350, 200, 10, canvas);

		drawFilledCircle(g1.xpos, g1.ypos, 10, g1.colors[0], g1.colors[1], g1.colors[2], canvas);
		g1.update();
		//drawFrameCounter(fpsFrameCounter, canvas);
		canvas.present();
		
		
		/* vv Ending time below to deal with the framerate vv */
		auto frameEnd = std::chrono::high_resolution_clock::now();
		auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(frameEnd - frameStart).count();

		if (elapsed < FRAME_DELAY)	std::this_thread::sleep_for(std::chrono::milliseconds(FRAME_DELAY - elapsed));
		fpsFrameCounter += 1;
		fpsTimeCounter += elapsed;
		if (fpsFrameCounter == 60) {
			std::cout << fpsTimeCounter << " miliseconds" << std::endl;
			fpsFrameCounter = 0;
			fpsTimeCounter = 0;
		}
	}
	return 0;
}

