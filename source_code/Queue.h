// A simple queue implementation
#include <iostream>
using namespace std;

const int QUEUE_MAX = MAX_NODES;

static cell queueArr[QUEUE_MAX];
static int  front = 0;
static int  rear  = 0;
static int  qcount      = 0;

// insert at the rear , it wraps to the start when it reaches the end
bool enqueue(const cell& cellValue) {
    if (qcount >= QUEUE_MAX) {
        cout << "[QUEUE] enqueue failed: the queue is full (capacity = "
             << QUEUE_MAX << ")." << endl;
        return false;
    }
    queueArr[rear] = cellValue;
    rear = (rear + 1) % QUEUE_MAX;
    ++qcount;
    return true;
}

// remove the front element
bool dequeue(cell& dequeuedCell) {
    if (qcount == 0) {
        cout << "[QUEUE] dequeue failed: the queue is empty." << endl;
        return false;
    }
    dequeuedCell = queueArr[front];
    front = (front + 1) % QUEUE_MAX;
    --qcount;
    return true;
}

// return the front element without removing it
bool getFront(cell& frontCell) {
    if (qcount == 0) {
        cout << "[QUEUE] getFront failed: the queue is empty." << endl;
        return false;
    }
    frontCell = queueArr[front];
    return true;
}

// check if the queue is empty
bool isQueueEmpty() {
    return qcount == 0;
}

// number of elements in the queue
int queueSize() {
    return qcount;
}

// clear the queue
void resetQueue() {
    front = 0;
    rear  = 0;
    qcount      = 0;
}