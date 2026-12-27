# PostureNudge

Wearable posture reminder for the Seeed XIAO MG24 Sense (Ubiquitous Computing WS26/27, KIT / TECO).
A clip on the back of the shirt collar measures the forward tilt with the XIAO's built-in IMU and gives a short reminder when the posture stays bad.

Davit Tsulaia, Matrikelnummer 2827928

## Contents
- `firmware/posture_test_v1/` – my sketch, tested on a real XIAO MG24 (start-up calibration, 20° limit, 5 s hold, LED reminder, Serial Plotter output).
- `firmware/posture_reminder_ai_draft/` – second version for the add-on board (motor on D10, button on D9). Written with AI help (Claude Code). Compiled only, **not tested on hardware**.
- `kicad/` – KiCad 10 project of the add-on board (BC337 motor driver, 1N4148 flyback diode, calibration button), plus `2827928_gerber.zip` as submitted on ILIAS.
- `simulation/` – KiCad/ngspice simulation of the motor driver. This is a **simulation**; the motor values (40 Ω + 100 µH) are assumptions.

## Status
- Real test so far: IMU readings and bad-posture detection over Serial. Vibration and the add-on board are not tested on hardware yet.
- The 20° limit is a first guess and needs data.
- Enclosure (CAD) follows in January.
