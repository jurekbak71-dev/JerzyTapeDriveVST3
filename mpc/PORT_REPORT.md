# MPC port — 2026-12-03

Source: Tape Drive 1.2.2.0, original C++17 DSP in source/tapedrive_dsp.h. Branch mpc-gen2. Adapter retains 18 controllable parameters; UI pages TAPE, FILTER, OPTO. Original DSP unchanged. VST3 read-only meters not exposed. SDK pinned c2a720c87dd68cec2d95fe0382099f9b279c3707.

CI: https://github.com/jurekbak71-dev/JerzyTapeDriveVST3/actions/runs/47108963405 — in progress at last inspection. Native regression, ARM32/ARM64, SDK validator and host simulator configured. No device test or audio equivalence test yet. Double precision internal computations may be expensive on older MPC processors. Do not mark hardware-ready before CPU and stability checks.
