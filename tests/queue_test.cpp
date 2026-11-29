#include <iostream>
#include "../queue.h"
using namespace std;
static int failures = 0;
static void check(bool cond, const char* what) {
    cout << (cond ? "ok    " : "FAIL  ") << what << "\n";
    if (!cond) failures++;
}

int main() {
    BeamQueue q;
    queueInit(q);
    Beam b = {-1, -1, -1};

    check(isEmpty(q), "new queue is empty");
    check(!dequeue(q, b), "dequeue on empty returns false");
    check(b.row == -1, "failed dequeue leaves out untouched");

    enqueue(q, 3, 0, 1);
    enqueue(q, 2, 2, 0);
    enqueue(q, 3, 3, 1);
    check(q.size == 3 && !isEmpty(q), "size is 3 after three enqueues");

    check(dequeue(q, b) && b.row == 3 && b.col == 0 && b.dir == 1, "first out is first in");
    check(dequeue(q, b) && b.row == 2 && b.col == 2 && b.dir == 0, "second out is second in");
    enqueue(q, 0, 2, 0);
    check(dequeue(q, b) && b.row == 3 && b.col == 3, "third out is third in");
    check(dequeue(q, b) && b.row == 0 && b.col == 2, "enqueue between dequeues keeps order");
    check(isEmpty(q) && q.size == 0, "empty again after draining");
    check(q.front == nullptr && q.rear == nullptr, "front and rear both null when empty");

    enqueue(q, 1, 1, 1);        
    check(q.front == q.rear && q.size == 1, "reuse after empty works");

    for (int i = 0; i < 1000; i++) enqueue(q, i, i, i % 4);
    queueFree(q);
    check(isEmpty(q) && q.size == 0, "queueFree resets queue");
    queueFree(q);
    check(isEmpty(q), "queueFree on empty queue is safe");

    cout << (failures == 0 ? "ALL PASSED" : "SOME FAILED") << "\n";
    return failures;
}
