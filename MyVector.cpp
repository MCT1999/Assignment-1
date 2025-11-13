//#include <iostream>
//
//class myVector {
//private:
//	int* variables;		// Pointer, points to the dynamically allocated array (?)
//	size_t size;		// unsigned int, represents the CURRENT size of numbers.
//	size_t max;			// unsigned int, represents the MAXIMUM capacity of the array.
//
//	// Handles resizing the array.
//	void setNewSize(size_t newMax) {
//		int* newVariables = new int[newMax];
//		for (int i = 0; i < size; i++) 	newVariables[i] = variables[i];
//
//		delete[] variables;
//		variables = newVariables;
//		max = newMax;
//	}
//public:
//	// Empty Contructor.
//	myVector() : variables(nullptr),
//		size(0),
//		max(0) {
//	}
//
//	// Basic Destructor
//	~myVector() {
//		delete[] variables;
//	}
//
//	// Return current size.
//	size_t getSize() const {
//		return size;
//	}
//
//	// Change the values within.
//	int& operator[](size_t index) {
//		return variables[index];
//	}
//
//	
//
//	void push(int variable) {
//		if (size == max) {								// If we're at capacity...
//			setNewSize(max == 0 ? 1 : max * 2);		// Resize the interior array.
//		}
//		variables[size] = variable;	// Add the new information to the new slot.
//		size++;					// Increase the size of the array by one.
//	}
//
//	void popLastElement() {
//		if (size > 0) --size;
//	}
//
//	void printAllMembers() {
//		for (int i = 0; i < size; i++) { std::cout << variables[i] << " "; }
//		std::cout << std::endl;
//	}
//};
//
//
//int main() {
//	myVector v1;
//	v1.push(1);
//	v1.push(2);
//	v1.push(3);
//	v1.push(4);
//	v1.printAllMembers();
//	std::cout << v1.getSize() << std::endl;
//
//	v1.popLastElement();
//	v1.popLastElement();
//	v1.printAllMembers();
//	std::cout << v1.getSize() << std::endl;
//
//}
