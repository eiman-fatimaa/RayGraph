# Beam Routing Frontend

This is a dependency-free browser frontend connected to the Node.js tracing engine.

## Run

From the repository root, run:

```powershell
node server.js
```

The server runs the JavaScript engine in `beamEngine.js` and serves this frontend.
No C++ compiler or executable is needed. Open `http://127.0.0.1:8080` in your
browser. You can also double-click `start.bat` from the repository root.

Vercel serves this directory as static output and routes `/api/health` and
`/api/trace` to Node.js functions in the repository's `api/` directory.

GitHub Pages can publish this directory using a Pages Actions workflow. Pages
does not run the Node.js API, so the app falls back to its browser tracer and
shows an API-unavailable status there.

Do not open `index.html` directly; the frontend needs the local API server.
