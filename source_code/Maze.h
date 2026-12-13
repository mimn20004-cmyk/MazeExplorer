#include <iostream>
using namespace std;

const char WALL       = '#';
const char EMPTY_CELL = '.';
const char START      = 'S';
const char END_CELL   = 'E';
const char SEEN       = 'v';
const char PATH       = '*';

static char grid[MAX_MAZE][MAX_MAZE];
static char show[MAX_MAZE][MAX_MAZE];

static bool  seen[MAX_MAZE][MAX_MAZE];
static int   mazeRows     = 0;
static int   mazeColumns  = 0;
static cell  startCell;
static cell  endCell;

static Node* root = NULL;

bool setMazeSize(int rows, int columns) {
    if (rows <= 0 || rows > MAX_MAZE || columns <= 0 || columns > MAX_MAZE) {
        cout << "[MAZE] Invalid maze size " << rows << " x " << columns
             << ". Allowed range is 1.." << MAX_MAZE << "." << endl;
        return false;
    }
    mazeRows    = rows;
    mazeColumns = columns;

    for (int row = 0; row < mazeRows; ++row) {
        for (int column = 0; column < mazeColumns; ++column) {
            grid[row][column] = EMPTY_CELL;
            show[row][column] = EMPTY_CELL;
            seen[row][column] = false;
        }
    }
    return true;
}

bool isInside(int row, int column) {
    return (row >= 0 && row < mazeRows && column >= 0 && column < mazeColumns);
}

bool setCell(int row, int column, char symbol) {
    if (!isInside(row, column)) {
        cout << "[MAZE] Invalid cell (" << row << "," << column << ")" << endl;
        return false;
    }
    grid[row][column] = symbol;
    show[row][column] = symbol;
    return true;
}

char getCell(int row, int column) {
    if (!isInside(row, column)) {
        return WALL;
    }
    return show[row][column];
}

bool setStart(int row, int column) {
    if (!isInside(row, column)) {
        cout << "[MAZE] Start point (" << row << "," << column
             << ") is outside the maze." << endl;
        return false;
    }
    if (grid[row][column] == WALL) {
        cout << "[MAZE] Start point (" << row << "," << column
             << ") cannot be a wall." << endl;
        return false;
    }
    grid[row][column] = START;
    show[row][column] = START;
    startCell.row     = row;
    startCell.column  = column;
    startCell.cellKey = calculateKey(row, column, mazeColumns);
    return true;
}

bool setEnd(int row, int column) {
    if (!isInside(row, column)) {
        cout << "[MAZE] End point (" << row << "," << column
             << ") is outside the maze." << endl;
        return false;
    }
    if (grid[row][column] == WALL) {
        cout << "[MAZE] End point (" << row << "," << column
             << ") cannot be a wall." << endl;
        return false;
    }
    grid[row][column] = END_CELL;
    show[row][column] = END_CELL;
    endCell.row     = row;
    endCell.column  = column;
    endCell.cellKey = calculateKey(row, column, mazeColumns);
    return true;
}

cell getStart() {
    return startCell;
}

cell getEnd() {
    return endCell;
}

void displayMaze() {
    if (mazeRows == 0 || mazeColumns == 0) {
        cout << "[MAZE] There is no maze loaded yet." << endl;
        return;
    }

    cout << "      ";
    for (int column = 0; column < mazeColumns; ++column) {
        cout << column % 10;
    }
    cout << endl;

    for (int row = 0; row < mazeRows; ++row) {
        cout << "  ";
        if (row < 10) {
            cout << " ";
        }
        cout << row << "  ";
        for (int column = 0; column < mazeColumns; ++column) {
            cout << getCell(row, column);
        }
        cout << endl;
    }

    cout << "  Legend: " << WALL << " wall,  " << EMPTY_CELL
         << " empty,  " << START << " start,  " << END_CELL
         << " end,  " << SEEN << " visited,  " << PATH
         << " final path" << endl;
}

int getNeighbors(int row, int column, cell neighbors[4]) {
    const int rowMove[4]    = {-1, 1, 0, 0};
    const int colMove[4] = {0, 0, -1, 1};
    int neighborCount = 0;

    for (int direction = 0; direction < 4; ++direction) {
        int nextRow    = row + rowMove[direction];
        int nextColumn = column + colMove[direction];

        if (!isInside(nextRow, nextColumn)) {
            continue;
        }
        if (grid[nextRow][nextColumn] == WALL) {
            continue;
        }

        neighbors[neighborCount].row     = nextRow;
        neighbors[neighborCount].column  = nextColumn;
        neighbors[neighborCount].cellKey = calculateKey(nextRow, nextColumn, mazeColumns);
        ++neighborCount;
    }
    return neighborCount;
}

void markVisited(int row, int column) {
    if (!isInside(row, column)) {
        return;
    }
    seen[row][column] = true;
    if (show[row][column] == EMPTY_CELL) {
        show[row][column] = SEEN;
    }
}

void markPath(int row, int column) {
    if (!isInside(row, column)) {
        return;
    }
    if (show[row][column] != START && show[row][column] != END_CELL) {
        show[row][column] = PATH;
    }
}

bool recordCell(const cell& cellValue) {
    insertAtEnd(cellValue);
    root = insertTree(root, cellValue, mazeColumns);
    return true;
}

bool searchVisited(int cellKey, cell& foundCell) {
    return findCell(root, cellKey, foundCell);
}

int visitedCount() {
    return listSize();
}

void displayTraversals() {
    if (root == NULL) {
        cout << "[MAZE] No exploration has been recorded yet." << endl;
        return;
    }
    cout << "Inorder   : ";
    inorder(root);
    cout << endl << "Preorder  : ";
    preorder(root);
    cout << endl << "Postorder : ";
    postorder(root);
    cout << endl;
}

void resetMaze() {
    for (int row = 0; row < mazeRows; ++row) {
        for (int column = 0; column < mazeColumns; ++column) {
            show[row][column]        = grid[row][column];
            seen[row][column] = false;
        }
    }
    head    = clearList();
    root = clearTree(root);
    resetStack();
    resetQueue();
}

bool loadMaze(int sampleNumber) {
    if (sampleNumber == 1) {
        const char* rows[7] = {
            "#########",
            "#S......#",
            "#.#####.#",
            "#.#...#.#",
            "#.#.#.#.#",
            "#...#...#",
            "#######E#"
        };
        setMazeSize(7, 9);
        for (int row = 0; row < 7; ++row) {
            for (int column = 0; column < 9; ++column) {
                setCell(row, column, rows[row][column]);
            }
        }
        setStart(1, 1);
        setEnd(6, 7);
        return true;
    }

    if (sampleNumber == 2) {
        int rows    = 15;
        int columns = 21;
        setMazeSize(rows, columns);

        for (int row = 0; row < rows; ++row) {
            for (int column = 0; column < columns; ++column) {
                setCell(row, column, WALL);
            }
        }
        for (int row = 0; row < rows; ++row) {
            for (int column = 0; column < columns; ++column) {
                if (column == 0 || column == columns - 1 || row == 0 || row == rows - 1) {
                    continue;
                }
                if (row % 2 == 1) {
                    setCell(row, column, EMPTY_CELL);
                }
                else if (column % 4 == 1) {
                    setCell(row, column, EMPTY_CELL);
                }
            }
        }
        setStart(1, 1);
        setEnd(rows - 2, columns - 2);
        return true;
    }

    if (sampleNumber == 3) {
        const char* rows[7] = {
            "#########",
            "#S......#",
            "#.###...#",
            "#.#E#...#",
            "#.###...#",
            "#.......#",
            "#########"
        };
        setMazeSize(7, 9);
        for (int row = 0; row < 7; ++row) {
            for (int column = 0; column < 9; ++column) {
                setCell(row, column, rows[row][column]);
            }
        }
        setStart(1, 1);
        setEnd(3, 3);
        return true;
    }

    cout << "[MAZE] Unknown sample number " << sampleNumber << "." << endl;
    return false;
}
