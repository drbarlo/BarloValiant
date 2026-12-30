# Dr. Barlo Valiant v1.2 (Windows 64-bit VST3)

Dual-channel boutique British white-box tube amp (`EF86` + `2204 3/4-Stage Cascade`) + SS Cathode-Bias power section (`EL84 / 5881 / EL34` with `VINTAGE / HIGH` B+ tap & `OFF / LIGHT` NFB) + independent `OFF / PRE / POST` `GE-7` and `666 Hz` Split Shelf EQ.

## v1.2 Changes (4-Stage Solo Cascade Recalibration)
- **Tighter, Articulate `4 STG` Cascade (Built for `MASTER = 10`):**
  - Added a gentle 1-pole `125 Hz` pre-`V1b` high-pass (and nudged the `4 STG` pre-cold-clipper trim to `110 Hz`) to stop low-string IMD flub/smear before it clips inside `V1b`, while keeping `250-400 Hz` solo body warm and thick.
  - Lowered `V1b` gain (`2.55x -> 2.25x`), slightly opened `V1b` headroom (`1.32/1.65`), and trimmed `V1b` bias-shift sag (`0.25 -> 0.08`, faster `55 Hz` recovery) so pick attacks stay defined.
  - Added a realistic inter-stage divider into the `10k` cold clipper (`2.65x -> 2.50x`) and trimmed `4 STG` post-preamp feed (`0.82 -> 0.77`) so switching `3 STG <-> 4 STG` at `MASTER = 10` adds singing lead sustain without overloading the phase inverter or power tubes.
- **Zero Regression:** `3 STG`, `EF86`, the power stage, and the independent `GE-7 / 666 Hz` EQ routing are bit-for-bit identical to `v1.1`.
