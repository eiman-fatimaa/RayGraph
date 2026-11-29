// report.h - OWNER: P1. Report text and PASS/FAIL verdict.
#ifndef REPORT_H
#define REPORT_H
#include <iostream>
#include "grid.h"
#include "tracer.h"

using namespace std;
// PASS when every detector is lit and no keep-out cell is reached. Zero detectors is allowed.
bool computeVerdict(const Grid& g, const TraceResult& r);

// Prints: detectors lit out of total, unlit detectors, keep-out cells reached,
// cells lit, revisits, and the verdict.
void printReport(const Grid& g, const TraceResult& r);

// ---- P1: write the function bodies below ----

bool computeVerdict(const Grid& g, const TraceResult& r) {
	// With zero detectors, 0 == 0 holds, so only keep-out cells can cause a FAIL.
	return r.detectorsLit == g.detectorCount && r.violationCount == 0;
}

void printReport(const Grid& g, const TraceResult& r) {
	cout << "Detectors lit: " << r.detectorsLit << " of " << g.detectorCount << "\n";

	int unlit = g.detectorCount - r.detectorsLit;
	if (unlit > 0) {
		cout << "Unlit detectors (row, col from 0, top-left):";
		for (int i = 0; i < g.rows; i++) {
			for (int j = 0; j < g.cols; j++) {
				if (g.cells[i][j] == 'D' && !r.detectorLit[i][j]) {
					cout << " (" << i << "," << j << ")";
				}
			}
		}
		cout << "\n";
	}

	cout << "Keep-out cells reached: " << r.violationCount;
	if (r.violationCount > 0) {
		cout << " at";
		for (int i = 0; i < g.rows; i++) {
			for (int j = 0; j < g.cols; j++) {
				if (r.violation[i][j]) {
					cout << " (" << i << "," << j << ")";
				}
			}
		}
	}
	cout << "\n";

	cout << "Cells lit: " << r.litCells << "\n";
	cout << "Revisits: " << r.revisits << "\n";
	cout << "Verdict: " << (computeVerdict(g, r) ? "PASS" : "FAIL") << "\n";
}

#endif