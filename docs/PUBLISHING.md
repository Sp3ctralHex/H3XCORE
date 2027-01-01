# Free GitHub Pages web installer

1. Upload the complete fresh project files to the H3XCORE public repository under your own Sp3ctralHex account. Do not copy an old .git folder.
2. In GitHub, open Settings → Pages. In the Source selector, choose GitHub Actions.
3. Open Actions → H3XCORE firmware and installer → Run workflow. Select main. Leave publish_installer unchecked to compile and verify the output only.
4. When a build succeeds, open its Artifacts section and download H3XCORE-firmware. Check the build logs and SHA256SUMS before using the experimental firmware.
5. Once you have confirmed you intend to publish the experimental installer, run the workflow again with publish_installer selected. A successful deploy will display the live GitHub Pages URL.

Expected project site: https://sp3ctralhex.github.io/H3XCORE/ (not live until deployment succeeds).

The browser installer uses ESP Web Tools over HTTPS and requires a supported browser, a data-capable USB cable and a compatible board. It will only display an install control when a build-generated manifest exists and the visitor checks the board/backup acknowledgment. It cannot distinguish all CYD board revisions. Keep the RF-Hat disconnected. Do not install the image if you haven't verified the exact ESP32-2432S028R ILI9341/XPT2046 reference device. Flashing can destroy prior firmware and settings. A compiled artifact is not proof of a hardware-tested release.

The source website can be viewed locally for the simulator/demo; the installation UI needs HTTPS, a successfully compiled binary and a manifest. The Web Serial identifier can identify H3XCORE's own serial announcement but cannot reliably identify unknown firmware.

Official references: https://docs.github.com/en/pages/getting-started-with-github-pages/using-custom-workflows-with-github-pages and https://esphome.github.io/esp-web-tools/.
