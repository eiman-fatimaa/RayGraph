"use strict";

const DIRECTIONS = [
  { row: -1, col: 0, name: "UP" },
  { row: 0, col: 1, name: "RIGHT" },
  { row: 1, col: 0, name: "DOWN" },
  { row: 0, col: -1, name: "LEFT" }
];
const ALLOWED_CELLS = new Set([".", "W", "/", "\\", "B", "D", "X", "^", ">", "v", "<"]);

class GridInputError extends Error {
  constructor(message) {
    super(message);
    this.name = "GridInputError";
  }
}

function laserDirection(cell) {
  if (cell === "^") return 0;
  if (cell === ">") return 1;
  if (cell === "v") return 2;
  if (cell === "<") return 3;
  return -1;
}

function turnDirection(direction, mirror) {
  if (mirror === "/") return direction ^ 1;
  if (mirror === "\\") return 3 - direction;
  return direction;
}

function parseGrid(text) {
  const lines = text.split("\n");
  if (lines[lines.length - 1] === "") lines.pop();

  const rows = [];
  let cols = 0;
  let laser = null;
  let laserCount = 0;
  let detectorCount = 0;
  let sawBlank = false;

  for (const rawLine of lines) {
    const row = rawLine.endsWith("\r") ? rawLine.slice(0, -1) : rawLine;
    if (row.length === 0) {
      sawBlank = true;
      continue;
    }
    if (sawBlank) {
      throw new GridInputError(`Blank line inside the grid before row ${rows.length}`);
    }
    if (rows.length >= 50) {
      throw new GridInputError("Grid has more than 50 rows");
    }
    if (rows.length === 0) {
      if (row.length > 50) {
        throw new GridInputError(`Grid is ${row.length} columns wide, maximum is 50`);
      }
      cols = row.length;
    } else if (row.length !== cols) {
      throw new GridInputError(
        `Uneven rows: row ${rows.length} has ${row.length} columns, expected ${cols}`
      );
    }

    for (let col = 0; col < row.length; col++) {
      const cell = row[col];
      if (!ALLOWED_CELLS.has(cell)) {
        throw new GridInputError(`Unknown character '${cell}' at row ${rows.length}, column ${col}`);
      }
      if (cell === "D") detectorCount++;
      const direction = laserDirection(cell);
      if (direction !== -1) {
        laserCount++;
        laser = { row: rows.length, col, direction };
      }
    }
    rows.push(row);
  }

  if (rows.length === 0) throw new GridInputError("Input is empty");
  if (laserCount === 0) {
    throw new GridInputError("No laser found (need exactly one of > < ^ v)");
  }
  if (laserCount > 1) {
    throw new GridInputError("More than one laser found (need exactly one)");
  }

  return { rows, cols, laser, detectorCount };
}

function traceGrid(grid) {
  const queue = [grid.laser];
  const visited = new Set();
  const lit = new Set();
  const detectorLit = new Set();
  const violations = new Set();
  const steps = [];
  let queueIndex = 0;
  let revisits = 0;

  while (queueIndex < queue.length) {
    const beam = queue[queueIndex++];
    const stateKey = `${beam.row},${beam.col},${beam.direction}`;
    if (visited.has(stateKey)) {
      revisits++;
      continue;
    }
    visited.add(stateKey);

    const cellKey = `${beam.row},${beam.col}`;
    const cell = grid.rows[beam.row][beam.col];
    lit.add(cellKey);
    steps.push(`(${beam.row},${beam.col}) ${DIRECTIONS[beam.direction].name}${cell === "." ? "" : ` [${cell}]`}`);

    if (cell === "D") {
      detectorLit.add(cellKey);
      continue;
    }
    if (cell === "X") {
      violations.add(cellKey);
      continue;
    }

    let direction = beam.direction;
    if (cell === "/" || cell === "\\") direction = turnDirection(direction, cell);
    if (cell === "B") {
      enqueueNext(grid, queue, beam, turnDirection(direction, "/"));
      enqueueNext(grid, queue, beam, direction);
      continue;
    }
    enqueueNext(grid, queue, beam, direction);
  }

  const unlitDetectors = [];
  const reachedKeepouts = [];
  for (let row = 0; row < grid.rows.length; row++) {
    for (let col = 0; col < grid.cols; col++) {
      const key = `${row},${col}`;
      if (grid.rows[row][col] === "D" && !detectorLit.has(key)) {
        unlitDetectors.push(`(${row},${col})`);
      }
      if (violations.has(key)) reachedKeepouts.push(`(${row},${col})`);
    }
  }

  const verdict = detectorLit.size === grid.detectorCount && violations.size === 0 ? "PASS" : "FAIL";
  const report = [
    `Detectors lit: ${detectorLit.size} of ${grid.detectorCount}`,
    ...(unlitDetectors.length > 0
      ? [`Unlit detectors (row, col from 0, top-left): ${unlitDetectors.join(" ")}`]
      : []),
    `Keep-out cells reached: ${violations.size}${reachedKeepouts.length > 0
      ? ` at ${reachedKeepouts.join(" ")}`
      : ""}`,
    `Cells lit: ${lit.size}`,
    `Revisits: ${revisits}`,
    `Verdict: ${verdict}`
  ].join("\n");

  return {
    report,
    steps,
    metrics: {
      detectorsLit: detectorLit.size,
      detectorCount: grid.detectorCount,
      keepouts: violations.size,
      litCells: lit.size,
      revisits,
      verdict
    }
  };
}

function enqueueNext(grid, queue, beam, direction) {
  const nextRow = beam.row + DIRECTIONS[direction].row;
  const nextCol = beam.col + DIRECTIONS[direction].col;
  if (nextRow >= 0 && nextRow < grid.rows.length &&
      nextCol >= 0 && nextCol < grid.cols &&
      grid.rows[nextRow][nextCol] !== "W") {
    queue.push({ row: nextRow, col: nextCol, direction });
  }
}

function validateAndTrace(text) {
  return traceGrid(parseGrid(text));
}

module.exports = { GridInputError, parseGrid, traceGrid, validateAndTrace };
