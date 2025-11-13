#include <iostream>
using namespace std;

void example1() {
    int x = 42;                                 // Declare an integer variable x and initialize it to 42
    int& y = x;                                 // Declare a reference y that refers to x (y is now an alias for x)
    
    cout << "x: " << x << endl;                 // Print the value of x.    
    cout << "y: " << y << endl;                 // Print the value of y (same as x, since y is a reference to x).

    x++;                                         // Increment x by 1.
    
    cout << "x after x++: " << x << endl;       // Print updated values of x and y.
    cout << "y after x++: " << y << endl;

    y++;                                        // Increment y by 1 (which also increments x, since y is an alias).

    cout << "x after y++: " << x << endl;       // Print final values of x and y.
    cout << "y after y++: " << y << endl;

}

void example2() {
        int var = 789;
        int* ptr2;                              // pointer for var
        int** ptr1;                             // double pointer for ptr2
        ptr2 = &var;                            // storing address of var in ptr2
        ptr1 = &ptr2;                           // Storing address of ptr2 in ptr1

        // Displaying value of var using
        // both single and double pointers 
        cout << "Value of var = " << var << endl;
        cout << "Value of var using single pointer = " << *ptr2 << endl;
        cout << "Value of var using double pointer = " << **ptr1 << endl;
}

void example3() {
    // initialise array
    int iArray[5] = { 1, 2, 3, 4, 5 };
    // pointer to int 
    int* pArray;
    // pointer to int can be used on init
    // to generate array
    pArray = new int[5];
    // assign array to other array
    for (int i = 0; i < 5; i++)
        pArray[i] = iArray[i];
    // output 1D array from pointer
    for (int i = 0; i < 5; i++)
        cout << pArray[i] << endl;
    // free up memory 
    delete[] pArray;
}

void ds1 () {
    int input = 0;
    cin >> input;

    cout << endl;
    cout << "\t|\t1\t2\t3\t4\t5\t6\t7\t8\t9\t10" << endl;
    cout << input << "\t|\t";

    for (int i = 1; i <= 10; i++) {
        cout << input * i << "\t";
            
    };

        cout << endl;
}

void dsIDK() {
    /*int size;
    cin >> size;
    int** arr2D;

    arr2D = new int* [size];

    for (int i = 0; i < size; i++) {
        arr2D
    }*/
}

//int main() {
//	example1();
//    example2();
//    example3();
//
//    ds1();
//}