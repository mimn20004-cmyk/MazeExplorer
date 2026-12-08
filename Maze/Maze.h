// Maze.h
// Member 5 - Maze Engine
// Common Cell structure + Maze class (2D grid)

#ifndef MAZE_H
#define MAZE_H

// ---------- Constants ----------
const int MAX_MAZE_SIZE = 20;
const int DEFAULT_MAZE_ROWS = 7;
const int DEFAULT_MAZE_COLUMNS = 7;

const char WALL_SYMBOL = '#';
const char EMPTY_SYMBOL = '.';
const char START_SYMBOL = 'S';
const char END_SYMBOL = 'E';
const char VISITED_SYMBOL = 'o';
const char PATH_SYMBOL = '*';

// ---------- Common Cell structure (shared by all members) ----------
// cellKey = row * numberOfColumns + column   (zero-based indexing)
struct Cell
{
    int row;
    int column;
    int cellKey;
};

// ---------- Maze class ----------
class Maze
{
private:
    char grid[MAX_MAZE_SIZE][MAX_MAZE_SIZE];
    int mazeRows;
    int mazeColumns;
    Cell startPoint;
    Cell endPoint;

    void CopyLayout(const char* layout[], int rows, int columns);

public:
    Maze();

    // Loading mazes: 1 = small, 2 = large, 3 = no solution
    void LoadMaze(int mazeNumber);

    // Cell helpers
    Cell MakeCell(int row, int column) const;
    bool IsInsideMaze(int row, int column) const;
    bool IsWall(int row, int column) const;
    bool IsValidMove(int row, int column) const;
    int GetNeighbors(const Cell& currentCell, Cell neighbors[]) const;

    // Start and end points (return false and print a message if invalid)
    bool SetStartPoint(int row, int column);
    bool SetEndPoint(int row, int column);
    Cell GetStartPoint() const;
    Cell GetEndPoint() const;

    // Used by DFS and BFS
    bool IsVisited(const Cell& cell) const;
    void MarkVisited(const Cell& cell);
    void MarkPath(const Cell& cell);

    // Information
    int GetMazeRows() const;
    int GetMazeColumns() const;
    int CountVisitedCells() const;
    int CountPathCells() const;

    void ResetExploration();
    void DisplayMaze() const;
};

#endif
