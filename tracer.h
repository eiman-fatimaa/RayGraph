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

// Traces every beam using BeamQueue (queue.h) and the AVL tree (avl.h).
// Fills r completely (initialise it to zero at the start).
void traceGrid(const Grid& g, TraceResult& r);

// ---- P3: write the function bodies below ----

#endif
