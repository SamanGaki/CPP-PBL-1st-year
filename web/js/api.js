// Thin JSON HTTP client communicating with the local C++ backend.
const Api = {
  async get(path) {
    const res = await fetch(path, { cache: "no-store" });
    return res.json();
  },

  async post(path, payload = {}) {
    const res = await fetch(path, {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify(payload)
    });
    return res.json();
  }
};
