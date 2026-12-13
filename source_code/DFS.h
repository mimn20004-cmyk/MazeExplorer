// DFS.h : depth first search with backtracking (member 1)
// include this file after Maze.h   (no include guards)

#include <iostream>
using namespace std;

static int  parentDFS[MAX_MAZE][MAX_MAZE];
static bool visitedDFS[MAX_MAZE][MAX_MAZE];

// reset the DFS arrays and the stack
void resetDFS() {
    for (int row = 0; row < mazeRows; ++row) {
        for (int column = 0; column < mazeColumns; ++column) {
            parentDFS[row][column] = -1;
            visitedDFS[row][column]  = false;
        }
    }
    resetStack();
}

// rebuild the path from the end to the start and mark it
int buildDFSPath(cell endCell) {
    resetStack();
    cell currentCell = endCell;
    int pathLength = 0;

    while (true) {
        push(currentCell);
        ++pathLength;
        if (currentCell.cellKey == startCell.cellKey) {
            break;
        }

        int parentKey = parentDFS[currentCell.row][currentCell.column];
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
void printDFSPath(cell endCell) {
    resetStack();
    cell currentCell = endCell;
    while (true) {
        push(currentCell);
        if (currentCell.cellKey == startCell.cellKey) {
            break;
        }
        int parentKey = parentDFS[currentCell.row][currentCell.column];
        if (parentKey < 0) {
            break;
        }
        currentCell.row     = parentKey / mazeColumns;
        currentCell.column  = parentKey % mazeColumns;
        currentCell.cellKey = parentKey;
    }

    cout << "[DFS] Path: ";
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

// run DFS on the current maze
bool runDFS() {
    resetMaze();
    resetDFS();

    startCell = getStart();
    endCell   = getEnd();

    int deadEndsCount  = 0;
    int visitedCount   = 0;
    bool pathWasFound  = false;

    parentDFS[startCell.row][startCell.column] = startCell.cellKey;
    push(startCell);

    cell currentCell;
    while (!isStackEmpty()) {
        pop(currentCell);
        int row    = currentCell.row;
        int column = currentCell.column;

        if (visitedDFS[row][column]) {
            continue;
        }
        visitedDFS[row][column] = true;

        markVisited(row, column);
        recordCell(currentCell);
        ++visitedCount;

        if (currentCell.cellKey == endCell.cellKey) {
            pathWasFound = true;
            break;
        }

        cell neighbors[4];
        int neighborCount = getNeighbors(row, column, neighbors);
        int pushedCount = 0;

        for (int index = neighborCount - 1; index >= 0; --index) {
            int nextRow    = neighbors[index].row;
            int nextColumn = neighbors[index].column;

            if (visitedDFS[nextRow][nextColumn]) {
                continue;
            }
            if (parentDFS[nextRow][nextColumn] != -1) {
                continue;
            }
            parentDFS[nextRow][nextColumn] = currentCell.cellKey;
            push(neighbors[index]);
            ++pushedCount;
        }

        if (pushedCount == 0) {
            ++deadEndsCount;
            if (deadEndsCount <= 8) {
                cout << "[DFS] Dead end at (" << row << "," << column
                     << ") -> backtracking." << endl;
            }
        }
    }

    resetStack();

    if (pathWasFound) {
        int pathLength = buildDFSPath(endCell);
        cout << "[DFS] Path found." << endl;
        cout << "[DFS] Visited cells = " << visitedCount
             << " , dead ends = " << deadEndsCount
             << " , path length = " << pathLength << " cells." << endl;
        printDFSPath(endCell);
        return true;
    }

    cout << "[DFS] No solution: the end point cannot be reached from the start point." << endl;
    cout << "[DFS] Visited cells = " << visitedCount
         << " , dead ends = " << deadEndsCount << "." << endl;
    return false;
}
