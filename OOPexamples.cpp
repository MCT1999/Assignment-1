//#include <iostream>
//using namespace std;
//
//class myArray {
//    int size;       
//    int* num;       // Will be an array of integers
//
//public:
//
//    // Initializer.
//    myArray(int s) : size(s){
//        cout << "Creating the array!" << endl;
//
//        size = s;
//        num = new int[size];                    // Add a int array to the heap.
//        
//        for (int i = 0; i < 5; ++i) {           // Add random numbers to the member array.
//            num[i] = std::rand() % 11;           //
//        }
//    }
//    // ### BELOW ARE THE BIG 3 ## //
//
//    // Copy Constructor:    this(other); 
//    myArray(const myArray& other) : size(other.size) {     // Get the other array you want to copy.
//        num = new int[size];                                // Create a new array
//        for (int i = 0; i < size; ++i) {                    // Go through that new array.
//            num[i] = other.num[i];                          // Give it our values.
//        }
//        std::cout << "Copy constructor called \'this(other)\'\n";
//    }
//
//    // Copy Assignment:     other = this;
//    myArray& operator=(const myArray& other) {               // Get the other array you want to copy.
//        if (this != &other) {                               // Avoid self-assignment.
//            delete[] num;                                   // Free up the old memory you won't need anymore.
//
//            size = other.size;                          // Take it's size.
//            num = new int[size];                        // Take it's member elements.
//            for (int i = 0; i < size; ++i) {
//                num[i] = other.num[i];
//            }
//            std::cout << "Copy assignment operator called \'other = this\' \n";
//        }
//        return *this;
//    }
//
//
//    //Destructor.
//    ~myArray() {
//        cout << "Deleting the array!" << endl;
//        delete[] num;
//    }
//
//    // ### ABOVE ARE THE BIG 3 ## //
//
//    // Print function.
//    void print() const {
//        cout << "Printing the array!" << endl;
//
//        for (int i = 0; i < size; ++i) {
//            std::cout << num[i] << " ";
//        }
//        std::cout << std::endl;
//    }
//
//    // Change the return type of getAddress from int to int*
//    int getAddress(int index) {
//        cout << "Getting an index in the array with \'getAddress()\'!" << endl;
//        cout << &num[index] << endl;
//
//        return num[index];
//    }    
//
//    int& operator[](int index) {
//        cout << "Getting an index in the array with \'[]\'!" << endl;
//
//        if (index < 0 || index >= size)
//            throw std::out_of_range("Index out of bounds");
//        return num[index];
//    }
//
//};
//
//
//int main() {
//    myArray obj(4);
//
//    obj.getAddress(1);
//    obj[3];
//    obj.print();
//    
//
//    return 0;
//}