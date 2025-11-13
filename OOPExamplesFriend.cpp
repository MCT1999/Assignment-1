//#include <iostream>
//using namespace std;
//
///*
//
//A friend function in C++ is a special function that is not a member of a class, but is allowed to access its private and protected members. 
//It's like giving VIP backstage access to someone outside the class.
//
//- Friend allows external functions or other classes to access private data.
//- Friend is useful for operator overloading (like << for std::cout).
//- Friend can help when two classes need close cooperation without merging them.
//
//
//*/
//
//class buddy {
// 
//private:
//    int width;          // This is inaccessable outside the private area!
//
//    void print() {      // As is this!
//        cout << width << endl;
//    }
//public:
//    void printWidth(const buddy& b) {
//        std::cout << "Width is: " << b.width << std::endl; // Accessing private member
//    }
//
//    friend void friendPrintWidth(const buddy& b) {
//        std::cout << "Width is: " << b.width << std::endl; // Accessing private member
//    }
//
//};

// Friend function definition



//int main() {
//    buddy bro;
//    friendPrintWidth(bro);
//    printWidth(bro);
//
//
//}