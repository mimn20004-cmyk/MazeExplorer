// BFS.h : breadth first search , shortest path (member 2)
// include this file after Maze.h   (no include guards)

#include <iostream>
using namespace std;

static int  parentBFS[MAX_MAZE][MAX_MAZE];
static bool discoveredBFS[MAX_MAZE][MAX_MAZE];

// reset the BFS arrays and the queue
void resetBFS() {
    for (int row = 0; row < mazeRows; ++row) {
        for (int column = 0; column < mazeColumns; ++column) {
            parentBFS[row][column]  = -1;
            discoveredBFS[row][column] = false;
        }
    }
    resetQueue();
}

// rebuild the shortest path from the end to the start and mark it
int buildBFSPath(cell endCell) {
    resetStack();
    cell currentCell = endCell;
    int pathLength = 0;

    while (true) {
        push(currentCell);
        ++pathLength;
        if (currentCell.cellKey == startCell.cellKey) {
            break;
        }

        int parentKey = parentBFS[currentCell.row][currentCell.column];
        if (parentKey < 0) {
            break;
        }
        currentCell.row     = parentKey / mazeColumns;
        currentCell.column  = parentKey % mazeColumns;
        currentCell.cellKey = parentKey;
    }

    cell pathCell;
    while (!isStackEmpty()) {
        pop(pathCell);
        markPath(pathCell.row, pathCell.column);
    }
    return pathLength;
}

// print the path from the start to the end
void printBFSPath(cell endCell) {
    resetStack();
    cell currentCell = endCell;
    while (true) {
        push(currentCell);
        if (currentCell.cellKey == startCell.cellKey) {
            break;
        }
        int parentKey = parentBFS[currentCell.row][currentCell.column];
        if (parentKey < 0) {
            break;
        }
        currentCell.row     = parentKey / mazeColumns;
        currentCell.column  = parentKey % mazeColumns;
        currentCell.cellKey = parentKey;
    }

    cout << "[BFS] Path: ";
    cell pathCell;
    bool isFirst = true;
    while (!isStackEmpty()) {
        pop(pathCell);
        if (!isFirst) {
            cout << " -> ";
        }
        cout << "(" << pathCell.row << "," << pathCell.column << ")";
        isFirst = false;
    }
    cout << endl;
}

// run BFS on the current maze
bool runBFS() {
    resetMaze();
    resetBFS();

    startCell = getStart();
    endCell   = getEnd();

    int visitedCount  = 0;
    bool pathWasFound = false;

    enqueue(startCell);
    discoveredBFS[startCell.row][startCell.column] = true;
    parentBFS[startCell.row][startCell.column]  = startCell.cellKey;

    cell currentCell;
    while (!isQueueEmpty()) {
        dequeue(currentCell);
        int row    = currentCell.row;
        int column = currentCell.column;

        markVisited(row, column);
        recordCell(currentCell);
        ++visitedCount;

        if (currentCell.cellKey == endCell.cellKey) {
            pathWasFound = true;
            break;
        }

        cell neighbors[4];
        int neighborCount = getNeighbors(row, column, neighbors);

        for (int index = 0; index < neighborCount; ++index) {
            int nextRow    = neighbors[index].row;
            int nextColumn = neighbors[index].column;

            if (discoveredBFS[nextRow][nextColumn]) {
                continue;
            }
            discoveredBFS[nextRow][nextColumn] = true;
            parentBFS[nextRow][nextColumn]  = currentCell.cellKey;
            enqueue(neighbors[index]);
        }
    }

    resetQueue();

    if (pathWasFound) {
        int pathLength = buildBFSPath(endCell);
        cout << "[BFS] Path found (shortest path in an unweighted maze)." << endl;
        cout << "[BFS] Visited cells = " << visitedCount
             << " , path length = " << pathLength << " cells." << endl;
        printBFSPath(endCell);
        return true;
    }

    cout << "[BFS] No solution: the end point cannot be reached from the start point." << endl;
    cout << "[BFS] Visited cells = " << visitedCount << "." << endl;
    return false;
}