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

void queueInit(BeamQueue& q) {
    q.front = nullptr;
    q.rear = nullptr;
    q.size = 0;
}

void enqueue(BeamQueue& q, int row, int col, int dir) {
    QNode* n = new QNode;
    n->beam.row = row;
    n->beam.col = col;
    n->beam.dir = dir;
    n->next = nullptr;
    if (q.rear == nullptr) {      // queue was empty: node is both front and rear
        q.front = n;
        q.rear = n;
    } else {                      // link after the current rear, no walking needed
        q.rear->next = n;
        q.rear = n;
    }
    q.size++;
}

bool dequeue(BeamQueue& q, Beam& out) {
    if (q.front == nullptr) {     // empty: nothing to remove, out is left untouched
        return false;
    }
    QNode* n = q.front;
    out = n->beam;
    q.front = n->next;
    if (q.front == nullptr) {     // queue just became empty: rear must not dangle
        q.rear = nullptr;
    }
    delete n;
    q.size--;
    return true;
}

bool isEmpty(const BeamQueue& q) {
    return q.front == nullptr;
}

void queueFree(BeamQueue& q) {
    QNode* cur = q.front;
    while (cur != nullptr) {
        QNode* next = cur->next;
        delete cur;
        cur = next;
    }
    q.front = nullptr;
    q.rear = nullptr;
    q.size = 0;
}

#endif


// ---- P1: write the function bodies below ----

#endif
