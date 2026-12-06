"use strict";

const test = require("node:test");
const assert = require("node:assert/strict");

const healthHandler = require("../api/health.mjs").default;
const traceHandler = require("../api/trace.mjs").default;

test("Vercel health endpoint identifies the JavaScript engine", async () => {
  const response = await healthHandler.fetch(new Request("https://example.test/api/health"));
  assert.equal(response.status, 200);
  assert.deepEqual(await response.json(), { ok: true, engine: "JavaScript" });
});

test("Vercel trace endpoint returns metrics and rejects invalid input", async () => {
  const response = await traceHandler.fetch(new Request("https://example.test/api/trace", {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify({ grid: ">D" })
  }));
  assert.equal(response.status, 200);
  const result = await response.json();
  assert.equal(result.engine, "JavaScript");
  assert.equal(result.metrics.verdict, "PASS");

  const invalid = await traceHandler.fetch(new Request("https://example.test/api/trace", {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify({ grid: "..." })
  }));
  assert.equal(invalid.status, 400);
  assert.match((await invalid.json()).error, /No laser found/);
});
