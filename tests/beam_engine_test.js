"use strict";

const test = require("node:test");
const assert = require("node:assert/strict");
const { GridInputError, validateAndTrace } = require("../beamEngine");

test("validates and traces a layout with all detectors reached", () => {
  const result = validateAndTrace(">D");
  assert.equal(result.metrics.detectorsLit, 1);
  assert.equal(result.metrics.detectorCount, 1);
  assert.equal(result.metrics.verdict, "PASS");
  assert.match(result.report, /^Detectors lit: 1 of 1/m);
});

test("keeps splitter traversal order and reports repeated states", () => {
  const split = validateAndTrace(".D..\n>B..\n....");
  assert.equal(split.metrics.detectorsLit, 1);
  assert.deepEqual(split.steps.slice(0, 3), [
    "(1,0) RIGHT [>]",
    "(1,1) RIGHT [B]",
    "(0,1) UP [D]"
  ]);

  const loop = validateAndTrace("/>.\\\n....\n....\n\\../");
  assert.equal(loop.metrics.revisits, 1);
});

test("stops at walls and fails when a keep-out cell is reached", () => {
  const wall = validateAndTrace(">W.");
  assert.equal(wall.metrics.litCells, 1);

  const keepout = validateAndTrace(">X");
  assert.equal(keepout.metrics.keepouts, 1);
  assert.equal(keepout.metrics.verdict, "FAIL");
  assert.match(keepout.report, /Keep-out cells reached: 1 at \(0,1\)/);
});

test("preserves grid validation errors and accepts CRLF and trailing blank lines", () => {
  assert.equal(validateAndTrace(">.\r\n\r\n").metrics.verdict, "PASS");
  assert.throws(() => validateAndTrace("..\n"), {
    name: "GridInputError",
    message: "No laser found (need exactly one of > < ^ v)"
  });
  assert.throws(() => validateAndTrace(">.\n\n.."), {
    name: "GridInputError",
    message: "Blank line inside the grid before row 1"
  });
  assert.throws(() => validateAndTrace(">?\n"), GridInputError);
});
