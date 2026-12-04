# BNQQ Input Lab

Small Win32/C++20 laboratory for observing raw mouse packets. It prints timestamped deltas and button flags from `WM_INPUT`, which is useful for checking polling behavior and comparing input paths in a controlled desktop test.

The tool is diagnostic only. It does not synthesize clicks, move the cursor, read a game process or interact with anti-cheat software.

## Build

```powershell
cmake -S . -B build
cmake --build build --config Release
```

Run the executable from a normal desktop session and move the mouse. The output is a raw event stream for inspection, not an end-to-end input-lag measurement. A complete latency measurement also needs a timestamped display or hardware sensor.
