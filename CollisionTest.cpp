#include "GamesEngineeringBase.h"
#include <iostream>

const int unsigned WIDTH = 1920;
const int unsigned HEIGHT = 1280;

void safeDraw(unsigned int xpos, unsigned int ypos, unsigned char r, unsigned char g, unsigned char b, GamesEngineeringBase::Window& c) {

	if (xpos >= 0 && ypos >= 0 && xpos < c.getWidth() && ypos < c.getHeight()) {
		c.draw(xpos, ypos, r, g, b);
	}

}

void drawFilledRect(int x, int y, int w, int h, unsigned char r, unsigned char g, unsigned char b, GamesEngineeringBase::Window& c) {
	for (int i = x; i < x + w; i++) {
		for (int j = y; j < y + h; j++) {
			safeDraw(i, j, r, g, b, c);
			//c.draw(i, j, r, g, b);
		}
	}
	// Draw a filled rectangle at (x,y) with width w and height h and color (r,g,b).
}

void drawFilledCirc(int centerX, int centerY, int diameter, unsigned char r, unsigned char g, unsigned char b, GamesEngineeringBase::Window& c) {
	for (int y = -diameter; y <= diameter; y++) {
		for (int x = -diameter; x <= diameter; x++) {
			if (x * x + y * y <= diameter * diameter) {
				safeDraw(centerX + x, centerY + y, r, g, b, c);
				//c.draw(centerX + x, centerY + y, r, g, b);
			}
		}
	}
	// Draw a filled circle at (centerX, centerY) with the given diameter and color (r,g,b).
}

int mymax(int a, int b) {
	return (a > b) ? a : b;
}
int mymin(int a, int b) {
	return (a < b) ? a : b;
}



bool checkRectRectCollision(int x1, int y1, int w1, int h1,
	int x2, int y2, int w2, int h2) {
	return !(x1 + w1 <= x2 || x1 >= x2 + w2 ||
		y1 + h1 <= y2 || y1 >= y2 + h2);
}


bool checkCircleRectCollision(int cx, int cy, int radius,
	int rx, int ry, int rw, int rh) {
	int closestX = mymax(rx, mymin(cx, rx + rw));
	int closestY = mymax(ry, mymin(cy, ry + rh));
	int dx = cx - closestX;
	int dy = cy - closestY;
	return (dx * dx + dy * dy) <= (radius * radius);
}

bool checkCircleCircleCollision(int x1, int y1, int r1, int x2, int y2, int r2) {
	int dx = x1 - x2;
	int dy = y1 - y2;
	int distanceSquared = dx * dx + dy * dy;
	int radiusSum = r1 + r2;
	return distanceSquared <= radiusSum * radiusSum;
}


//int main() {
//	GamesEngineeringBase::Window c;
//	c.create(WIDTH, HEIGHT, "Hello World");
//
//	int xplayer1 = WIDTH / 2 + 100;
//	int yplayer1 = HEIGHT / 2;
//	int player1width = 150;		// Rectangle
//	int moveSpeed1 = 2;
//
//	int xplayer2 = WIDTH / 2 - 100;
//	int yplayer2 = HEIGHT / 2;
//	int player2width = 150;		// Circle
//	int moveSpeed2 = 2;
//
//	// Define rectangle obstacle
//	int rectX = 100;
//	int rectY = 300;
//	int rectW = 200;
//	int rectH = 200;
//
//	// Define circle obstacle
//	int circleX = 500;
//	int circleY = 300;
//	int circleRadius = 100;
//
//
//	while (true) {
//		if (c.keyPressed(VK_ESCAPE))	return 0;
//		c.clear();
//
//		int newX1 = xplayer1;		int newY1 = yplayer1;	// Player1 = Rectangle.
//		int newX2 = xplayer2;		int newY2 = yplayer2;	// Plater2 = Circle.
//
//		if (c.keyPressed(VK_UP))    newY1 -= moveSpeed1;
//		if (c.keyPressed(VK_DOWN))  newY1 += moveSpeed1;
//		if (c.keyPressed(VK_LEFT))  newX1 -= moveSpeed1;
//		if (c.keyPressed(VK_RIGHT)) newX1 += moveSpeed1;
//
//		if (c.keyPressed('W')) newY2 -= moveSpeed2;
//		if (c.keyPressed('S')) newY2 += moveSpeed2;
//		if (c.keyPressed('A')) newX2 -= moveSpeed2;
//		if (c.keyPressed('D')) newX2 += moveSpeed2;
//
//		/*****************************************//*
//			We need to preform collision checks!
//
//			
//			Player1 (Rectangle)
//				- Rectangle Object	(R -> RR)
//				- Circle Object		(R- > CR)
//				- Player2			(R -> CR)
//
//			Player2 (Circle)
//				- Rectangle Object	(C -> CR)
//				- Circle Object		(C -> CC)
//				- Player1			(C -> CR)
//
//		/*******************************************/
//
//		
//		// Check P1 collision as two rectangle collisions												
//		bool hitRect1 = checkRectRectCollision(newX1, newY1, player1width, player1width,
//			rectX, rectY, rectW, rectH);
//
//		// Check P1 collision with circle obstacle
//		bool hitCircle1 = checkCircleRectCollision(circleX, circleY, circleRadius,
//			newX1, newY1, player1width, player1width);
//
//		// Check P2 collision with rectangle obstacle
//		bool hitRect2 = checkCircleRectCollision(
//			newX2, newY2, player2width,
//			rectX, rectY, rectW, rectH);
//
//		// Check P2 collision as two circle collisions
//		bool hitCircle2 = checkCircleCircleCollision(
//			newX2, newY2, player2width,
//			circleX, circleY, circleRadius);
//
//
//		// p1 checks p2.
//		bool collidesWithPlayer1 = checkCircleRectCollision(
//			newX2, newY2, player2width,
//			xplayer1, yplayer1, player1width, player1width
//		);
//		// p2 checks p1.
//		bool hitPlayer2 = checkCircleRectCollision(
//			xplayer2, yplayer2, player2width,
//			newX1, newY1, player1width, player1width
//		);
//
//		// Player 1 movement: only move if no collision with obstacles or player 2
//		if (!hitRect1 && !hitCircle1 && !hitPlayer2) {
//			xplayer1 = newX1;
//			yplayer1 = newY1;
//		}
//
//		// Player 2 movement: only move if no collision with obstacles or player 1
//		if (!hitRect2 && !hitCircle2 && !collidesWithPlayer1) {
//			xplayer2 = newX2;
//			yplayer2 = newY2;
//		}
//
//		// Draw the players!
//		drawFilledRect(xplayer1, yplayer1, player1width, player1width, 222, 0, 0, c);
//		drawFilledCirc(xplayer2, yplayer2, player2width, 0, 0, 222, c);               // Player 2
//
//		// Draw the objects.
//		drawFilledCirc(500, 300, 100, 0, 222, 222, c);
//		drawFilledRect(100, 300, 200, 200, 222, 222, 222, c);
//
//
//
//
//
//		
//
//
//		c.present();
//	}
//
//	return 0;
//}
