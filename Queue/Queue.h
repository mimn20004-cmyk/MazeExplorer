#include <iostream>
using namespace std;

// هيكل بيمثل كل خانة في المتاهة
struct Cell {
    int r, c;
};

// ===== Queue Implementation =====
const int MAX_SIZE = 100;
Cell queueArr[MAX_SIZE];
int front = -1, rear = -1;

bool isEmpty() {
    return (front == -1 || front > rear);
}

bool isFull() {
    return (rear == MAX_SIZE - 1);
}

void enqueue(Cell val) {
    if (isFull()) {
        cout << "Queue Overflow\n";
        return;
    }
    if (front == -1)
        front = 0;
    rear++;
    queueArr[rear] = val;
}

Cell dequeue() {
    if (isEmpty()) {
        cout << "Queue Underflow\n";
        return {-1, -1};
    }
    Cell item = queueArr[front];
    front++;
    if (front > rear) { // Reset queue
        front = rear = -1;
    }
    return item;
}

Cell peek() {
    if (isEmpty()) return {-1, -1};
    return queueArr[front];
}

Cell getRear() {
    if (isEmpty()) return {-1, -1};
    return queueArr[rear];
}

int size() {
    if (isEmpty()) return 0;
    return (rear - front + 1);
}

// ===== كود حل المتاهة باستخدام الـ Queue =====
const int ROWS = 5, COLS = 5;

// 0 = طريق مفتوح | 1 = حيطة (Wall)
int maze[ROWS][COLS] = {
    {0, 1, 0, 0, 0},
    {0, 1, 0, 1, 0},
    {0, 0, 0, 1, 0},
    {1, 1, 0, 0, 0},
    {0, 0, 0, 1, 0}
};

bool visited[ROWS][COLS] = {false};

// الاتجاهات الأربعة: فوق، تحت، شمال، يمين
int dRow[] = {-1, 1, 0, 0};
int dCol[] = {0, 0, -1, 1};

bool isValid(int r, int c) {
    return (r >= 0 && r < ROWS && c >= 0 && c < COLS && 
            maze[r][c] == 0 && !visited[r][c]);
}

void solveMaze(Cell start, Cell end) {
    enqueue(start);
    visited[start.r][start.c] = true;

    while (!isEmpty()) {
        Cell current = dequeue(); // اسحب الخانة اللي عليها الدور
        cout << "Visiting: (" << current.r << ", " << current.c << ") | Queue Size: " << size() << endl;

        // لو وصلنا للنهاية
        if (current.r == end.r && current.c == end.c) {
            cout << "\n>>> مبروك! وصلنا لمخرج المتاهة بنجاح <<<\n";
            return;
        }

        // جرب الـ 4 اتجاهات وحط المتاح في الـ Queue
        for (int i = 0; i < 4; i++) {
            int nextR = current.r + dRow[i];
            int nextC = current.c + dCol[i];

            if (isValid(nextR, nextC)) {
                visited[nextR][nextC] = true;
                enqueue({nextR, nextC});
            }
        }
    }

    cout << "\n>>> للأسف مفيش طريق للخروج من المتاهة <<<\n";
}

int main() {
    Cell start = {0, 0}; // نقطة البداية
    Cell end = {4, 4};   // نقطة النهاية

    solveMaze(start, end);
    return 0;
}
