#include <iostream>
#include <stdexcept>

#pragma once

class myPair {
public:
	int first;
	int second;

	myPair() : first(0), second(0) {	}
	// Assign when created empty.

	myPair(int f, int s) : first(f), second(s) {}
	// Assign when created with agrs.

	void set(int f, int s) {
		first = f;
		second = s;
	}

	// Non-const version
	int& operator[](size_t index) {
		if (index == 0) return first;
		else if (index == 1) return second;
		else throw std::out_of_range("Index must be 0 or 1");
	}

	// Const version
	const int& operator[](size_t index) const {
		if (index == 0) return first;
		else if (index == 1) return second;
		else throw std::out_of_range("Index must be 0 or 1");
	}

};