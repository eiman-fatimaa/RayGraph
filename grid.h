// grid.h - OWNER: P1. Grid storage, loading and validation.
#ifndef GRID_H
#define GRID_H
#include <istream>
#include <cstdio>
#include <cstring>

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

// Reads the layout from in. Allowed: . W / \ B D X and exactly one of > < ^ v.
// Rejects: unknown character, no laser, more than one laser, uneven rows,
// empty input, more than 50 rows or 50 columns.
// Returns true on success. On failure returns false and writes a message into err.
bool loadGrid(std::istream& in, Grid& g, char* err, int errSize);

// ---- P1: write the function body below ----

// Copies text into err without ever overflowing it, then returns false.
static bool gridFail(char* err, int errSize, const char* text) {
	if (errSize > 0) {
		int i = 0;
		while (text[i] != '\0' && i < errSize - 1) {
			err[i] = text[i];
			i++;
		}
		err[i] = '\0';
	}
	return false;
}

// Returns 0..3 for the laser characters ^ > v <, or -1 for anything else.
static int laserDirection(char c) {
	if (c == '^') return 0;
	if (c == '>') return 1;
	if (c == 'v') return 2;
	if (c == '<') return 3;
	return -1;
}

static bool isAllowedChar(char c) {
	return c == '.' || c == 'W' || c == '/' || c == '\\' ||
	       c == 'B' || c == 'D' || c == 'X' || laserDirection(c) != -1;
}

bool loadGrid(std::istream& in, Grid& g, char* err, int errSize) {
	const int LINE_LEN = 256;
	char line[LINE_LEN];
	char msg[200];

	g.rows = 0;
	g.cols = 0;
	g.laserRow = -1;
	g.laserCol = -1;
	g.laserDir = -1;
	g.detectorCount = 0;

	int lasers = 0;
	bool sawBlank = false;

	while (in.getline(line, LINE_LEN)) {
		int len = (int)std::strlen(line);
		if (len > 0 && line[len - 1] == '\r') {      // Windows line ending
			line[len - 1] = '\0';
			len--;
		}
		if (len == 0) {                              // blank lines are only fine at the end
			sawBlank = true;
			continue;
		}
		if (sawBlank) {
			std::sprintf(msg, "Blank line inside the grid before row %d", g.rows);
			return gridFail(err, errSize, msg);
		}
		if (g.rows >= MAX_SIZE) {
			return gridFail(err, errSize, "Grid has more than 50 rows");
		}
		if (g.rows == 0) {                           // first row decides the width
			if (len > MAX_SIZE) {
				std::sprintf(msg, "Grid is %d columns wide, maximum is 50", len);
				return gridFail(err, errSize, msg);
			}
			g.cols = len;
		} else if (len != g.cols) {
			std::sprintf(msg, "Uneven rows: row %d has %d columns, expected %d",
			             g.rows, len, g.cols);
			return gridFail(err, errSize, msg);
		}

		for (int c = 0; c < len; c++) {
			char ch = line[c];
			if (!isAllowedChar(ch)) {
				std::sprintf(msg, "Unknown character '%c' at row %d, column %d",
				             ch, g.rows, c);
				return gridFail(err, errSize, msg);
			}
			g.cells[g.rows][c] = ch;
			if (ch == 'D') {
				g.detectorCount++;
			}
			int d = laserDirection(ch);
			if (d != -1) {
				lasers++;
				g.laserRow = g.rows;
				g.laserCol = c;
				g.laserDir = d;
			}
		}
		g.rows++;
	}

	// getline fails without reaching end of file when a line overflows the buffer
	if (in.fail() && !in.eof()) {
		return gridFail(err, errSize, "A row is far too long (maximum is 50 columns)");
	}
	if (g.rows == 0) {
		return gridFail(err, errSize, "Input is empty");
	}
	if (lasers == 0) {
		return gridFail(err, errSize, "No laser found (need exactly one of > < ^ v)");
	}
	if (lasers > 1) {
		return gridFail(err, errSize, "More than one laser found (need exactly one)");
	}
	return true;
}

#endif