BioAmp ADC: GPIO 34
Temporary mechanical limits: 30°–150°

========================================================================================================================================

Open firmware.ino in Arduino IDE.
Install the ESP32 board package.
Select the ESP32 board and upload main.cpp.
Test first with servos disconnected and no arm load.
Open Serial Monitor at 115200 baud.
Confirm the midpoint movement and GPIO 34 signal.
Measure each real joint mechanically, then replace the 30°–150° temporary limits.

=============================================================================================================================================

⚠️ The EOG movement thresholds and servo movement mappings require real-signal calibration. The firmware should not be operated with the robotic arm energized until this is completed.
