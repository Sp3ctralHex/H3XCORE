<div align="center">

![H3XCORE by Spectral X repository banner](docs/assets/banner.jpg)

### Embedded workshop and electronics diagnostics

**Under development** · ESP32-2432S028 · MIT

[Overview](#overview) · [Firmware](#firmware) · [Web installer](#web-installer) · [Hardware compatibility](#hardware-compatibility) · [Documentation](#documentation)

</div>

> H3XCORE is an independent development project. The artwork and demonstration video are interface concepts. The initial firmware source is experimental; no hardware-tested release is claimed.

## Overview

H3XCORE by **Spectral X** combines an original neon touchscreen interface, workshop maintenance checklists and electronics display diagnostics. It is designed to run locally without accounts, cloud services or Wazuh.

| Module | Initial source capability |
|---|---|
| Locksmith | Service consent, condition and maintenance checklist |
| Key Workshop | Tool preparation, inventory and manual measurements checklist |
| Safe Care | Documented maintenance checks and official service references |
| Display | Color patterns and touch coordinate grid |
| Device Info | Chip, flash and heap readings |
| Settings | Backlight and persistent touch calibration |

[Watch the original 18-second animated development concept](docs/assets/preview.mp4).

## Firmware

The initial display-only firmware source lives in [firmware](firmware/). The included GitHub Actions workflow compiles the reference ESP32 build and provides downloadable flash files and a manifest. A successful compilation does not guarantee compatibility with your hardware.

- [GitHub Actions builds](https://github.com/Sp3ctralHex/H3XCORE/actions)
- [Firmware source and validation guide](firmware/README.md)
- [GitHub Pages publishing instructions](docs/PUBLISHING.md)

## Web installer

The branded website includes a touchscreen simulator, concept video, serial identification and an installation page. It becomes a functional web installer when a successful GitHub Actions build is published through GitHub Pages.

The site will be hosted at the GitHub Pages URL supplied after deployment. Experimental installation requires an exact board match and a backup warning acknowledgment.

## Hardware compatibility

| Hardware | Status |
|---|---|
| ESP32-2432S028R · ILI9341/XPT2046 | Reference profile; physical validation required |
| NM-RF-Hat, NM-RF-Hat GPS | Planned; drivers disabled |
| CC1101, NRF24L01, PN532, radio receiver, IR, GPS | No live drivers; specification and compatibility work pending |

## Documentation

- [Firmware documentation](firmware/README.md)
- [Hardware verification](hardware/README.md)
- [Web installer and publishing](docs/PUBLISHING.md)
- [Changelog](CHANGELOG.md)
- [Authorized-use and legal disclaimer](DISCLAIMER.md)
- [MIT License](LICENSE)

## Responsible use

Only use H3XCORE on equipment that you own or are authorized to service. This initial firmware includes no lock bypass, automatic key-code extraction, credential capture, signal replay or radio interference functionality. External hardware is intentionally disabled. Third-party components retain their respective licenses.

<div align="center">

**H3XCORE · BY SPECTRAL X**

</div>
