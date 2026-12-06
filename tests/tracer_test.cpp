#include <iostream>
#include "../tracer.h"

static int failures = 0;

static void check(bool condition, const char* message) {
    std::cout << (condition ? "ok    " : "FAIL  ") << message << "\n";
    if (!condition) failures++;
}

static Grid makeGrid(const char* const rows[], int rowCount, int colCount,
                     int laserRow, int laserCol, int laserDir, int detectors) {
    Grid grid;
    grid.rows = rowCount;
    grid.cols = colCount;
    grid.laserRow = laserRow;
    grid.laserCol = laserCol;
    grid.laserDir = laserDir;
    grid.detectorCount = detectors;
    for (int r = 0; r < rowCount; r++) {
        for (int c = 0; c < colCount; c++) {
            grid.cells[r][c] = rows[r][c];
        }
    }
    return grid;
}

int main() {
    const char* splitterRows[] = {".v.", "DB.", ".D."};
    Grid splitter = makeGrid(splitterRows, 3, 3, 0, 1, 2, 2);
    TraceResult result;
    traceGrid(splitter, result);
    check(result.detectorsLit == 2, "splitter emits straight and slash-turned beams");
    check(result.detectorLit[1][0] && result.detectorLit[2][1],
          "splitter reaches both expected detectors");

    const char* loopRows[] = {"/>.\\", "....", "....", "\\../"};
    Grid loop = makeGrid(loopRows, 4, 4, 0, 1, 1, 0);
    traceGrid(loop, result);
    check(result.revisits == 1, "mirror loop stops on the repeated laser state");

    const char* wallRows[] = {">W."};
    Grid wall = makeGrid(wallRows, 1, 3, 0, 0, 1, 0);
    traceGrid(wall, result);
    check(result.litCells == 1 && !result.lit[0][1],
          "beam stops before a wall without lighting it");

    const char* edgeRows[] = {"^.."};
    Grid edge = makeGrid(edgeRows, 1, 3, 0, 0, 0, 0);
    traceGrid(edge, result);
    check(result.litCells == 1 && result.revisits == 0,
          "beam directed off-grid ends without adding a state");

    std::cout << (failures == 0 ? "ALL PASSED" : "SOME FAILED") << "\n";
    return failures;
}
