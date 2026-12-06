"use strict";

const test = require("node:test");
const assert = require("node:assert/strict");
const fs = require("node:fs");
const vm = require("node:vm");
const { validateAndTrace } = require("../beamEngine");

function createFrontend() {
  const elements = new Map();
  const illuminationOrder = [];
  let traceRequests = 0;

  function makeElement(id = "") {
    const classes = new Set();
    return {
      id,
      value: "",
      textContent: "",
      className: "",
      disabled: false,
      dataset: {},
      style: {},
      listeners: {},
      children: [],
      classList: {
        add(...names) {
          names.forEach((name) => {
            classes.add(name);
            if (name === "lit") illuminationOrder.push(this.element.textContent);
          });
        },
        remove(...names) {
          names.forEach((name) => classes.delete(name));
        },
        contains(name) {
          return classes.has(name);
        },
        element: null
      },
      addEventListener(type, callback) {
        this.listeners[type] = callback;
      },
      appendChild(child) {
        this.children.push(child);
      },
      focus() {}
    };
  }

  const html = fs.readFileSync("frontend/index.html", "utf8");
  const sampleGrids = [...html.matchAll(/data-grid="([^"]*)"/g)].map((match) =>
    match[1].replace(/&#10;/g, "\n").replace(/&gt;/g, ">")
  );
  const samples = sampleGrids.map((grid) => {
    const button = makeElement("sample");
    button.dataset.grid = grid;
    return button;
  });

  const document = {
    getElementById(id) {
      if (!elements.has(id)) elements.set(id, makeElement(id));
      return elements.get(id);
    },
    querySelectorAll() {
      return samples;
    },
    createElement() {
      const element = makeElement("cell");
      element.classList.element = element;
      return element;
    }
  };

  Object.defineProperty(document.getElementById("grid"), "innerHTML", {
    set() {
      this.children = [];
    }
  });

  const context = {
    document,
    setTimeout(callback) {
      callback();
    },
    async fetch(_url, options) {
      traceRequests++;
      const result = validateAndTrace(JSON.parse(options.body).grid);
      return { ok: true, json: async () => ({ engine: "JavaScript", ...result }) };
    }
  };
  vm.runInNewContext(fs.readFileSync("frontend/app.js", "utf8"), context);

  return {
    element: document.getElementById,
    samples,
    get traceRequests() {
      return traceRequests;
    },
    illuminationOrder
  };
}

test("page, preset, and sample selection show an unlit live preview without tracing", () => {
  const frontend = createFrontend();
  const grid = frontend.element("grid");
  assert.equal(grid.children.length, 16);
  assert.equal(frontend.element("verdict").textContent, "Not traced");
  assert.equal(frontend.traceRequests, 0);

  const preset = frontend.element("preset");
  preset.value = "loop";
  preset.listeners.change();
  assert.match(frontend.element("gridInput").value, /\\\.\.\/$/);
  assert.equal(frontend.traceRequests, 0);
  assert.equal(grid.children.some((cell) => cell.classList.contains("lit")), false);

  frontend.samples[0].listeners.click();
  assert.equal(frontend.element("preset").value, "custom");
  assert.equal(frontend.element("gridInput").value, frontend.samples[0].dataset.grid);
  assert.equal(frontend.traceRequests, 0);
});

test("typing updates the grid, then Trace layout illuminates steps in order", async () => {
  const frontend = createFrontend();
  const input = frontend.element("gridInput");
  input.value = ">D";
  input.listeners.input();
  assert.equal(frontend.element("grid").children.length, 2);
  assert.equal(frontend.element("verdict").textContent, "Not traced");
  assert.equal(frontend.traceRequests, 0);

  await frontend.element("traceButton").listeners.click();
  assert.equal(frontend.traceRequests, 1);
  assert.deepEqual(frontend.illuminationOrder, [">", "D"]);
  assert.equal(frontend.element("verdict").textContent, "PASS");
});

test("all displayed sample grids are valid", () => {
  const frontend = createFrontend();
  assert.equal(frontend.samples.length, 5);
  for (const sample of frontend.samples) {
    assert.ok(validateAndTrace(sample.dataset.grid).metrics);
  }
});
