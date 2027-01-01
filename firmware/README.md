# H3XCORE firmware

A display-only experimental prototype for the common ESP32-2432S028R ILI9341/XPT2046 reference board, with original Spectral X graphics, six touchscreen tiles, display color and touch-grid diagnostics, device information, service checklists, saved touch calibration and adjustable backlight.

**Verify the board's exact model, display controller, touch controller, flash size and pin assignment before flashing.** Other CYD revisions may be incompatible. Disconnect any expansion board, back up existing firmware and records, and follow the board manufacturer's recovery instructions. This installer can overwrite existing firmware, partitions and settings; it is not an in-place update. No external radio, RFID, IR, GPS, lock control or network functionality is activated in the prototype.

## Build
Open this firmware folder in PlatformIO, or run `python -m platformio run --project-dir firmware` from the repository root. The GitHub workflow compiles the reference profile, stages the compiler outputs, and creates downloadable artifacts and the installer manifest after successful compilation. The supplied source is not compiled locally or physically validated.

The display uses a common CYD reference profile (see https://wan0.net/thistle-os/docs/devices/cyd-s028.html); compare it with your own board documentation. Adafruit GFX, Adafruit ILI9341 and XPT2046_Touchscreen retain their respective licenses.
