// grid.h - OWNER: P1. Grid storage, loading and validation.
#ifndef GRID_H
#define GRID_H
#include <istream>

const int MAX_SIZE = 50;

struct Grid {
	char cells[MAX_SIZE][MAX_SIZE];
	int rows;
	int cols;
	int laserRow;
	int laserCol;
	int laserDir;        // 0 = up, 1 = right, 2 = down, 3 = left
	int detectorCount;   // number of 'D' cells
};

// Reads the layout from in. Allowed: . W / \\ B D X and exactly one of > < ^ v.
// Rejects: unknown character, no laser, more than one laser, uneven rows,
// empty input, more than 50 rows or 50 columns.
// Returns true on success. On failure returns false and writes a message into err.
bool loadGrid(std::istream& in, Grid& g, char* err, int errSize);

// ---- P1: write the function body below ----

#endif
