# Hardware validation

Target: ESP32-2432S028R with optional NM-RF-Hat GPS.

The touchscreen-only prototype deliberately does not activate expansion peripherals. Before adding any hardware drivers, obtain the exact manufacturer schematic and revision, check electrical levels, shared bus ownership, available GPIOs, power budget and conflict-free routing. Verification must distinguish a manually selected profile from a positively detected component. Mark unknown hardware as unverified. Only display and touchscreen are initialized in this starter.
