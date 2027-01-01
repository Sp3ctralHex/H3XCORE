"""Stage the compiler outputs for the display-only H3XCORE installer."""
import hashlib
import json
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "firmware" / ".pio" / "build" / "cyd_ili9341_display_only"
PKG = Path.home() / ".platformio" / "packages" / "framework-arduinoespressif32"
SITE = ROOT / "site"
OUT = SITE / "firmware"
RELEASE = ROOT / "compiled-firmware"
PARTS = [
    (0x1000, BUILD / "bootloader.bin", "bootloader.bin"),
    (0x8000, BUILD / "partitions.bin", "partitions.bin"),
    (0xE000, PKG / "tools" / "partitions" / "boot_app0.bin", "boot_app0.bin"),
    (0x10000, BUILD / "firmware.bin", "firmware.bin"),
]
# Assertions avoid releasing missing, malformed, overlapping, or oversized artifacts.
for i,(offset,source,name) in enumerate(PARTS):
    if not source.is_file() or source.stat().st_size == 0:
        raise SystemExit(f"Missing compiler output: {name}")
    end = PARTS[i+1][0] if i+1<len(PARTS) else 0x140000
    if offset + source.stat().st_size > end:
        raise SystemExit(f"Unexpected flash layout or app partition capacity: {name}")
    if name in ("bootloader.bin","firmware.bin") and source.read_bytes()[0] != 0xE9:
        raise SystemExit(f"Invalid ESP image magic: {name}")
if SITE.exists(): shutil.rmtree(SITE)
if RELEASE.exists(): shutil.rmtree(RELEASE)
shutil.copytree(ROOT/"docs",SITE)
OUT.mkdir(exist_ok=True)
RELEASE.mkdir()
for offset,source,name in PARTS:
    shutil.copy2(source,OUT/name)
# esptool validates and combines these exact components. The web installer uses the
# individual files to avoid writing interstitial flash ranges unnecessarily.
args=[sys.executable,"-m","esptool","--chip","esp32","merge_bin","--flash_mode","dio","--flash_freq","40m","--flash_size","4MB","-o",str(OUT/"H3XCORE.bin")]
for offset,_,name in PARTS: args.extend([hex(offset),str(OUT/name)])
subprocess.run(args,check=True)
manifest={
    "name":"H3XCORE","version":"Development-"+(sys.argv[1][:8] if len(sys.argv)>1 else "local"),
    "new_install_prompt_erase":True,"new_install_improv_wait_time":0,
    "builds":[{"chipFamily":"ESP32","parts":[{"path":name,"offset":offset} for offset,_,name in PARTS]}]
}
(OUT/"manifest.json").write_text(json.dumps(manifest,indent=2)+"\n")
(OUT/"SHA256SUMS.txt").write_text("".join(f"{hashlib.sha256(p.read_bytes()).hexdigest()}  {p.name}\n" for p in sorted(OUT.glob("*.bin"))))
for p in OUT.iterdir():shutil.copy2(p,RELEASE/p.name)
print("Packaged compiler outputs, manifest and checksums; hardware validation remains required.")
