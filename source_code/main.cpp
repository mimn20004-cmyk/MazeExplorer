// main.cpp : menu and integration (member 5)
// g++ -std=c++17 -Wall -Wextra -o MazeExplorer main.cpp

#include <iostream>
using namespace std;
#include <sstream>
#include <string>

#include "BST.h"
#include "Stack.h"
#include "Queue.h"
#include "LinkedList.h"
#include "Maze.h"
#include "DFS.h"
#include "BFS.h"

// main menu
void displayMenu() {
    cout << "\n+-------------------------------------------------------------+\n"
         << "|      CS212 - PROJECT #81 : MAZE EXPLORATION CONSOLE         |\n"
         << "+-------------------------------------------------------------+\n"
         << "|  1. Display Maze                                            |\n"
         << "|  2. Run DFS                                                 |\n"
         << "|  3. Run BFS                                                 |\n"
         << "|  4. Display Visited Cells (Linked List)                     |\n"
         << "|  5. Search for Cell Using BST                               |\n"
         << "|  6. Display BST Traversals                                  |\n"
         << "|  7. Structure Status (size, peek, front)                    |\n"
         << "|  8. Reset Maze Exploration                                  |\n"
         << "|  9. Load a Maze  (1 small / 2 big / 3 no solution)          |\n"
         << "| 10. Remove a Visited Cell (List + BST)                      |\n"
         << "|  11. Update a Visited Cell Record                           |\n"
         << "|  0. Exit                                                    |\n"
         << "+-------------------------------------------------------------+\n"
         << "Enter your choice: ";
}

// read an integer from the user ( safe on bad input )
bool readInt(const string& prompt, int& value) {
    cout << prompt;
    string inputLine;
    if (!getline(cin, inputLine)) {
        return false;
    }
    istringstream inputStream(inputLine);
    int parsedValue = 0;
    if (!(inputStream >> parsedValue)) {
        cout << "  [INPUT ERROR] \"" << inputLine << "\" is not a number." << endl;
        value = -999999;
        return true;
    }
    value = parsedValue;
    return true;
}

// menu option 2 : run DFS and display the maze
void handleDFS() {
    cout << "\n[MAIN] Running DFS ..." << endl;
    setTreeQuiet(true);
    bool solved = runDFS();
    setTreeQuiet(false);
    cout << "\n[MAIN] Maze after DFS:" << endl;
    displayMaze();
    if (solved) {
        cout << "[MAIN] Final path marked with '" << PATH << "'." << endl;
    }
}

// menu option 3 : run BFS and display the maze
void handleBFS() {
    cout << "\n[MAIN] Running BFS ..." << endl;
    setTreeQuiet(true);
    bool solved = runBFS();
    setTreeQuiet(false);
    cout << "\n[MAIN] Maze after BFS:" << endl;
    displayMaze();
    if (solved) {
        cout << "[MAIN] Final path marked with '" << PATH << "'." << endl;
    }
}

// menu option 5 : search a cell in the tree
void handleSearch() {
    int row = 0;
    int column = 0;
    if (!readInt("  Row    : ", row)) { return; }
    if (!readInt("  Column : ", column)) { return; }

    if (!isInside(row, column)) {
        cout << "  [MAIN] Cell (" << row << "," << column
             << ") is outside the maze (" << mazeRows << "x" << mazeColumns << ")." << endl;
        return;
    }

    int cellKey = calculateKey(row, column, mazeColumns);
    cell foundCell;
    if (searchVisited(cellKey, foundCell)) {
        cout << "  [BST] Cell (row " << foundCell.row << ", column " << foundCell.column
             << ", key " << foundCell.cellKey << ") was VISITED during the exploration." << endl;
    }
    else {
        cout << "  [BST] Cell (row " << row << ", column " << column << ", key " << cellKey
             << ") was NOT visited." << endl;
    }
}

// menu option 10 : remove a cell from the list and the tree
void handleRemove() {
    int row    = 0;
    int column = 0;
    if (!readInt("  Row    : ", row)) { return; }
    if (!readInt("  Column : ", column)) { return; }

    if (!isInside(row, column)) {
        cout << "  [MAIN] Cell (" << row << "," << column
             << ") is outside the maze (" << mazeRows << "x" << mazeColumns << ")." << endl;
        return;
    }

    int  cellKey = calculateKey(row, column, mazeColumns);
    cell foundCell;
    if (!searchVisited(cellKey, foundCell)) {
        cout << "  [MAIN] Cell (" << row << "," << column << ", key " << cellKey
             << ") was not visited , there is nothing to remove." << endl;
        return;
    }

    bool listRemoved = deleteByKey(cellKey);
    setTreeQuiet(true);
    root = deleteTree(root, cellKey);
    setTreeQuiet(false);

    if (cellKey != getStart().cellKey && cellKey != getEnd().cellKey) {
        setCell(row, column, EMPTY_CELL);
    }

    cout << "  [MAIN] Cell (" << row << "," << column << ", key " << cellKey
         << ") removed from the list = " << (listRemoved ? "yes" : "no")
         << " , removed from the BST = yes." << endl;
    cout << "  [MAIN] List size = " << listSize()
         << " , BST size = " << treeSize()
         << " , visited cells = " << visitedCount() << endl;
}

// menu option 9 : load another sample maze
void handleLoad() {
    int sampleNumber = 0;
    if (!readInt("  Sample number (1 small / 2 big / 3 no solution): ", sampleNumber)) {
        return;
    }
    if (loadMaze(sampleNumber)) {
        resetMaze();
        cout << "  [MAIN] Maze loaded (" << mazeRows << " x " << mazeColumns << ")." << endl;
        displayMaze();
    }
}

// menu option 11 : update a record and keep the record consistent
void handleUpdate() {
    int oldRow    = 0;
    int oldColumn = 0;
    int newRow    = 0;
    int newColumn = 0;

    cout << "\n  Current record:" << endl;
    if (!readInt("  Row    : ", oldRow)) { return; }
    if (!readInt("  Column : ", oldColumn)) { return; }
    cout << "  New values:" << endl;
    if (!readInt("  Row    : ", newRow)) { return; }
    if (!readInt("  Column : ", newColumn)) { return; }

    if (!isInside(oldRow, oldColumn) || !isInside(newRow, newColumn)) {
        cout << "  [MAIN] Both cells must be inside the maze (" << mazeRows << "x"
             << mazeColumns << ")." << endl;
        return;
    }

    int oldKey = calculateKey(oldRow, oldColumn, mazeColumns);
    int newKey = calculateKey(newRow, newColumn, mazeColumns);

    cell oldCell;
    if (!searchVisited(oldKey, oldCell)) {
        cout << "  [MAIN] Cell (" << oldRow << "," << oldColumn << ", key " << oldKey
             << ") was not visited , nothing to update." << endl;
        return;
    }
    if (oldKey == newKey) {
        cout << "  [MAIN] The new cell is the same as the current one , nothing changed." << endl;
        return;
    }
    if (getCell(newRow, newColumn) == WALL) {
        cout << "  [MAIN] Cell (" << newRow << "," << newColumn
             << ") is a wall , a record cannot move into a wall." << endl;
        return;
    }
    cell existingCell;
    if (searchVisited(newKey, existingCell)) {
        cout << "  [MAIN] Cell (" << newRow << "," << newColumn << ", key " << newKey
             << ") is already in the record , duplicate rejected." << endl;
        return;
    }

    cell newCell;
    newCell.row     = newRow;
    newCell.column  = newColumn;
    newCell.cellKey = newKey;

    bool listUpdated = updateByKey(oldKey, newCell);
    setTreeQuiet(true);
    root = deleteTree(root, oldKey);
    root = insertTree(root, newCell, mazeColumns);
    setTreeQuiet(false);

    if (oldKey != getStart().cellKey && oldKey != getEnd().cellKey) {
        setCell(oldRow, oldColumn, EMPTY_CELL);
    }
    markVisited(newRow, newColumn);

    cout << "  [MAIN] Record moved from (" << oldRow << "," << oldColumn << ", key " << oldKey
         << ") to (" << newRow << "," << newColumn << ", key " << newKey
         << ") , list updated = " << (listUpdated ? "yes" : "no") << endl;
    cout << "  [MAIN] List size = " << listSize()
         << " , BST size = " << treeSize()
         << " , visited cells = " << visitedCount() << endl;
}

int main() {
    loadMaze(1);
    cout << "Maze Exploration Console ready." << endl;

    bool keepRunning = true;
    while (keepRunning) {
        displayMenu();

        string choiceLine;
        if (!getline(cin, choiceLine)) {
            cout << "\nEnd of input - closing the program safely." << endl;
            break;
        }

        int choice = -1;
        istringstream choiceStream(choiceLine);
        if (!(choiceStream >> choice)) {
            cout << "  [INPUT ERROR] \"" << choiceLine
                 << "\" is not a valid option. Please enter 0-11." << endl;
            continue;
        }

        switch (choice) {
            case 1:
                cout << endl;
                displayMaze();
                break;

            case 2:
                handleDFS();
                break;

            case 3:
                handleBFS();
                break;

            case 4:
                cout << endl;
                displayList();
                break;

            case 5:
                handleSearch();
                break;

            case 6:
                cout << endl;
                displayTraversals();
                break;

            case 7: {
                cell demoCell;
                cell startCell = getStart();
                cell endCell   = getEnd();

                cout << "\n  [STACK] size = " << stackSize()
                     << " , empty = " << (isStackEmpty() ? "yes" : "no") << endl;
                push(startCell);
                push(endCell);
                peek(demoCell);
                cout << "  [STACK] pushed 2 cells -> size = " << stackSize()
                     << " , peek (top) = (" << demoCell.row << "," << demoCell.column << ")" << endl;
                while (!isStackEmpty()) {
                    pop(demoCell);
                }

                cout << "  [QUEUE] size = " << queueSize()
                     << " , empty = " << (isQueueEmpty() ? "yes" : "no") << endl;
                enqueue(startCell);
                enqueue(endCell);
                getFront(demoCell);
                cout << "  [QUEUE] enqueued 2 cells -> size = " << queueSize()
                     << " , front = (" << demoCell.row << "," << demoCell.column << ")" << endl;
                while (!isQueueEmpty()) {
                    dequeue(demoCell);
                }

                cout << "  [LIST]  size = " << listSize()
                     << " , empty = " << (isListEmpty() ? "yes" : "no") << endl;
                cout << "  [BST]   size = " << treeSize()
                     << " , empty = " << (isTreeEmpty(root) ? "yes" : "no")
                     << " , full = " << (isTreeFull() ? "yes" : "no") << endl;
                cout << "  [MAZE]  visited cells = " << visitedCount() << endl;
                break;
            }

            case 8:
                resetMaze();
                cout << "  [MAIN] Exploration reset: visited marks, list and BST cleared." << endl;
                break;

            case 9:
                handleLoad();
                break;

            case 10:
                handleRemove();
                break;

            case 11:
                handleUpdate();
                break;

            case 0:
                keepRunning = false;
                break;

            default:
                cout << "  [INPUT ERROR] Option " << choice
                     << " does not exist. Please enter 0-11." << endl;
                break;
        }
    }

    resetMaze();
    cout << "Program closed safely. Goodbye." << endl;
    return 0;
}
