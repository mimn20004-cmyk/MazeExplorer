#include <iostream>
using namespace std;

const int STACK_MAX = MAX_NODES;

static cell stackArr[STACK_MAX];
static int top = -1;

bool push(const cell& cellValue) {
    if (top >= STACK_MAX - 1) {
        cout << "[STACK] push failed: stack overflow (capacity = "
             << STACK_MAX << ")." << endl;
        return false;
    }
    ++top;
    stackArr[top] = cellValue;
    return true;
}

bool pop(cell& poppedCell) {
    if (top < 0) {
        cout << "[STACK] pop failed: stack underflow (stack is empty)." << endl;
        return false;
    }
    poppedCell = stackArr[top];
    --top;
    return true;
}

bool peek(cell& topCell) {
    if (top < 0) {
        cout << "[STACK] peek failed: stack is empty." << endl;
        return false;
    }
    topCell = stackArr[top];
    return true;
}


bool isStackEmpty() {
    return top < 0;
}

int stackSize() {
    return top + 1;
}

void resetStack() {
    top = -1;
}
