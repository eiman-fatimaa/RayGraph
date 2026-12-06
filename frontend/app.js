const presets = {
  "4x4": ">../\n....\n..D.\n....",
  loop: "/>.\\\n....\n....\n\\../",
  splitter: "..D.\n>B..\n....",
  wall: ">W.",
  custom: ">."
};

const presetSelect = document.getElementById("preset");
const gridInput = document.getElementById("gridInput");
const gridElement = document.getElementById("grid");
const errorElement = document.getElementById("error");
const stepsElement = document.getElementById("steps");
const engineStatusElement = document.getElementById("engineStatus");
const engineOutputElement = document.getElementById("engineOutput");
const traceButton = document.getElementById("traceButton");

const dr = [-1, 0, 1, 0];
const dc = [0, 1, 0, -1];
const dirNames = ["UP", "RIGHT", "DOWN", "LEFT"];
let traceSequence = 0;

function laserDirection(ch) {
  if (ch === "^") return 0;
  if (ch === ">") return 1;
  if (ch === "v") return 2;
  if (ch === "<") return 3;
  return -1;
}

function turnDirection(dir, mirror) {
  if (mirror === "/") return [1, 0, 3, 2][dir];
  if (mirror === "\\") return [3, 2, 1, 0][dir];
  return dir;
}

function parseGrid(text) {
  const rows = text.replace(/\r/g, "").split("\n").filter((row, index, all) => {
    return row.length > 0 || index === all.length - 1;
  });
  if (rows.length === 0 || rows.some((row) => row.length === 0)) throw new Error("Input is empty");
  if (rows.length > 50) throw new Error("Grid has more than 50 rows");
  const cols = rows[0].length;
  if (cols > 50) throw new Error("Grid is more than 50 columns wide");
  if (!rows.every((row) => row.length === cols)) throw new Error("Uneven rows");

  let laser = null;
  let detectors = 0;
  const allowed = new Set([".", "W", "/", "\\", "B", "D", "X", "^", ">", "v", "<"]);
  for (let r = 0; r < rows.length; r++) {
    for (let c = 0; c < cols; c++) {
      const ch = rows[r][c];
      if (!allowed.has(ch)) throw new Error(`Unknown character '${ch}' at row ${r}, column ${c}`);
      if (ch === "D") detectors++;
      const dir = laserDirection(ch);
      if (dir !== -1) {
        if (laser) throw new Error("More than one laser found");
        laser = { row: r, col: c, dir };
      }
    }
  }
  if (!laser) throw new Error("No laser found");
  return { rows, cols, laser, detectors };
}

function traceGrid(layout) {
  const visited = new Set();
  const lit = new Set();
  const detectorLit = new Set();
  const violation = new Set();
  const queue = [{ ...layout.laser }];
  const steps = [];
  let revisits = 0;

  while (queue.length) {
    const beam = queue.shift();
    const key = `${beam.row},${beam.col},${beam.dir}`;
    if (visited.has(key)) {
      revisits++;
      continue;
    }
    visited.add(key);

    const cellKey = `${beam.row},${beam.col}`;
    lit.add(cellKey);
    const ch = layout.rows[beam.row][beam.col];
    steps.push(`(${beam.row},${beam.col}) ${dirNames[beam.dir]}${ch === "." ? "" : " [" + ch + "]"}`);

    if (ch === "D") {
      detectorLit.add(cellKey);
      continue;
    }
    if (ch === "X") {
      violation.add(cellKey);
      continue;
    }

    let dir = beam.dir;
    if (ch === "/" || ch === "\\") dir = turnDirection(dir, ch);
    if (ch === "B") {
      const splitDir = turnDirection(dir, "/");
      advance(layout, queue, beam.row, beam.col, splitDir);
    }
    advance(layout, queue, beam.row, beam.col, dir);
  }
  return { lit, detectorLit, violation, revisits, steps };
}

function advance(layout, queue, row, col, dir) {
  const nextRow = row + dr[dir];
  const nextCol = col + dc[dir];
  if (nextRow >= 0 && nextRow < layout.rows.length &&
      nextCol >= 0 && nextCol < layout.cols &&
      layout.rows[nextRow][nextCol] !== "W") {
    queue.push({ row: nextRow, col: nextCol, dir });
  }
}

function render(layout, result, engineResult) {
  gridElement.style.gridTemplateColumns = `repeat(${layout.cols}, auto)`;
  gridElement.innerHTML = "";
  const cells = new Map();

  for (let r = 0; r < layout.rows.length; r++) {
    for (let c = 0; c < layout.cols; c++) {
      const ch = layout.rows[r][c];
      const cell = document.createElement("div");
      cell.className = "cell";
      if (laserDirection(ch) !== -1) cell.classList.add("laser");
      if (ch === "D") cell.classList.add("detector");
      if (ch === "X") cell.classList.add("keepout");
      cell.textContent = ch;
      gridElement.appendChild(cell);
      cells.set(`${r},${c}`, cell);
    }
  }

  engineStatusElement.textContent = "Beam tracing...";
  engineStatusElement.className = "engine-status";
  return animateTrace(layout, result, engineResult, cells);
}

async function animateTrace(layout, result, engineResult, cells) {
  const delay = Math.min(90, 5000 / Math.max(1, result.steps.length));
  for (const step of result.steps) {
    const position = step.match(/^\((\d+),(\d+)\)/);
    if (!position) continue;
    const row = Number(position[1]);
    const col = Number(position[2]);
    const cell = cells.get(`${row},${col}`);
    if (!cell) continue;

    cell.classList.add("lit", "beam-current");
    const ch = layout.rows[row][col];
    if (ch === "D") cell.classList.add("lit-detector");
    if (ch === "X") cell.classList.add("reached-keepout");
    await new Promise((resolve) => setTimeout(resolve, delay));
    cell.classList.remove("beam-current");
    if (animationRunId !== traceSequence) return;
  }

  const metrics = engineResult ? engineResult.metrics : {
    detectorsLit: result.detectorLit.size,
    detectorCount: layout.detectors,
    keepouts: result.violation.size,
    litCells: result.lit.size,
    revisits: result.revisits,
    verdict: result.detectorLit.size === layout.detectors && result.violation.size === 0
      ? "PASS"
      : "FAIL"
  };
  const detected = metrics.detectorsLit;
  const keepouts = metrics.keepouts;
  const pass = metrics.verdict === "PASS";
  document.getElementById("detectors").textContent = `${detected} of ${metrics.detectorCount}`;
  document.getElementById("keepouts").textContent = keepouts;
  document.getElementById("cells").textContent = metrics.litCells;
  document.getElementById("revisits").textContent = metrics.revisits;

  const verdict = document.getElementById("verdict");
  verdict.textContent = pass ? "PASS" : "FAIL";
  verdict.className = `verdict ${pass ? "pass" : "fail"}`;
  stepsElement.innerHTML = result.steps.map((step) => `<li>${step}</li>`).join("");
  engineOutputElement.textContent = engineResult
    ? engineResult.report
    : "JavaScript engine unavailable; this report is from the browser preview.";

  const previewMatches = engineResult &&
    result.detectorLit.size === metrics.detectorsLit &&
    result.violation.size === metrics.keepouts &&
    result.lit.size === metrics.litCells &&
    result.revisits === metrics.revisits &&
    (result.detectorLit.size === layout.detectors && result.violation.size === 0) === pass;
  if (!engineResult) {
    engineStatusElement.textContent = "Browser preview only · JavaScript engine unavailable";
    engineStatusElement.className = "engine-status error";
  } else {
    engineStatusElement.textContent = previewMatches
      ? "Connected to JavaScript engine · preview matches"
      : "Connected to JavaScript engine · preview differs; report is from server";
    engineStatusElement.className = previewMatches ? "engine-status" : "engine-status error";
  }
}

function renderGridPreview(text) {
  let rows = text.length === 0 ? ["", "", "", ""] : text.replace(/\r/g, "").split("\n");
  if (rows.length === 0) rows = ["", "", "", ""];

  rows = rows.slice(0, 50);
  const maxColumns = Math.max(0, ...rows.map((row) => row.length));
  const cols = maxColumns === 0 ? 4 : maxColumns;
  const visibleCols = Math.min(cols, 50);
  gridElement.style.gridTemplateColumns = `repeat(${visibleCols}, auto)`;
  gridElement.innerHTML = "";

  for (const row of rows) {
    for (let col = 0; col < visibleCols; col++) {
      const ch = row[col] || "";
      const cell = document.createElement("div");
      cell.className = "cell";
      if (laserDirection(ch) !== -1) cell.classList.add("laser");
      if (ch === "D") cell.classList.add("detector");
      if (ch === "X") cell.classList.add("keepout");
      cell.textContent = ch;
      gridElement.appendChild(cell);
    }
  }
}

function resetTraceDisplay(status) {
  document.getElementById("detectors").textContent = "-";
  document.getElementById("keepouts").textContent = "-";
  document.getElementById("cells").textContent = "-";
  document.getElementById("revisits").textContent = "-";
  const verdict = document.getElementById("verdict");
  verdict.textContent = "Not traced";
  verdict.className = "verdict pending";
  stepsElement.innerHTML = "";
  engineOutputElement.textContent = "";
  engineStatusElement.textContent = status;
  engineStatusElement.className = "engine-status";
  errorElement.textContent = "";
}

async function run() {
  const runId = ++traceSequence;
  animationRunId = runId;
  resetTraceDisplay("Tracing layout with JavaScript engine...");
  traceButton.disabled = true;
  let layout;
  let result;
  try {
    layout = parseGrid(gridInput.value);
    result = traceGrid(layout);
  } catch (error) {
    if (runId === traceSequence) {
      errorElement.textContent = `Error: ${error.message}`;
      engineStatusElement.textContent = "Layout validation failed";
      engineStatusElement.className = "engine-status error";
      traceButton.disabled = false;
    }
    return;
  }

  try {
    const response = await fetch("/api/trace", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ grid: gridInput.value })
    });
    const engineResult = await response.json();
    if (!response.ok) throw new Error(engineResult.error || "JavaScript engine request failed");
    if (runId !== traceSequence) return;
    await render(layout, result, engineResult);
  } catch (error) {
    if (runId !== traceSequence) return;
    await render(layout, result, null);
    errorElement.textContent = `JavaScript engine unavailable; showing browser preview. ${error.message}`;
  } finally {
    if (runId === traceSequence) traceButton.disabled = false;
  }
}

presetSelect.addEventListener("change", () => {
  const value = presetSelect.value;
  gridInput.value = presets[value];
  traceSequence++;
  resetTraceDisplay("Layout loaded · click Trace layout to run.");
  renderGridPreview(gridInput.value);
});
gridInput.addEventListener("input", () => {
  traceSequence++;
  resetTraceDisplay("Layout edited · click Trace layout to run.");
  renderGridPreview(gridInput.value);
});
document.querySelectorAll(".sample-button").forEach((button) => {
  button.addEventListener("click", () => {
    gridInput.value = button.dataset.grid;
    presetSelect.value = "custom";
    traceSequence++;
    resetTraceDisplay("Sample loaded · click Trace layout to run.");
    renderGridPreview(gridInput.value);
    gridInput.focus();
  });
});
traceButton.addEventListener("click", run);

let animationRunId = 0;
gridInput.value = "";
gridElement.style.gridTemplateColumns = "repeat(4, auto)";
renderGridPreview(gridInput.value);
resetTraceDisplay("Ready · click Trace layout to run.");
