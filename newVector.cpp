#include <iostream>

template <typename T>
class newVector {
private:
	T* variables;			// Will point to our array in the Heap(?)
	size_t vectorCurrent;	// Current Size of the array.
	size_t vectorMax;		// Current maximum size of the array.

	void resize() {
		vectorMax = (vectorMax == 0) ? 1 : vectorMax * 2;
		// This is a ternary conditional operator
		// Basically, it preforms and if statment in a definition.
		// Give new arrays one slot. Else, double that array's size.

		T* newvariables = new T[vectorMax];	// Create new array in the heap.
		for (size_t i = 0; i < vectorCurrent; i++) {
			newvariables[i] = variables[i];	// Add old data to new array.
		}
		delete[] variables;					// Delete old data.
		variables = newvariables;
	}

public:
	newVector() : vectorCurrent(0), vectorMax(0), variables(nullptr) { std::cout << "newVector() executed!" << std::endl; }
	// Constructor, with all empty values.		(Using "initializer list")
	~newVector() { delete[] variables; }
	// Destructor, empties the array.
	newVector(const newVector& other) {

		vectorCurrent = other.vectorCurrent;
		vectorMax = other.vectorMax;
		variables = new T[vectorMax];
		for (size_t i = 0; i < vectorCurrent; ++i) {
			variables[i] = other.variables[i];
		}
	}
	// Copy Constructor, copies another array using "newVector1(newVector2)"

	T& operator[] (size_t index) {
		if (index >= vectorCurrent) {
			throw std::out_of_range("Index out of range");
		}
		return variables[index];
	}
	// Operator[], allows for calling information like "newVector[desiredIndex]"

	void push(const T& var) {
		if (vectorCurrent == vectorMax) {		// If the array is at maximum capacity...
			resize();						// ...Increase the array's size.
		}
		variables[vectorCurrent] = var;			// Either way, add the new variable to the array.
		vectorCurrent++;							// Note the change in size to the pointe-array.
		
	}

	size_t  getCurrentSize() const {
		return vectorCurrent;
	}
	// Return the current array size, protected with const (?)

	size_t  getMaxSize() const {
		return vectorMax;
	}
	// Return the maximum array size, protected with const (?)
};

//int main() {
//	newVector<std::string> first;
//	first.push("All");
//	first.push("over");
//	first.push("the");
//	first.push("world?");
//
//	newVector<std::string> second(first);
//	std::cout << first.getCurrentSize() << " " << first.getMaxSize() << std::endl;
//
//	first.push("Road");
//	first.push("To");
//	first.push("Nowhere.");
//	std::cout << first.getCurrentSize() << " " << first.getMaxSize() << std::endl;
//
//	std::cout << "First:\t\t";
//
//	for (size_t i = 0; i < first.getCurrentSize(); ++i) {
//		std::cout << first[i] << " ";
//	}
//	std::cout << std::endl;
//
//	std::cout << "Second:\t\t";
//	for (size_t i = 0; i < second.getCurrentSize(); ++i) {
//		std::cout << second[i] << " ";
//	}
//	std::cout << std::endl;
//	// Print out items.
//
//	std::cin.get();		// Wait at the end, can be deleted.
//	return 0;
//}
