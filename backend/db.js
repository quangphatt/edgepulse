const sqlite3 = require("sqlite3").verbose();

const db = new sqlite3.Database("./data/edgepulse.db");

// init tables
db.serialize(() => {
  db.run(`
    CREATE TABLE IF NOT EXISTS telemetry (
      id INTEGER PRIMARY KEY AUTOINCREMENT,
      deviceId TEXT,
      temperature REAL,
      humidity REAL,
      motion INTEGER,
      timestamp INTEGER
    )
  `);

  db.run(`
    CREATE TABLE IF NOT EXISTS devices (
      deviceId TEXT PRIMARY KEY,
      lastSeen INTEGER
    )
  `);
});

module.exports = db;