# mini-ecu-runtime

A simplified AUTOSAR-inspired ECU runtime written in C, with a C++ Google Test validation suite and a GitHub Actions CI pipeline.

Built as a portfolio project to demonstrate embedded systems skills relevant to SIL/HIL validation roles at OEMs and Tier-1 suppliers.

---

## Why this project exists

Real ECU software follows AUTOSAR Classic patterns:

| AUTOSAR concept | This project's equivalent |
|---|---|
| OS Alarm / Runnable | `scheduler.c` — cyclic tasks at configurable periods |
| COM signal layer | `signal_layer.c` — typed signal bus for SWC-to-SWC data |
| SWC (Software Component) | `main.c` runnables: 1 ms / 10 ms / 100 ms tasks |
| RTE (Runtime Environment) | The signal read/write API |
| CI/regression suite | GitHub Actions + Google Test + lcov coverage |

---

## Project structure

```
mini-ecu-runtime/
├── include/
│   ├── scheduler.h       # Cyclic task scheduler API
│   ├── signal_layer.h    # Inter-SWC signal bus API
│   └── signal_ids.h      # Signal ID catalogue
├── src/
│   ├── scheduler.c       # Scheduler implementation
│   ├── signal_layer.c    # Signal layer implementation
│   └── main.c            # Simulation harness (replaces real timer ISR)
├── tests/                # Google Test suite (Month 3)
├── .github/workflows/
│   └── ci.yml            # Build → Test → Coverage pipeline
└── CMakeLists.txt
```

---

## Build and run

**Requirements:** CMake ≥ 3.16, a C11/C++17 compiler (GCC or Clang).

```bash
# Configure and build
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel

# Run the simulation (500 ms of ticks)
./build/ecu_sim
```

Expected output (truncated):
```
=== mini-ecu-runtime simulation start (500 ms) ===
[10ms] tick=10  voltage=11010 mV
[10ms] tick=20  voltage=11020 mV
...
[100ms] tick=100  diag: heartbeat=100  voltage=11100 mV
[1ms ] tick=200  heartbeat=200
...
=== simulation end — tick=500 ===
```

---

## Roadmap

### Month 1 — C core ✅
- [x] Cyclic task scheduler (`scheduler.c`)
- [x] Inter-SWC signal layer (`signal_layer.c`)
- [x] Simulation harness (`main.c`) with 1 ms / 10 ms / 100 ms tasks
- [x] GitHub Actions CI pipeline (build + run)

### Month 2 — Feature application
- [ ] Door lock state machine (BCM domain — matches actual work experience)
- [ ] Power mode handler (off → accessory → run → crank)
- [ ] GPIO simulation layer

### Month 3 — C++ validation suite + coverage
- [ ] Google Test unit tests for scheduler
- [ ] Google Test unit tests for signal layer
- [ ] Google Test integration test for door lock state machine
- [ ] lcov coverage report in CI (target: > 80 % line coverage)

---

## Design notes

**Scheduler:** Period-based, tick-driven. `scheduler_tick()` is called every 1 ms from the main loop (simulating a timer ISR). Unsigned 32-bit arithmetic handles tick counter wrap-around naturally after ~49 days at 1 kHz. Up to 16 tasks are supported; expanding to 32 is a one-line change.

**Signal layer:** Flat array of 64 typed slots, zero-copy reads. Intentionally simple — in production AUTOSAR this maps to the RTE-generated signal buffers with IPDU packing. `signal_is_valid()` lets readers detect signals that have never been written (analogous to `E_NOT_OK` in AUTOSAR COM).

**No dynamic allocation:** No `malloc`/`free` anywhere. All state is statically allocated — mandatory for AUTOSAR Classic / MISRA-C compliant code.
