# Motor driver simulation inside KiCad (ngspice)

Open `MotorDriver_Sim.kicad_sch` in KiCad 10 (double-click `MotorDriver_Sim.kicad_pro`), then
**Inspect > Simulator > Run** (the analysis `.tran 20u 40m` is already in the schematic).
Probe `V(/MN)` (motor/collector node), `V(/B)` (base) and the current through `R2` (= motor).

- The symbols are embedded (official KiCad 10 libraries Device, Simulation_SPICE, power), so no library install is needed.
  ERC: 0 errors; the remaining warnings only say "library not installed".
- `models/`: BC337-40 (Philips model) and 1N4148 (onsemi parameters) from the community collection
  https://github.com/kicad-spice-library/KiCad-Spice-Library. Not Diotec data (Diotec's own model is not downloadable without their site).
- `MotorDriver_Sim_netlist.cir` is the netlist KiCad itself exports (`kicad-cli sch export netlist --format spice`);
  it was run in ngspice and gave: motor 81 mA, base 2.5 mA, transistor drop 59 mV, turn-off spike 3.75 V (clamped), idle about 0.
- Plot: `../test3_kicad_motor_driver.png`.

**This is a SIMULATION.** The motor (40 ohm + 100 uH) is an assumption. Say "simulation" in the workbook.
I could not click through the KiCad GUI simulator myself; the netlist path above is the same one the GUI uses.
