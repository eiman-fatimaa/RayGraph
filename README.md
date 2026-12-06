# RayGraph

RayGraph is an interactive beam-routing path validator. Enter a grid, see it
update as you type, then trace the beam through mirrors and splitters. The
visualizer animates the path and reports detector coverage, keep-out
violations, revisits, and a PASS or FAIL verdict.

The web app runs on a dependency-free JavaScript engine. A standalone C++
command-line implementation is also included.

**Live demo:** [ray-graph.vercel.app](https://ray-graph.vercel.app/)

## Run locally

Requirements: Node.js. The web app does not need a C++ compiler, package
installation, or a prebuilt executable.

From the repository root, start the local server:

```powershell
node server.js
```

On Windows, you can also run `start.bat`. Open
[http://127.0.0.1:8080](http://127.0.0.1:8080) in your browser.

The center grid starts empty and follows the text editor as you type. Choose a
preset or load one of the sample layouts, then select **Trace layout** to
animate the beam and display its report.

## Grid format

Use one character per cell. Every row must have the same width. A grid can be
up to 50 rows by 50 columns and must contain exactly one laser.

| Character | Meaning |
| --- | --- |
| `.` | Empty cell |
| `W` | Wall; beams stop before entering |
| `/` and `\` | Mirrors |
| `B` | Splitter; emits a straight beam and a slash-turned beam |
| `D` | Detector; a beam stops when it reaches one |
| `X` | Keep-out cell; reaching one causes a FAIL |
| `>`, `<`, `^`, `v` | Laser and its initial direction |

A layout passes when every detector is reached and no keep-out cell is
reached. A layout with no detectors passes if it reaches no keep-out cells.
Invalid grids are rejected with an error.

Example:

```text
.D...
>BD..
```

## JavaScript API

The local server and Vercel deployment expose:

| Method | Path | Purpose |
| --- | --- | --- |
| `GET` | `/api/health` | Check that the JavaScript engine is available |
| `POST` | `/api/trace` | Validate and trace a grid |

Send a JSON body to `/api/trace`:

```json
{
  "grid": ">D"
}
```

The response contains the report text, metrics, and ordered trace steps.

## Deploy

### Vercel

Import the repository into Vercel and use these project settings:

- **Root Directory:** repository root (`.`), not `frontend/`
- **Framework Preset:** Other
- **Build Command:** leave blank
- **Output Directory:** `frontend`

The root [vercel.json](./vercel.json) selects the Other preset and frontend
output directory. The handlers in `api/` provide the Node.js API. Keep the
project root at the repository root so Vercel can find both `api/` and
`frontend/`.

### GitHub Pages

GitHub Pages can host the static frontend when published with a Pages Actions
workflow. Pages does not run the Node.js API, so the app falls back to its
browser-side tracer and shows an API-unavailable status. Use Vercel or another
Node.js host if you need the API endpoints.

## Standalone C++ CLI

The C++ command-line program is independent of the web app and requires
`g++`. Build it from the repository root:

```sh
g++ -std=c++11 -Wall -o beam main.cpp
```

Run a grid file:

```powershell
.\beam.exe tests\valid_basic.txt
.\beam.exe tests\valid_basic.txt --compare
```

On Linux or macOS, use `./beam` instead of `.\beam.exe`. The `--compare`
option also reports baseline operations and AVL key comparisons. If no input
file is supplied, the program reads the grid from standard input.

## Tests

Run the JavaScript engine, Vercel handler, and frontend interaction tests:

```sh
node --test tests/beam_engine_test.js tests/vercel_api_test.js tests/frontend_interaction_test.js
```

On Windows, run the C++ tests and grid validation checks with:

```powershell
.\tests\run_tests.ps1
```

## Project structure

| Path | Description |
| --- | --- |
| `frontend/` | Browser UI, live grid preview, and beam animation |
| `beamEngine.js` | JavaScript grid validation and tracing engine |
| `server.js` | Local Node.js server |
| `api/` | Vercel serverless API handlers |
| `vercel.json` | Vercel framework and static output configuration |
| `main.cpp` | Standalone C++ CLI entry point |
| `grid.h`, `tracer.h`, `report.h` | C++ grid validation, tracing, and reporting |
| `queue.h`, `avl.h`, `baseline.h` | C++ queue, AVL tree, and comparison tracer |
| `tests/` | Example grids and JavaScript/C++ tests |
