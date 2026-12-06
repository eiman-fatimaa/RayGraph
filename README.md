# RayGraph

RayGraph is an interactive beam-routing path validator. Enter a grid, see it
update live, then trace the beam through mirrors and splitters to check
detectors and keep-out cells. The web app uses a JavaScript engine and does
not need a native executable. A standalone C++ command-line version is also
included.

## Features

- Live grid preview while editing, with an animated beam trace and glow.
- Presets and copy-to-editor sample layouts for different routing cases.
- Detector, keep-out, lit-cell, revisit, and PASS/FAIL reporting.
- A Node.js API for local and Vercel deployments.
- A separate C++ CLI and data-structure tests.

## Run the web app locally

Requirements: Node.js. No package installation or C++ compiler is needed for
the web app.

From the repository root, start the server:

```powershell
node server.js
```

Or on Windows, run `start.bat`. Open
[http://127.0.0.1:8080](http://127.0.0.1:8080) in your browser. The server
serves the frontend and runs traces through `beamEngine.js`.

Choose a preset or enter a custom grid. The center preview updates as you type;
select **Trace layout** to animate the beam and show the report. Sample grids
below the panels can be loaded into the editor without tracing immediately.

## Grid format

Use one character per cell and keep every row the same width. Grids can be up
to 50 rows by 50 columns and must contain exactly one laser.

| Character | Meaning |
| --- | --- |
| `.` | Empty cell |
| `W` | Wall; beams stop before entering |
| `/` and `\` | Mirrors |
| `B` | Splitter; emits a straight beam and a slash-turned beam |
| `D` | Detector; a beam stops when it reaches one |
| `X` | Keep-out cell; reaching one causes a FAIL |
| `>`, `<`, `^`, `v` | Laser and its initial direction |

The verdict is PASS when every detector is reached and no keep-out cell is
reached. A grid with no detectors passes if it also reaches no keep-out cells.
Invalid grids return a validation error.

## API

The local server and Vercel functions expose:

- `GET /api/health` - reports engine availability.
- `POST /api/trace` - validates and traces a grid.

Example request:

```json
{
  "grid": ">D"
}
```

The trace response includes the report text, metrics, and ordered trace steps.

## Deploy

### Vercel

Deploy the repository to Vercel. The root `vercel.json` publishes `frontend/`,
and the handlers in `api/` provide the Node.js API using the same JavaScript
engine.

### GitHub Pages

GitHub Pages can host the static frontend; publish the `frontend/` directory
using a GitHub Pages Actions workflow. Pages does not run the Node.js API, so
the app uses its browser-side tracer and shows an API-unavailable status. Use
Vercel or another Node.js host if you need the API endpoints.

## Standalone C++ CLI

The C++ CLI is independent of the web app and requires `g++`:

```sh
g++ -std=c++11 -Wall -o beam main.cpp
```

Run a grid file:

```powershell
.\beam.exe tests\valid_basic.txt
.\beam.exe tests\valid_basic.txt --compare
```

On Linux or macOS, use `./beam` in place of `.\beam.exe`. The `--compare`
option also reports the baseline operation count and AVL key comparisons. If
no input file is provided, the CLI reads the grid from standard input.

## Tests

Run the JavaScript engine, Vercel handler, and frontend interaction tests:

```sh
node --test tests/beam_engine_test.js tests/vercel_api_test.js tests/frontend_interaction_test.js
```

On Windows, run the C++ tests and CLI input checks with:

```powershell
.\tests\run_tests.ps1
```

## Project layout

| Path | Purpose |
| --- | --- |
| `frontend/` | Browser interface, live grid preview, and beam animation |
| `beamEngine.js` | JavaScript grid validation and tracing engine |
| `server.js` | Local Node.js server for the frontend and API |
| `api/` | Vercel serverless API handlers |
| `main.cpp` | Standalone C++ command-line entry point |
| `grid.h`, `tracer.h`, `report.h` | C++ grid validation, tracing, and reporting |
| `queue.h`, `avl.h`, `baseline.h` | C++ queue, AVL tree, and comparison tracer |
| `tests/` | Example grids and JavaScript/C++ tests |
