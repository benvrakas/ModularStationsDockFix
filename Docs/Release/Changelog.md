# 1.0.1

- Fixed: a train docked again after loading could stay docked for good. That happened at stations that had been
  blocked through earlier loads, whose platforms had long finished. Such platforms now finish their part at once, so
  the train completes its stop and drives on.

# 1.0.0

- First release: Modular Stations' left-hand train station no longer stays blocked after a save loads. On load, the
  train standing at a station is docked again, and a station whose train stands elsewhere is freed. Stations already
  blocked in a save are freed the next time it loads. Only the server needs it.
