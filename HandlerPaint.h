#pragma once
#include "GamesEngineeringBase.h"
#include <random>	// Faster, Better random number generator.  Even if it is SCARILY close to mt1999.


class PaintHandler {
public:
	GamesEngineeringBase::Window& c;
	// Orinarilly, you cannot have a class-pointer here, as classes REALLY want to have a real class.
	// As such, you must use an Initializer list when creating it, which looks like as follows:
	//		example(int exampleint, class exampleclass) : int(exampleint), class(exampleclass){}
	int WIDTH;
	int HEIGHT;

	PaintHandler(GamesEngineeringBase::Window& canvas, const int& windowWidth, const int& windowHeight)
		: c(canvas), WIDTH(windowWidth), HEIGHT(windowHeight) {
	}

	void safeDraw(int x, int y, int pixelAlpha, unsigned char r, unsigned char g, unsigned char b, GamesEngineeringBase::Window& c) {
		if (x >	c.getWidth() - 1) { return; }		// Abort if the pixel is to the right of the window.
		if (y > c.getHeight() - 1) { return; }		// Abort if the pixel is below the window.
		if (x <= 0)				{ return; }		// abort if the pxiel is to the left of the window.
		if (y <= 0)				{ return; }		// Abort if the pixel is above the window.
		if (pixelAlpha == 0)	{ return; }		// Abort if the pixel has an alpha level.
		else c.draw(x, y, r, g, b);
	}

	// THIS ONED IS VERT IMPORTANT!
	// If you try to draw outside the screen, the program will crash.

	void drawSprite(GamesEngineeringBase::Image img, int positionx, int positiony, GamesEngineeringBase::Window& c) {
		for (unsigned int i = 0; i < img.width; i++) {
			for (unsigned int j = 0; j < img.height; j++) {
				safeDraw(i, j, img.alphaAt(i, j), img.at(i, j)[0], img.at(i, j)[1], img.at(i, j)[2], c);
			}
		}
	}

	void createNoiseColor(GamesEngineeringBase::Window& c) {
		for (int i = 0; i < WIDTH * HEIGHT; i++) {
			c.draw(i, rand() % 256, rand() % 256, rand() % 256);
			//safeDraw may be nessecary after the TOTAL|WINDOW divide.
		}
		// Create random colored noise.
		// This can be c.draw, as it used the coords for the WIDTH & HEIGHT, and nothing more.
	}



	void createNoiseGray(GamesEngineeringBase::Window& c) {

		std::mt19937 rng(std::random_device{}()); // Mersenne Twister random number generator.
		std::uniform_int_distribution<int> dist(0, 255);

		for (int y = 0; y < HEIGHT; ++y) {									// EXAMPLE TO CHECK WITH KURT OR TOM!!!
			for (int x = 0; x < WIDTH; ++x) {									// const unsigned int WIDTH = 1280; const unsigned int HEIGHT = 720;
				unsigned char grey = static_cast<unsigned char>(dist(rng));		// is it faster to use WIDTH or &WIDTH, or doesn't it matter?
				//c.draw(x, y, grey, grey, grey);
				safeDraw(x, y, 1, grey, grey, grey, c);
			}
		}
		// Create white noise.
		// This has a number of speed improvements.
	}

	void drawFilledRectangle(int x, int y, int w, int h, unsigned char r, unsigned char g, unsigned char b, GamesEngineeringBase::Window& c) {
		for (int i = x; i < x + w; i++) {
			for (int j = y; j < y + h; j++) {
				safeDraw(i, j, 1, r, g, b, c);
				//c.draw(i, j, r, g, b);
			}
		}
		// Draw a filled rectangle at (x,y) with width w and height h and color (r,g,b).
	}

	void drawHollowRect(int x, int y, int w, int h, unsigned char r, unsigned char g, unsigned char b, GamesEngineeringBase::Window& c) {
		//for (int i = x; i < x + w; i++) {
		//	safeDraw(i, y, 0, r, g, b, c);
		//	safeDraw(i, y + h -1, 0, r, g, b, c);

		///*	c.draw(i, y, r, g, b);
		//	c.draw(i, y + h - 1, r, g, b);*/
		//}
		//for (int j = y; j < y + h; j++) {
		//	safeDraw(x, j, 0, r, g, b, c);
		//	safeDraw(x+w-1, j, 0, r, g, b, c);

		//	/*c.draw(x, j, r, g, b);
		//	c.draw(x + w - 1, j, r, g, b);*/
		//}

		//for (int i = 0; i < h; i++) {
		//	for (int j = 0; j < w; j++) {
		//		// Print '*' at borders, space elsewhere
		//		if (i == 0 || i == h - 1 || j == 0 || j == w - 1) {
		//			safeDraw(x+i, y+j, 1, 222, 222, 222, c);
		//		}
		//	}
		//}
		// Draw a hollow rectangle at (x,y) with width w and height h and color (r,g,b).


		for (int i = 0; i < w; i++) {
			safeDraw(x + i, y, 1, r, g, b, c);       // top line
		}
		for (int i = 0; i < w; i++) {
			safeDraw(x + i, y + h, 1, r, g, b, c);   // bottom line
		}
		for (int i = 0; i < h; i++) {
			safeDraw(x, y + i, 1, r, g, b, c);       // left line
		}
		for (int i = 0; i < h; i++) {
			safeDraw(x + w, y + i, 1, r, g, b, c);   // right line
		}
	}

	void drawGrid(int x, int y, int w, int h, unsigned char r, unsigned char g, unsigned char b, GamesEngineeringBase::Window& c) {
		const int rows = 10;
		const int cols = 10;

		int cellWidth = w / cols;
		int cellHeight = h / rows;

		for (int row = 0; row < rows; ++row) {
			for (int col = 0; col < cols; ++col) {
				int cellX = x + col * cellWidth;
				int cellY = y + row * cellHeight;

				// Draw rectangle at (cellX, cellY) with cellWidth and cellHeight
				drawHollowRect(cellX, cellY, cellWidth, cellHeight, r, g, b, c);
			}
		}
	}


	void drawFilledCircle(int centerX, int centerY, int diameter, unsigned char r, unsigned char g, unsigned char b, GamesEngineeringBase::Window& c) {
		for (int y = -diameter; y <= diameter; y++) {
			for (int x = -diameter; x <= diameter; x++) {
				if (x * x + y * y <= diameter * diameter) {
					safeDraw(centerX + x, centerY + y, 1, r, g, b, c);
					//c.draw(centerX + x, centerY + y, r, g, b);
				}
			}
		}
		// Draw a filled circle at (centerX, centerY) with the given diameter and color (r,g,b).
	}

	void drawHollowCircle(int centerX, int centerY, int diameter, unsigned char r, unsigned char g, unsigned char b, GamesEngineeringBase::Window& c) {
		for (int angle = 0; angle < 360; angle++) {
			int x = static_cast<int>(diameter * cos(angle * 3.14159 / 180));
			int y = static_cast<int>(diameter * sin(angle * 3.14159 / 180));
			safeDraw(centerX + x, centerY + y, 1, r, g, b, c);

			//c.draw(centerX + x, centerY + y, r, g, b);
		}
		// Draw a hollow circle at (centerX, centerY) with the given diameter and color (r,g,b).
	}

	void drawHollowHeart(int x, int y, int size, GamesEngineeringBase::Window& c) {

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
			drawFilledRectangle(x + heartArray[i][0] * size, y + heartArray[i][1] * size, size, size, 255, 0, 0, c);
		}
	}

	void drawFilledHeart(int x, int y, int size, GamesEngineeringBase::Window& c) {

		int heartArray[8][4] = {
			{1,0,2,1}, // top left
			{0,1,4,4}, // left big
			{6,0,2,1}, // top right
			{5,1,4,4}, // right big 
			{4,2,1,3}, // center middle
			{1,5,7,1}, // bottom row 1
			{2,6,5,1}, // bottom row 2
			{3,7,3,1}  // bottom row 3

		};
		for (int i = 0; i < 8; i++) {
			drawFilledRectangle(x + heartArray[i][0] * size, y + heartArray[i][1] * size, heartArray[i][2] * size, heartArray[i][3] * size, 255, 0, 0, c);
			//drawFilledRectangle(x + heartArray[i][0] * size, y + heartArray[i][1] * size, heartArray[i][2] * size, heartArray[i][3]*size, 255, 0, 0, c);
		}
	}

	void spreadingPixels(int r, int g, int b, GamesEngineeringBase::Window& c) {
		// Start in roughly the middle of the screen, and spread outwards.
		std::vector<std::pair<int, int>> positions;
		// Get  a random position in the middle of the screen.
		positions.push_back(std::make_pair(WIDTH / 2, HEIGHT / 2));


	}

	void writeChar(int x, int y, int size, char cha, GamesEngineeringBase::Window& c) {
		int zeroArray[4][4] = {
		{0,0,5,1},   // top bar
		{0,1,1,3},   // left side
		{4,1,1,3},   // right side
		{0,4,5,1},   // bottom bar
		};
		int oneArray[1][4] = {
		{2,0,1,5}  // vertical bar
		};
		int twoArray[5][4] = {
		{0,0,5,1},   // top bar
		{4,1,1,1},   // top right
		{0,2,5,1},   // middle bar
		{0,3,1,1},   // bottom left
		{0,4,5,1}    // bottom bar
		};
		int threeArray[5][4] = {
		{0,0,4,1},   // top bar
		{4,1,1,1},   // top right
		{1,2,3,1},   // middle bar
		{4,3,1,1},   // bottom right
		{0,4,4,1}    // bottom bar
		};
		int fourArray[3][4] = {
		{0,0,1,3},   // left vertical
		{1,2,3,1},   // middle bar
		{4,0,1,5},   // right vertical
		};
		int fiveArray[5][4] = {
		{0,0,5,1},   // top bar
		{0,1,1,1},   // top left
		{0,2,4,1},   // middle bar
		{4,3,1,1},   // bottom right
		{0,4,4,1}    // bottom bar
		};
		int sixArray[5][4] = {
		{1,0,3,1},   // top bar
		{0,1,1,3},   // left vertical
		{1,2,3,1},   // middle bar
		{4,3,1,1},   // bottom right
		{1,4,3,1}    // bottom bar
		};
		static int sevenArray[2][4] = {
		{0,0,5,1},   // top bar
		{4,1,1,4},   // right vertical
		};
		const int eightArray[6][4] = {
		{1,0,3,1},   // top bar
		{0,1,1,3},   // left vertical
		{4,1,1,3},   // right vertical
		{1,2,3,1},   // middle bar
		{1,4,3,1},   // bottom bar
		{2,2,1,1}    // center pixel (optional for style)
		};
		static const int nineArray[5][4] = {
		{1,0,3,1},   // top bar
		{0,1,1,1},   // top left
		{4,1,1,3},   // right vertical
		{1,2,3,1},   // middle bar
		{1,4,3,1}    // bottom bar
		};

		switch (cha) {
		case '0':
			for (int i = 0; i < 4; i++) {
				drawFilledRectangle(x + zeroArray[i][0] * size, y + zeroArray[i][1] * size,
					zeroArray[i][2] * size, zeroArray[i][3] * size,
					255, 255, 0, c);
			}
			break;
		case '1':
			for (int i = 0; i < 1; i++) {
				drawFilledRectangle(x + oneArray[i][0] * size, y + oneArray[i][1] * size,
					oneArray[i][2] * size, oneArray[i][3] * size,
					255, 255, 0, c);
			}
			break;
		case '2':
			for (int i = 0; i < 5; i++) {
				drawFilledRectangle(x + twoArray[i][0] * size, y + twoArray[i][1] * size,
					twoArray[i][2] * size, twoArray[i][3] * size,
					255, 255, 0, c);
			}
			break;
		case '3':
			for (int i = 0; i < 5; i++) {
				drawFilledRectangle(x + threeArray[i][0] * size, y + threeArray[i][1] * size,
					threeArray[i][2] * size, threeArray[i][3] * size,
					255, 255, 0, c);
			}
			break;
		case '4':
			for (int i = 0; i < 3; i++) {
				drawFilledRectangle(x + fourArray[i][0] * size, y + fourArray[i][1] * size,
					fourArray[i][2] * size, fourArray[i][3] * size,
					255, 255, 0, c);
			}
			break;
		case '5':
			for (int i = 0; i < 5; i++) {
				drawFilledRectangle(x + fiveArray[i][0] * size, y + fiveArray[i][1] * size,
					fiveArray[i][2] * size, fiveArray[i][3] * size,
					255, 255, 0, c);
			}
			break;
		case '6':
			for (int i = 0; i < 5; i++) {
				drawFilledRectangle(x + sixArray[i][0] * size, y + sixArray[i][1] * size,
					sixArray[i][2] * size, sixArray[i][3] * size,
					255, 255, 0, c);
			}
			break;
		case '7':
			for (int i = 0; i < 2; i++) {
				drawFilledRectangle(x + sevenArray[i][0] * size, y + sevenArray[i][1] * size,
					sevenArray[i][2] * size, sevenArray[i][3] * size,
					255, 255, 0, c);
			}
			break;
		case '8':
			for (int i = 0; i < 6; i++) {
				drawFilledRectangle(x + eightArray[i][0] * size, y + eightArray[i][1] * size,
					eightArray[i][2] * size, eightArray[i][3] * size,
					255, 255, 0, c);
			}
			break;
		case '9':
			for (int i = 0; i < 5; i++) {
				drawFilledRectangle(x + nineArray[i][0] * size, y + nineArray[i][1] * size,
					nineArray[i][2] * size, nineArray[i][3] * size,
					255, 255, 0, c);
			}
			break;
		default:
			//std::cout << "Unsupported character: " << cha << std::endl;		// Requires <iostream>
			break;
		}
	}

	void writeString(int x, int y, int size, const std::string& input, GamesEngineeringBase::Window& c) {
		int howFarAlongIsTheText = 0;											// Adds space between the characters.
		for (size_t i = 0; i < input.length(); i++) {							// For every character in the string...
			writeChar(x + howFarAlongIsTheText, y, size, input[i], c);	// ...print out the character...
			howFarAlongIsTheText += size * 7;										// ...and add the space between each letter.
		}

	}


	void drawVector(int xOrigin, int yOrigin, int numberOfPoints, int coordData[][2], bool drawFromLastPoint[],
		float scale, unsigned char r, unsigned char g, unsigned char b, GamesEngineeringBase::Window& c) {

		for (int i = 1; i < numberOfPoints; ++i) {
			if (drawFromLastPoint[i]) {

				int x0 = static_cast<int>(coordData[i - 1][0] * scale) + xOrigin;
				int y0 = static_cast<int>(coordData[i - 1][1] * scale) + yOrigin;
				int x1 = static_cast<int>(coordData[i][0] * scale) + xOrigin;
				int y1 = static_cast<int>(coordData[i][1] * scale) + yOrigin;

				// Bresenham's line algorithm
				int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
				int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
				int err = dx + dy, e2;

				while (true) {
					safeDraw(x0, y0, 1, r, g, b, c);
					if (x0 == x1 && y0 == y1) break;
					e2 = 2 * err;
					if (e2 >= dy) { err += dy; x0 += sx; }
					if (e2 <= dx) { err += dx; y0 += sy; }
				}
			}
		}
	}
};
