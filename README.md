# LuigiOS

Our own bare-metal operating system for the **Apple A8X** (iPad Air 2), built by **Luigi & Claude**.

It runs directly on the chip via the **checkm8** bootROM exploit + **PongoOS**, with no iOS underneath. Right now it paints our own boot screen and adds a `luigi` console command.

## How it builds
GitHub Actions (Ubuntu) installs clang + Apple's `ld64`/`cctools` linker, clones [PongoOS](https://github.com/checkra1n/pongoOS), drops our module in at `example/luigios/`, and builds:

- `Pongo.bin` — the bare-metal kernel we boot over USB via checkm8
- `luigios` — our module, loaded into Pongo to paint the screen

Grab both from the latest **Release** once the build is green.

## Honest scope
No Wi-Fi/camera/app support — those need Apple's secret drivers nobody has. This is a lean OS we own from the ground up, booting on real hardware.
