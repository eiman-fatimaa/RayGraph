// baseline.h - OWNER: P4. Same trace but visited[row][col][dir] is a plain boolean array.
#ifndef BASELINE_H
#define BASELINE_H
#include "grid.h"
#include "queue.h"
#include "tracer.h"

// Must give the same TraceResult as traceGrid. ops counts visited-array checks.
void traceBaseline(const Grid& g, TraceResult& r, long& ops);

// ---- P4: write the function body below ----

#endif
