// tracer.h - OWNER: P3. Direction tables, turn rules, key encoding and the tracing loop.
#ifndef TRACER_H
#define TRACER_H
#include "grid.h"
#include "queue.h"
#include "avl.h"

struct TraceResult {
	bool lit[MAX_SIZE][MAX_SIZE];           // cell reached by any beam
	bool detectorLit[MAX_SIZE][MAX_SIZE];   // 'D' cell reached
	bool violation[MAX_SIZE][MAX_SIZE];     // 'X' cell reached
	int litCells;                           // number of true entries in lit
	int detectorsLit;
	int violationCount;
	int revisits;                           // beams stopped because the state was already visited
};

const int DR[4] = {-1, 0, 1, 0};            // row change per direction
const int DC[4] = {0, 1, 0, -1};            // column change per direction

int  turnDirection(int dir, char mirror);   // mirror is '/' or '\\'; returns new direction
int  makeKey(int row, int col, int dir, int cols); // (row * cols + col) * 4 + dir
bool insideGrid(const Grid& g, int row, int col);

// Fills r completely (initialise it to zero at the start).
void traceGrid(const Grid& g, TraceResult& r);

// ---- P3: write the function bodies below ----

// Direction enumeration
enum Direction {
    UP = 0,
    RIGHT = 1,
    DOWN = 2,
    LEFT = 3
};

// Changes direction after hitting a mirror
int turnDirection(int dir, char mirror) {
    if (mirror == '/') {
        return dir ^ 1;
    }
    if (mirror == '\\') {
        return 3 - dir;
    }
    return dir;
}

// Generates a unique key for each cell and direction
int makeKey(int row, int col, int dir, int cols) {
    return (row * cols + col) * 4 + dir;
}

// Checks whether a position is inside the grid
bool insideGrid(const Grid& g, int row, int col) {
    return row >= 0 && row < g.rows &&
           col >= 0 && col < g.cols;
}

// Traces laser beams through the optical table
void traceGrid(const Grid& g, TraceResult& r) {
    // Initialize result arrays
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {

            r.lit[i][j] = false;
            r.detectorLit[i][j] = false;
            r.violation[i][j] = false;
        }
    }

    r.litCells = 0;
    r.detectorsLit = 0;
    r.violationCount = 0;
    r.revisits = 0;

    // Initialize queue and AVL tree
    BeamQueue pending;
    queueInit(pending);

    AvlNode* visited = nullptr;

    // Add starting laser beam
    enqueue(
        pending,
        g.laserRow,
        g.laserCol,
        g.laserDir
    );

    // Process beams until queue becomes empty
    while (!isEmpty(pending)) {
        Beam current;
        if (!dequeue(pending, current)) {
            break;
        }
        int row = current.row;
        int col = current.col;
        int dir = current.dir;

        // Check grid boundaries
        if (!insideGrid(g, row, col)) {
            continue;
        }
        char cell = g.cells[row][col];
        // Stop before entering a wall
        if (cell == 'W') {
            continue;
        }
        // Generate state key
        int key = makeKey(row, col, dir, g.cols);

        // Check whether this state was already visited
        if (avlSearch(visited, key)) {
            r.revisits++;
            continue;
        }

        // Insert state into AVL tree
        visited = avlInsert(visited, key);

        // Mark cell as illuminated
        r.lit[row][col] = true;

        // Handle unsafe cell
        if (cell == 'X') {
            r.violation[row][col] = true;
            continue;
        }

        // Handle detector
        if (cell == 'D') {
            r.detectorLit[row][col] = true;
            continue;
        }

        // Handle mirrors
        if (cell == '/' || cell == '\\') {
            dir = turnDirection(dir, cell);
        }

        // Calculate next position
        int nextRow = row + DR[dir];
        int nextCol = col + DC[dir];

        // Handle beam splitter
        if (cell == 'B') {

        // First beam continues straight
        enqueue(pending, nextRow, nextCol, dir);

        // Second beam turns 90 degrees anticlockwise
        int secondDir = (dir + 3) % 4;
        int secondRow = row + DR[secondDir];
        int secondCol = col + DC[secondDir];

        enqueue(pending, secondRow, secondCol, secondDir);
        continue;
        }

        // Continue normal beam
        enqueue(
            pending,
            nextRow,
            nextCol,
            dir
        );
    }
    // Count unique results
    for (int i = 0; i < g.rows; i++) {
        for (int j = 0; j < g.cols; j++) {
            if (r.lit[i][j]) {
                r.litCells++;
            }
            if (r.detectorLit[i][j]) {
                r.detectorsLit++;
            }
            if (r.violation[i][j]) {
                r.violationCount++;
            }
        }
    }
    // Release dynamically allocated memory
    queueFree(pending);
    avlFree(visited);
}
#endif