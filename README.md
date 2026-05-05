# CBP2025 TAGE-SC for gem5

This repository contains a custom gem5 branch predictor integration for a
`TAGE_SC_2025` predictor derived from the 64KB `TAGE_SC_L` implementation.

## What changed

The implementation adds a new predictor type and wires it into gem5:

- `tage_sc_2025.hh`
  Declares `TAGE_SC_2025_TAGE` and `TAGE_SC_2025`, both derived from the
  existing 64KB TAGE-SC-L classes.
- `tage_sc_2025.cc`
  Overrides two key behaviors from gem5's baseline `TAGE_SC_L_TAGE_64KB`:
  `handleTAGEUpdate()` and `handleAllocAndUReset()`.
- `BranchPredictor.py`
  Registers the new SimObjects so the predictor can be selected from gem5
  configs.
- `SConscript`
  Adds `tage_sc_2025.cc` to the build.

## CBP2025 behavior implemented

`handleTAGEUpdate()` adds CBP2025-inspired changes around update and usefulness:

- Updates the alternate prediction source when the provider is weak and wrong.
- Protects recently useful entries by bumping `u` before the normal increment.
- Resets usefulness on weak sign changes.
- Changes usefulness demotion logic on provider mistakes.

`handleAllocAndUReset()` changes allocation and replacement policy:

- Uses a CBP2025-style probabilistic allocation filter based on entry
  confidence.
- Gives the first allocated entry `u = 1` and later allocations `u = 0`.
- Uses an adjusted TICK update formula to better protect recently useful
  allocations.

## Current approximations

The source comments call out two approximations relative to the original
CBP2025 design:

- The implementation does not track a separate `HCpredBank` in gem5
  `BranchInfo`, so that part of the weak-mispredict update is approximated.
- The statistical-corrector-aware usefulness demotion is approximated because
  the final SC prediction is not explicitly carried in the current branch info
  path.

## Included files

- `tage_sc_2025.cc`
- `tage_sc_2025.hh`
- `BranchPredictor.py`
- `SConscript`
- `Changes.pdf`
