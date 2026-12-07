# 1.0.0

- First release: Modular Stations' left-hand train station no longer stays blocked after a save loads. On load, the
  train standing at a station is docked again, and a station whose train stands elsewhere is freed. Stations already
  blocked in a save are freed the next time it loads. Only the server needs it.
