#include <iostream>

template <typename T>	// This allows the node to have different data.
class Node {
public:
	T d;			// Generic data type
	Node* next;

	Node(T data) {
		d = data;	
		next = nullptr;		
	}
};

template <typename T>		// This allows the Queue set what type of value it's nodes will store
class myQueue {				// This datatype is decided when intanciated.
public:
	Node<T>* head;
	Node<T>* tail;

	myQueue() {									 // Constructor, create an empty queue.
		head = tail = nullptr;
	}

	void enqueue(T value) {							// Add a node to the end of the queue.
		Node<T>* newNode = new Node<T>(value);			// Create a node with the new value.
		if (tail == nullptr) {							// If the queue is ewmpty...
			head = tail = newNode;							// ...Set both the head and tail to this new node.
			deepChecks();
			return;
		}
		else {											// If the queue is NOT empty...
			tail->next = newNode;							// ...Set just the tail to this new node.
			tail = newNode;
			deepChecks();
			return;
		}
	}

	void dequeue() {
		if (head == nullptr) {							// If the queue is empty, do nothing.
			std::cout << "Cannot take from the queue, as the queue is empty\n";
			deepChecks();
			return;
		}												// If the queue has at least one node...

		Node<T>* temp = head;							// Get rid of the head.
		head = head->next;

		if (head == nullptr) {							// If it's now empty...
			tail = nullptr;									// ...Let the tail know it is also empty.
		}
		delete temp;									// Delete the temp data to avoid a memory leak.

		deepChecks();
		return;
	}

	T peek() {
		if (head == nullptr) {		// If the queue is empty at the start...
			std::cout << "Cannot peek at the queue, as the queue is empty\n";
			deepChecks();
			return T();					// Return default value of T if there is nothing.
		}							//If not...
		deepChecks();
		return head->d;					// ...Return whatever the default value of T is/will be.
	}

	void deepChecks() {
		// Say what the head's address is.
		// Say what the tail's address is.
		std::cout << "Head = " << head << "\t\t";
		std::cout << "Tail = " << tail << std::endl;
		std::cout << "Queue contents: ";

		Node<T>* current = head;
		while (current) {								// Go through the entire list.
			std::cout << "[" << current->d << "] ";			// Print out each node's data within a '[]'.
			current = current->next;
		}
		std::cout << std::endl << std::endl;
	}

	bool isEmpty() {					// Return whether the queue is empty.
		return head == nullptr;
	}
};

//int main() {
//	myQueue <std::string> qs;
//
//	qs.enqueue("Here's");
//	qs.enqueue("the");
//	qs.enqueue("dream");
//
//	for (int i = 0; i < 3; i++) {
//		std::cout << qs.peek();
//		qs.dequeue();
//	}
//
//	qs.enqueue("Running");
//	qs.enqueue("Away");
//	qs.enqueue("From");
//	qs.enqueue("Jerzy");
//
//	myQueue<int> q;
//	int square[20];
//
//	q.enqueue(10);
//	q.enqueue(20);
//	q.enqueue(30);
//	q.enqueue(40);
//
//	for (int i = 0; i < 3; i++) {
//		std::cout << "The square of " << square[i] << " is: " << square[i] * square[i] << std::endl;
//	}
//	for (int i = 0; i < 3; i++) {
//		square[i] = q.peek();
//		q.dequeue();
//	}
//
//	q.enqueue(555);
//	q.enqueue(666);
//	q.enqueue(777);
//
//	for (int i = 0; i < 3; i++) {
//		std::cout << "The square of " << square[i] << " is: " << square[i] * square[i] << std::endl;
//	}
//	for (int i = 0; i < 3; i++) {
//		square[i] = q.peek();
//		q.dequeue();
//	}
//}