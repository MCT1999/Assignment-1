//#include <iostream>
//using namespace std;
//
//
//const double PI = 3.14159;
//// Base class
//class shape {
//protected:
//    int width;
//
//public:
//    shape(int w) : width(w) {}
//    virtual void printArea() = 0; // pure virtual function
//    virtual ~shape() {}
//};
//
//// Derived class: Circle
//class circle : public shape {
//public:
//    circle(int s) : shape(s) {
//        cout << "Creating a circle!" << endl;
//    }
//
//protected:
//    void printArea() override {
//        cout << PI * (width / 2.0) * (width / 2.0) << endl;
//    }
//};
//
//// Derived class: Rectangle
//class rectangle : public shape {
//    int height;
//
//public:
//    rectangle(int w, int h) : shape(w), height(h) {
//        cout << "Creating a rectangle!" << endl;
//    }
//
//protected:
//    void printArea() override {
//        cout << width * height << endl;
//    }
//};
//
//int main() {
//    // Create two shapes via base-class pointers
//    shape[] ar = { c1, r1, c2, r2 };
//
//    shape* c1 = new circle(3);      
//    shape* r1 = new rectangle(3, 3); 
//    shape* c2 = new circle(7);    
//    shape* r2 = new rectangle(7, 7); 
//
//    for (int i = 0; )
//
//
//    // Call printArea through base pointer (public in base -> allowed)
//    cout << "Circle area: ";
//    s1->printArea();
//
//    cout << "Rectangle area: ";
//    s2->printArea();
//
//    // Clean up
//    delete s1;
//    delete s2;
//
//    return 0;
//}
