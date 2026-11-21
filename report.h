// report.h - OWNER: P1. Report text and PASS/FAIL verdict.
#ifndef REPORT_H
#define REPORT_H
#include "grid.h"
#include "tracer.h"

// PASS when every detector is lit and no keep-out cell is reached. Zero detectors is allowed.
bool computeVerdict(const Grid& g, const TraceResult& r);

// Prints: detectors lit out of total, unlit detectors, keep-out cells reached,
// cells lit, revisits, and the verdict.
void printReport(const Grid& g, const TraceResult& r);

// ---- P1: write the function bodies below ----

#endif
