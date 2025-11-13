#pragma once
#include "GamesEngineeringBase.h"
#include <iostream>


class ImageHandler {
public:


	GamesEngineeringBase::Image spritelist[30];

	ImageHandler() {
		std::cout << "ImageHandler(): \t Loading Sprites..!" << std::endl;

		//spritelist[].load(".png");

		spritelist[0].load("resources/im_truck_boss.png");	std::cout << " Truck, Boss Loaded. \t ";;
		spritelist[1].load("resources/im_truck_1.png");		std::cout << " Truck, Red Loaded. \t ";
		spritelist[2].load("resources/im_truck_2.png");		std::cout << " Truck, Blue Loaded. \t ";
		spritelist[3].load("resources/im_truck_3.png");		std::cout << " Truck, Green Loaded. \t ";
		spritelist[4].load("resources/im_truck_4.png");		std::cout << " Truck, Pink Loaded. \t ";
		spritelist[5].load("resources/im_truck_5.png");		std::cout << " Truck, Purple Loaded. \t ";			// Stops working after this?
		spritelist[5].load("resources/im_truck_6.png");		std::cout << " Truck, Yellow Loaded. \t ";			// Stops working after this?

		std::cout << " Sprites loaded!" << std::endl;

	}


	GamesEngineeringBase::Image* getSpriteRef(int index) {
		return &spritelist[index];
	}

	GamesEngineeringBase::Image* operator[](int index) {
		return &spritelist[index];
	}

};

