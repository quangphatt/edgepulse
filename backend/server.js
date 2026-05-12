const express = require("express");
const db = require("./db");

const app = express();
const PORT = 3000;

// GET telemetry history
app.get("/telemetry", (req, res) => {
  db.all(
    "SELECT * FROM telemetry ORDER BY timestamp DESC LIMIT 50",
    [],
    (err, rows) => {
      res.json(rows);
    }
  );
});

// GET devices
app.get("/devices", (req, res) => {
  db.all("SELECT * FROM devices", [], (err, rows) => {
    res.json(rows);
  });
});

app.listen(PORT, () => {
  console.log(`API running on http://localhost:${PORT}`);
});