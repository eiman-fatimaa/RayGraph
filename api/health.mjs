function jsonResponse(status, value, headers = {}) {
  return new Response(JSON.stringify(value), {
    status,
    headers: { "Content-Type": "application/json; charset=utf-8", ...headers }
  });
}

export default {
  fetch(request) {
    if (request.method !== "GET") {
      return jsonResponse(405, { error: "Method not allowed" }, { Allow: "GET" });
    }
    return jsonResponse(200, { ok: true, engine: "JavaScript" });
  }
};
