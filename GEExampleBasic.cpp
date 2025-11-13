//#include <iostream>
//#include "GamesEngineeringBase.h" // Include the GamesEngineeringBase header
//
//int main(int argc, char* argv[])
//{
//    // Create a canvas window with dimensions 1024x768 and title "Example"
//
//    GamesEngineeringBase::Window canvas;
//    canvas.create(1024, 768, "Example");
//    bool running = true; // Variable to control the main loop's running state.
//
//    // Load an image and place it at coordinates (300, 300)
//    GamesEngineeringBase::Image image;
//    image.load("Resources/L.png");
//
//    int planeX = canvas.getWidth() / 2;  // Initial x-coordinate for the plane image.
//    int planeY = canvas.getHeight() / 2;  // Initial y-coordinate for the plane image.
//
//    // Define a move speed for the plane, in this case it is pixels moved per second
//    float MOVE_SPEED = 1000.0f;
//
//    GamesEngineeringBase::Timer tim;
//
//    // Main game loop
//    while (running)
//    {
//        // Check for input (key presses or window events)
//        canvas.checkInput();
//
//        // Clear the window for the next frame rendering
//        canvas.clear();
//
//        float dt = tim.dt();
//      //std::cout << dt << std::endl; 
//
//        //int move = static_cast<int>((1000.f * dt));
//        int move = 2; 
//
//        if (canvas.keyPressed(VK_ESCAPE)) break;
//        if (canvas.keyPressed('W')) planeY -= move;
//        if (canvas.keyPressed(VK_UP)) planeY -= move;
//        if (canvas.keyPressed('S')) planeY += move;
//        if (canvas.keyPressed('A')) planeX -= move;
//        if (canvas.keyPressed('D')) planeX += move;
//
//
//        // Clear the entire canvas with a blue background (RGB: 0, 0, 255)
//        // it is a linear buffer so we could use just a single integer
//   /*     for (unsigned int i = 0; i < (canvas.getWidth() * canvas.getHeight()); i++)
//        {
//            canvas.draw(i, 0, 0, 255); // Drawing the blue background pixel by pixel.
//        }*/
//
//        // using x and y 
//        for (unsigned int y = 0; y < canvas.getHeight(); y++)
//            for (unsigned int x = 0; x < canvas.getWidth(); x++)
//                canvas.draw(x, y, 0, 0, 255); 
//
//        //if (planeY <= 0) planeY = 0; 
//        //if (planeY + image.height >= canvas.getHeight()) planeY = canvas.getHeight() - image.height; 
//
//        planeY = max(0, planeY);
//        planeY = min(planeY, canvas.getHeight() - image.height); 
//        planeX = max(0, planeX);
//        planeX = min(planeX, canvas.getWidth() - image.width);
//
//        for (unsigned int y = 0; y < image.height; y++)
//            for (unsigned int x = 0; x < image.width; x++)
//                 if (image.alphaAtUnchecked(x,y) > 0)
//                    canvas.draw(planeX + x, planeY + y, image.atUnchecked(x, y));            
//        
//        // Display the frame on the screen. This must be called once the frame is finished in order to display the frame.
//        canvas.present();
//    }
//    return 0;
//}
//
//int main2() {
//
//    // Create a canvas window with dimensions 1024x768 and title “Tiles"
//    GamesEngineeringBase::Window canvas;
//    canvas.create(1024, 768, "Tiles");
//    bool running = true; // Variable to control the main loop's running state.
//
//  //  GamesEngineeringBase::Image sprite;
//   // sprite.load("Resources/L.png");
//
//    while (running)
//    {
//        // Check for input (key presses or window events)
//
//        // Clear the window for the next frame rendering
//        canvas.clear();
//        // Update game logic
//
//        // Draw(); 
//        for (unsigned int y = 0; y < canvas.getHeight(); y++)
//            for (unsigned int x = 0; x < canvas.getWidth(); x++)
//                canvas.draw(x, y, 0, 0, 255);
//
//
//        for (unsigned int i = 0; i < canvas.getHeight(); i++)
//            canvas.draw(canvas.getWidth() / 2, i, 255, 255, 255);
//
//        // Display the frame on the screen. This must be called once the frame is finished in order to display the frame.
//        canvas.present();
//    }
//    return 0;
//}