#pragma once
#include <iostream>
#include "GamesEngineeringBase.h"
#include <fstream>

// Pragma once means that this file will only be included once in a single compilation.
// That means that if this file is included multiple times in different files, the compiler will only process it once.

//const unsigned int WIDTH = 1344;
//const unsigned int HEIGHT = 1344;


/*
	A tile-based method (composed of a number of 32x32 pixel tiles) for displaying the background (16 Marks)
	At least four different tile types (i.e. terrain types). 
	Data driven level loading, i.e. load the game world’s tiles and map from a custom file format (5 Marks)
	A version with a fixed boundary (larger than what the screen displays) (3 Marks)

*/


class TileReaderHandler {
public:
	int tileswide;                             // How many tiles across the mesh is.       (42)
	int tileshigh;                             // How many tiles down the mesh is          (42)
	int tilewidth;                             // How wide each tile is.                   (32)
	int tileheight;                            // How tall each tile is.                   (32)


	std::string lines[48];                              // Stores ALL the file's lines.
	int tileLines[42][42];                              // Stores JUST the tile csv values.
	GamesEngineeringBase::Image spritelist[24];         // Store the sprites 1.png to 23.png
	GamesEngineeringBase::Image failsprite;				// Drawn to the screen if a sprite fails to be drawn or loaded.


	TileReaderHandler() {
		readFile();
		loadSprites0to23();

	}

	void readFile() {
		std::cout << "readFile() started. " << std::endl;
		std::ifstream file("tiles.txt");                                        // create an ifstream class to read the file.
		std::string line;
		unsigned int counter = 0;

		if (file.is_open()) {                                                   // Get all the files and store a copy in lines.
			while (std::getline(file, line)) {
				lines[counter] = line;
				//std::cout << lines[counter] << std::endl;  // THIS PRINTS OUT EVERY LINE IN THE FILE! Only use for checking what you're reading.
				counter++;
			}
			file.close();
		}
		else {
			std::cerr << "Unable to open file." << std::endl;
			exit(0);
		}
		tileswide = extractMajorValues(0);          // How many tiles in each row.
		tileshigh = extractMajorValues(1);          // How many tiles in a column.
		tilewidth = extractMajorValues(2);          // 32px wide.
		tileheight = extractMajorValues(3);         // 32px wide.

		std::cout << "tileswide: " << tileswide << ", tileshigh: " << tileshigh << ", tilewidth: " << tilewidth << ", tilesheight: " << tileheight << ", " << std::endl;

		for (int i = 0; i < 42; i++) {
			readSingleFileLine(i + 6, i);
		}
		std::cout << "readFile() ended. " << std::endl;

	}

	int extractMajorValues(int index) {
		std::cout << "	extractMajorValues() started. " << std::endl;

		size_t spacePos = lines[index].find(' ');
		int value = std::stoi(lines[index].substr(0, spacePos));

		//std::cout << "Extracted value: " << value << std::endl;
		std::cout << "	extractMajorValues() ended, returning: " << value << std::endl;

		return value;

	}

	void readSingleFileLine(int whatLineToRead, int whatAddressToStoreAt) {
		//std::cout << "		readSingleFileLine() started. " << std::endl;

		//std::cout << "readSingleFileLine(" << whatLineToRead <<") started." << std::endl;


		// Count how many numbers (commas + 1)
		int count = 0;

		std::string temp;

		for (int i = 0; lines[whatLineToRead][i] != '\0'; i++) {                                         // '\0' is the null termination character ( marks the end of the string. )

			if (lines[whatLineToRead][i] == ',') {                                                       // If there is a comma...

				tileLines[whatAddressToStoreAt][count] = std::stoi(temp);                                // Get the tempory string you have been making. ( "0", "7", "13", etc.) 
				std::cout << temp << ", ";                                                              // Convert it int and put it in tileLines.

				temp = "";                                                                              // Empty the temp string.
				count++;                                                                                // Increase the counter by one.
			}
			else {                                                                                  // If there isnt a comma yet...
				temp += lines[whatLineToRead][i];                                                                // ...Add the current part of the string to a temporary string
			}
		}
		//std::cout << "		readSingleFileLine() ended. " << std::endl;

		/*std::cout << std::endl;
		std::cout << std:: endl << "Count: " << count << "\t\t ";
		std::cout << tileLines[whatAddressToStoreAt][0] << " +  "  << tileLines[whatAddressToStoreAt][1] << " = " << tileLines[whatAddressToStoreAt][0] + tileLines[whatAddressToStoreAt][1] << std::endl;*/
	}

	void loadSprites0to23() {
		std::cout << "loadSprites0to23() started. " << std::endl;

		//spritelist[0].load("resources/0new.png");			// Seeing that paint() take lots of time, I attemped to create trimmed tiles, with reduced "bit depths" (from 24 to 2), but wouldn't run.
		spritelist[0].load("resources/0.png");
		spritelist[1].load("resources/1.png");
		spritelist[2].load("resources/2.png");
		spritelist[3].load("resources/3.png");
		spritelist[4].load("resources/4.png");
		spritelist[5].load("resources/5.png");
		spritelist[6].load("resources/6.png");
		spritelist[7].load("resources/7.png");
		spritelist[8].load("resources/0.png");
		spritelist[9].load("resources/0.png");
		spritelist[10].load("resources/10.png");
		spritelist[11].load("resources/11.png");
		spritelist[12].load("resources/12.png");
		spritelist[13].load("resources/13.png");
		spritelist[14].load("resources/14.png");
		spritelist[15].load("resources/15.png");
		spritelist[16].load("resources/16.png");
		spritelist[17].load("resources/17.png");
		spritelist[18].load("resources/18.png");
		spritelist[19].load("resources/19.png");
		spritelist[20].load("resources/20.png");
		spritelist[21].load("resources/21.png");
		spritelist[22].load("resources/22.png");
		spritelist[23].load("resources/23.png");


		std::cout << "loadSprites0to23() ended. " << std::endl;
	}

	void paintAllTilesTest(GamesEngineeringBase::Window& canvas) {
		std::cout << "paintAllTilesTest() started. " << std::endl;

		// Row 0
		paintLocal(0, 0, spritelist[0], canvas);
		paintLocal(32, 0, spritelist[1], canvas);
		paintLocal(64, 0, spritelist[2], canvas);
		paintLocal(96, 0, spritelist[3], canvas);
		paintLocal(128, 0, spritelist[4], canvas);
		paintLocal(160, 0, spritelist[5], canvas);

		// Row 1
		paintLocal(0, 32, spritelist[6], canvas);
		paintLocal(32, 32, spritelist[7], canvas);
		paintLocal(64, 32, spritelist[8], canvas);
		paintLocal(96, 32, spritelist[9], canvas);
		paintLocal(128, 32, spritelist[10], canvas);
		paintLocal(160, 32, spritelist[11], canvas);

		// Row 2
		paintLocal(0, 64, spritelist[12], canvas);
		paintLocal(32, 64, spritelist[13], canvas);
		paintLocal(64, 64, spritelist[14], canvas);
		paintLocal(96, 64, spritelist[15], canvas);
		paintLocal(128, 64, spritelist[16], canvas);
		paintLocal(160, 64, spritelist[17], canvas);

		// Row 3
		paintLocal(0, 96, spritelist[18], canvas);
		paintLocal(32, 96, spritelist[19], canvas);
		paintLocal(64, 96, spritelist[20], canvas);
		paintLocal(96, 96, spritelist[21], canvas);
		paintLocal(128, 96, spritelist[22], canvas);

		std::cout << "paintAllTilesTest() started. " << std::endl;

	}

	void paintLocal(int xpos, int ypos, GamesEngineeringBase::Image& sprite, GamesEngineeringBase::Window& c) {
		std::cout << "	paintLocal() started. " << std::endl;
		for (unsigned int i = 0; i < sprite.width; i++) {
			for (unsigned int j = 0; j < sprite.height; j++) {
				if (xpos + i > c.getWidth() || ypos + j > c.getHeight()) {}
				else if (sprite.alphaAt(i, j) > 0) {
					c.draw(xpos + i, ypos + j, sprite.at(i, j));																// Draw from the top left pos.
					//c.draw(xpos + i - (sprite.width/2), ypos + j - (sprite.height/2), sprite.at(i, j));				// Draw from the center.			// Has a problem with going OOB


					// This has it's own version of safedraw
					// Though it might need to check if the sprite is outside the camera so it doesnt need to be rendered?
				}
			}
		}
		std::cout << "	paintLocal() ended. " << std::endl;
	}
};

void static paintstatic(int xpos, int ypos, GamesEngineeringBase::Image& sprite, GamesEngineeringBase::Window& c) {
	//std::cout << "	paintstatic() started. " << std::endl;
	for (unsigned int i = 0; i < sprite.width; i++) {
		for (unsigned int j = 0; j < sprite.height; j++) {
			if (xpos + i < 0 || ypos + j < 0) { continue; }					// Abort if it's over the top.
			if (xpos + i >= c.getWidth() || ypos + j >= c.getHeight()) { continue; }		// Abort if it's under the bottom.
			else if (sprite.alphaAt(i, j) > 0) {						// Abort if it's has an alpha value.
				c.draw(xpos + i, ypos + j, sprite.at(i, j));		// Draw from the top left pos.
			}
		}
	}
}


void static paintstaticAtLocation(int xpos, int ypos, GamesEngineeringBase::Image& sprite, GamesEngineeringBase::Window& c) {
	//std::cout << "	paintstatic() started. " << std::endl;
	for (unsigned int i = 0; i < sprite.width; i++) {
		for (unsigned int j = 0; j < sprite.height; j++) {
			if (xpos + i < 0 || ypos + j < 0) { continue; }					// Abort if it's over the top.
			if (xpos + i >= c.getWidth() || ypos + j >= c.getHeight()) { continue; }		// Abort if it's under the bottom.
			else if (sprite.alphaAt(i, j) > 0) {						// Abort if it's has an alpha value.
				c.draw(xpos + i, ypos + j, sprite.at(i, j));		// Draw from the top left pos.
			}
		}
	}
}

void static paintTerrainSpritelist(GamesEngineeringBase::Window& canvas, TileReaderHandler& mm) {
	{
		// Row 0
		paintstatic(0, 0, mm.spritelist[0], canvas);
		paintstatic(32, 0, mm.spritelist[1], canvas);
		paintstatic(64, 0, mm.spritelist[2], canvas);
		paintstatic(96, 0, mm.spritelist[3], canvas);
		paintstatic(128, 0, mm.spritelist[4], canvas);
		paintstatic(160, 0, mm.spritelist[5], canvas);

		// Row 1
		paintstatic(0, 32, mm.spritelist[6], canvas);
		paintstatic(32, 32, mm.spritelist[7], canvas);
		paintstatic(64, 32, mm.spritelist[8], canvas);
		paintstatic(96, 32, mm.spritelist[9], canvas);
		paintstatic(128, 32, mm.spritelist[10], canvas);
		paintstatic(160, 32, mm.spritelist[11], canvas);

		// Row 2
		paintstatic(0, 64, mm.spritelist[12], canvas);
		paintstatic(32, 64, mm.spritelist[13], canvas);
		paintstatic(64, 64, mm.spritelist[14], canvas);
		paintstatic(96, 64, mm.spritelist[15], canvas);
		paintstatic(128, 64, mm.spritelist[16], canvas);
		paintstatic(160, 64, mm.spritelist[17], canvas);

		// Row 3
		paintstatic(0, 96, mm.spritelist[18], canvas);
		paintstatic(32, 96, mm.spritelist[19], canvas);
		paintstatic(64, 96, mm.spritelist[20], canvas);
		paintstatic(96, 96, mm.spritelist[21], canvas);
		paintstatic(128, 96, mm.spritelist[22], canvas);
	}
}

void static paintAllTerrainFromFile(GamesEngineeringBase::Window& canvas, TileReaderHandler& mm) {
	for (int i = 0; i < mm.tileswide; i++) {
		for (int j = 0; j < mm.tileshigh; j++) {
			int& whatSpriteToDraw = mm.tileLines[j][i];
			//std::cout << "Row/Column " << i << "," << j << ": " + whatSpriteToDraw << std::endl;
			paintstatic(i * mm.tilewidth, j * mm.tileheight, mm.spritelist[whatSpriteToDraw], canvas);
			//paintstatic(i * mm.tilewidth, j * mm.tileheight, mm.spritelist[mm.tileLines[j][i]], canvas);
		}
	}
}

void static paintAllTerrainFromFileAtLocation(GamesEngineeringBase::Window& canvas, TileReaderHandler& mm, int xStart, int yStart, int xEnd, int yEnd) {
	for (int i = 0; i < mm.tileswide; i++) {
		for (int j = 0; j < mm.tileshigh; j++) {

			if (i >= xStart) {		// Success!
				if (i <= xEnd) {
					if (j >= yStart) {
						if (j <= yEnd) {
							int& whatSpriteToDraw = mm.tileLines[j][i];
							//std::cout << "Row/Column " << i << "," << j << ": " + whatSpriteToDraw << std::endl;
							paintstatic(i * mm.tilewidth, j * mm.tileheight, mm.spritelist[whatSpriteToDraw], canvas);
							//paintstatic(i * mm.tilewidth, j * mm.tileheight, mm.spritelist[mm.tileLines[j][i]], canvas);
						}
					}
				}
			}
		}
	}










	//for (int i = 0; i < mm.tileswide; i++) {
	//	for (int j = 0; j < mm.tileshigh; j++) {
	//		int& whatSpriteToDraw = mm.tileLines[j][i];

	//		if (i >= xStart / 64) {
	//			if (i <= xEnd / 64) {
	//				if (j >= yStart / 64) {
	//					if (j <= yEnd / 64) {
	//						//std::cout << "Row/Column " << i << "," << j << ": " + whatSpriteToDraw << std::endl;
	//						paintstaticAtLocation(xStart + i * mm.tilewidth, yStart + j * mm.tileheight, mm.spritelist[whatSpriteToDraw], canvas);
	//						//paintstatic(i * mm.tilewidth, j * mm.tileheight, mm.spritelist[mm.tileLines[j][i]], canvas);
	//					}
	//				}
	//			}
	//		}
	//	}
	//}
}




//int main() {
//	GamesEngineeringBase::Window canvas;											// FOR THE LOVE OF GOOD
//	canvas.create(WIDTH, HEIGHT, "Hello World");									// **** PLEASE ****	
//	GamesEngineeringBase::Image test;												// PUT THESE FIRST IN THE 
//	test.load("resources/L.png");
//
//	TileReaderHandler mm;
//	
//	paintTerrainSpritelist(canvas, mm);
//	paintTerrainFromFile(canvas, mm);
//
//	paintstatic(0, 0, test, canvas);
//
//	
//
//	
//
//	while (true)
//	{
//		if (canvas.keyPressed(VK_ESCAPE)) break;
//		canvas.present();
//	}
//
//	return 0;
//}