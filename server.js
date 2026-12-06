"use strict";

const fs = require("node:fs");
const http = require("node:http");
const path = require("node:path");
const { GridInputError, validateAndTrace } = require("./beamEngine");

const ROOT = __dirname;
const FRONTEND = path.join(ROOT, "frontend");
const HOST = "127.0.0.1";
const PORT = Number(process.env.PORT || 8080);
const MAX_BODY_BYTES = 16 * 1024;

if (!Number.isInteger(PORT) || PORT < 1 || PORT > 65535) {
  throw new Error("PORT must be a valid TCP port");
}

function sendJson(response, status, value) {
  response.writeHead(status, {
    "Content-Type": "application/json; charset=utf-8",
    "Cache-Control": "no-store"
  });
  response.end(JSON.stringify(value));
}

function readJsonBody(request) {
  return new Promise((resolve, reject) => {
    const chunks = [];
    let size = 0;
    let tooLarge = false;

    request.on("data", (chunk) => {
      size += chunk.length;
      if (size > MAX_BODY_BYTES) {
        tooLarge = true;
        reject(Object.assign(new Error("Request body is too large"), { status: 413 }));
        request.resume();
        return;
      }
      if (!tooLarge) chunks.push(chunk);
    });
    request.on("end", () => {
      if (tooLarge) return;
      try {
        resolve(JSON.parse(Buffer.concat(chunks).toString("utf8")));
      } catch {
        reject(Object.assign(new Error("Request must contain valid JSON"), { status: 400 }));
      }
    });
    request.on("error", (error) => {
      if (!tooLarge) reject(error);
    });
  });
}

function serveFrontend(request, response, pathname) {
  const files = {
    "/": ["index.html", "text/html; charset=utf-8"],
    "/index.html": ["index.html", "text/html; charset=utf-8"],
    "/app.js": ["app.js", "text/javascript; charset=utf-8"],
    "/styles.css": ["styles.css", "text/css; charset=utf-8"]
  };
  const asset = files[pathname];
  if (!asset) {
    response.writeHead(404);
    response.end("Not found");
    return;
  }

  fs.readFile(path.join(FRONTEND, asset[0]), (error, content) => {
    if (error) {
      response.writeHead(500);
      response.end("Could not read frontend asset");
      return;
    }
    response.writeHead(200, {
      "Content-Type": asset[1],
      "Cache-Control": "no-store"
    });
    response.end(content);
  });
}

const server = http.createServer(async (request, response) => {
  let url;
  try {
    url = new URL(request.url, `http://${HOST}`);
  } catch {
    response.writeHead(400);
    response.end("Invalid request URL");
    return;
  }

  if (request.method === "GET" && url.pathname === "/api/health") {
    sendJson(response, 200, { ok: true, engine: "JavaScript" });
    return;
  }

  if (request.method === "POST" && url.pathname === "/api/trace") {
    try {
      const body = await readJsonBody(request);
      if (!body || typeof body.grid !== "string") {
        sendJson(response, 400, { error: "Request must include grid text" });
        return;
      }

      const result = validateAndTrace(body.grid);
      sendJson(response, 200, { engine: "JavaScript", ...result });
    } catch (error) {
      if (error instanceof GridInputError) {
        sendJson(response, 400, { error: error.message });
        return;
      }
      if (error.status) {
        sendJson(response, error.status, { error: error.message });
        return;
      }
      console.error(`Trace failed: ${error.message}`);
      sendJson(response, 500, { error: "Could not trace layout" });
    }
    return;
  }

  if (request.method === "GET") {
    serveFrontend(request, response, url.pathname);
    return;
  }

  response.writeHead(405, { Allow: "GET, POST" });
  response.end("Method not allowed");
});

server.listen(PORT, HOST, () => {
  console.log(`Beam Routing is ready at http://${HOST}:${PORT}`);
  console.log("JavaScript tracing engine ready");
});

server.on("error", (error) => {
  console.error(`Server failed: ${error.message}`);
  process.exitCode = 1;
});
