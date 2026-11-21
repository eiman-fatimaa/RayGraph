// queue.h - OWNER: P1. Own linked-list queue of beams (front and rear pointers).
#ifndef QUEUE_H
#define QUEUE_H

struct Beam {            // a beam state: the cell just entered + travel direction
	int row;
	int col;
	int dir;             // 0 = up, 1 = right, 2 = down, 3 = left
};

struct QNode {
	Beam beam;
	QNode* next;
};

struct BeamQueue {
	QNode* front;        // dequeue here
	QNode* rear;         // enqueue here
	int size;
};

void queueInit(BeamQueue& q);                          // empty queue
void enqueue(BeamQueue& q, int row, int col, int dir); // add at rear, O(1)
bool dequeue(BeamQueue& q, Beam& out);                 // remove front into out; false if empty
bool isEmpty(const BeamQueue& q);
void queueFree(BeamQueue& q);                          // delete every node, reset to empty

// ---- P1: write the function bodies below ----

#endif
