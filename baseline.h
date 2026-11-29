// baseline.h - OWNER: P4. Same trace but visited[row][col][dir] is a plain boolean array.
#ifndef BASELINE_H
#define BASELINE_H
#include "grid.h"
#include "queue.h"
#include "tracer.h"

// Must give the same TraceResult as traceGrid. ops counts visited-array checks.
void traceBaseline(const Grid& g, TraceResult& r, long& ops);

// ---- P4: write the function body below ----

static void baselineAdvance(const Grid& g, BeamQueue& q, int row, int col, int dir) {
    int nr = row + DR[dir];
    int nc = col + DC[dir];
    if (insideGrid(g, nr, nc) && g.cells[nr][nc] != 'W') {
        enqueue(q, nr, nc, dir);
    }
}

void traceBaseline(const Grid& g, TraceResult& r, long& ops) {
    // start from an all-zero result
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
    ops = 0;

    // visited[row][col][dir] replaces the AVL tree
    static bool visited[MAX_SIZE][MAX_SIZE][4];
    for (int i = 0; i < g.rows; i++) {
        for (int j = 0; j < g.cols; j++) {
            for (int d = 0; d < 4; d++) {
                visited[i][j][d] = false;
            }
        }
    }

    BeamQueue q;
    queueInit(q);
    enqueue(q, g.laserRow, g.laserCol, g.laserDir);

    Beam b;
    while (dequeue(q, b)) {
        ops++;                                  // one visited-array check per dequeue
        if (visited[b.row][b.col][b.dir]) {
            r.revisits++;
            continue;
        }
        visited[b.row][b.col][b.dir] = true;

        if (!r.lit[b.row][b.col]) {
            r.lit[b.row][b.col] = true;
            r.litCells++;
        }

        char cell = g.cells[b.row][b.col];
        if (cell == 'D') {
            if (!r.detectorLit[b.row][b.col]) {
                r.detectorLit[b.row][b.col] = true;
                r.detectorsLit++;
            }
            continue;
        }
        if (cell == 'X') {
            if (!r.violation[b.row][b.col]) {
                r.violation[b.row][b.col] = true;
                r.violationCount++;
            }
            continue;
        }

        int d = b.dir;
        if (cell == '/' || cell == '\\') {
            d = turnDirection(d, cell);
        }
        if (cell == 'B') {
            baselineAdvance(g, q, b.row, b.col, turnDirection(d, '/')); // second beam FIRST
        }
        baselineAdvance(g, q, b.row, b.col, d);                         // then straight/turned beam
    }
    queueFree(q);
}


#endif
