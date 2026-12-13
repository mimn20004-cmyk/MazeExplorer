// Stack.h : array based stack used by DFS (member 1)
// include this file after BST.h   (no include guards)

#include <iostream>
using namespace std;

const int STACK_MAX = MAX_NODES;

static cell stackArr[STACK_MAX];
static int top = -1;

// insert an element at the top of the stack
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

// remove the top element
bool pop(cell& poppedCell) {
    if (top < 0) {
        cout << "[STACK] pop failed: stack underflow (stack is empty)." << endl;
        return false;
    }
    poppedCell = stackArr[top];
    --top;
    return true;
}

// return the top element without removing it
bool peek(cell& topCell) {
    if (top < 0) {
        cout << "[STACK] peek failed: stack is empty." << endl;
        return false;
    }
    topCell = stackArr[top];
    return true;
}

// check if the stack is empty
bool isStackEmpty() {
    return top < 0;
}

// number of elements in the stack
int stackSize() {
    return top + 1;
}

// clear the stack
void resetStack() {
    top = -1;
}
