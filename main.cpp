// main.cpp - OWNER: P1. Reads a layout, traces it, prints the report.
#include <iostream>
#include <fstream>
#include <cstring>
#include "queue.h"
#include "avl.h"
#include "grid.h"
#include "tracer.h"
#include "report.h"
#include "baseline.h"

int main(int argc, char* argv[]) {
    bool compare = false;
    const char* fileName = nullptr;

    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--compare") == 0) {
            compare = true;
        } else if (argv[i][0] == '-') {
            std::cerr << "Error: unknown option '" << argv[i] << "'\n";
            return 1;
        } else if (fileName == nullptr) {
            fileName = argv[i];
        } else {
            std::cerr << "Error: only one input file may be specified\n";
            return 1;
        }
    }

    std::ifstream file;
    std::istream* input = &std::cin;
    if (fileName != nullptr) {
        file.open(fileName);
        if (!file) {
            std::cerr << "Error: cannot open '" << fileName << "'\n";
            return 1;
        }
        input = &file;
    }

    Grid grid;
    char error[200];
    if (!loadGrid(*input, grid, error, sizeof(error))) {
        std::cerr << "Error: " << error << "\n";
        return 1;
    }

    TraceResult result;
    avlCompareCount = 0;
    traceGrid(grid, result);
    printReport(grid, result);

    if (compare) {
        TraceResult baselineResult;
        long baselineOperations = 0;
        traceBaseline(grid, baselineResult, baselineOperations);
        std::cout << "Baseline operations: " << baselineOperations << "\n";
        std::cout << "AVL key comparisons: " << avlCompareCount << "\n";
    }

    return 0;
}
