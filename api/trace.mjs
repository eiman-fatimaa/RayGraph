import engine from "../beamEngine.js";

const { GridInputError, validateAndTrace } = engine;
const MAX_BODY_BYTES = 16 * 1024;

function jsonResponse(status, value, headers = {}) {
  return new Response(JSON.stringify(value), {
    status,
    headers: { "Content-Type": "application/json; charset=utf-8", ...headers }
  });
}

export default {
  async fetch(request) {
    if (request.method !== "POST") {
      return jsonResponse(405, { error: "Method not allowed" }, { Allow: "POST" });
    }

    const text = await request.text();
    if (Buffer.byteLength(text, "utf8") > MAX_BODY_BYTES) {
      return jsonResponse(413, { error: "Request body is too large" });
    }

    let body;
    try {
      body = JSON.parse(text);
    } catch (error) {
      if (error instanceof SyntaxError) {
        return jsonResponse(400, { error: "Request must contain valid JSON" });
      }
      throw error;
    }
    if (!body || typeof body.grid !== "string") {
      return jsonResponse(400, { error: "Request must include grid text" });
    }

    try {
      return jsonResponse(200, { engine: "JavaScript", ...validateAndTrace(body.grid) });
    } catch (error) {
      if (error instanceof GridInputError) {
        return jsonResponse(400, { error: error.message });
      }
      console.error(`Trace failed: ${error.message}`);
      return jsonResponse(500, { error: "Could not trace layout" });
    }
  }
};
