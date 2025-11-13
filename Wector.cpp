#include <iostream>

class Wector {
private:
    int* data;
    size_t size;
    size_t capacity;

    void resize(size_t newCapacity) {
        int* newData = new int[newCapacity];
        for (size_t i = 0; i < size; ++i)
            newData[i] = data[i];
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    Wector() : data(nullptr), size(0), capacity(0) {}

    ~Wector() {
        delete[] data;
    }

    void push_back(int value) {
        if (size == capacity)
            resize(capacity == 0 ? 1 : capacity * 2);
        data[size++] = value;
    }

    int& operator[](size_t index) {
        return data[index];
    }

    size_t getSize() const {
        return size;
    }

    // Remove an element from the end of the array.
    void pop_back() {
        if (size > 0) {
            --size;
            // Optional: shrink capacity if needed
        }
    }

    
};


//int main() {
//    Wector v1;
//    v1.push_back(1);
//    v1.push_back(2);
//    std::cout << v1[0] << std::endl;
//    std::cout << v1[1] << std::endl;
//
//    v1.push_back(3);
//    v1.push_back(4);
//    std::cout << v1[2] << std::endl;
//    std::cout << v1[3] << std::endl;
//
//    v1.pop_back();
//    v1.printAllMembers();
//}