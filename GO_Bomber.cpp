//#include "GameObject.h"
//
//class GO_Bomber : public GameObject {
//public:
//    // Constructor that calls the base GameObject constructor
//    GO_Bomber(int xposition, int yposition, int sizeRadius)
//        : GameObject(xposition, yposition, sizeRadius) {
//        // You can customize bomber-specific properties here
//        colors[0] = 255; // Red tint
//        colors[1] = 100;
//        colors[2] = 100;
//        sprite.load("resources/bomber.png"); // Custom sprite
//    }
//
//    // Override update method
//    void update() override {
//        // Bomber-specific update logic
//        xvel += 1; // Example: accelerate horizontally
//        xpos += xvel;
//        ypos += yvel;
//    }
