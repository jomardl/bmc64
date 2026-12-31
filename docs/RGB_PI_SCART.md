# RGB-Pi SCART cable on the Pi 4

This fork adds 15 kHz RGB output over the Raspberry Pi's GPIO pins to BMC64 5.7.0, for the
original RGB-Pi SCART cable (the one that plugs onto the GPIO header). Sound comes from the Pi's
stereo jack, or optionally the SCART plug. The RGB-Pi 2 is a different product, an HDMI to SCART
adapter, and doesn't need this.

**Status:** C64 PAL only. The RGB picture and sound on the stereo jack are confirmed on a Pi 4,
running from an SD card, with commit def68500. The kernel in the zip is newer: it adds running from
a USB stick, and has not been confirmed on hardware yet. Nor has sound through the SCART plug.

## Install

You need the original RGB-Pi cable, a Pi 4 and your own C64 ROMs.

1. Format the card as FAT32 with a Master Boot Record.
2. Copy the [BMC64 5.7.0 release](https://github.com/randyrossi/bmc64/releases/tag/v5.7.0) to its
   top level.
3. Download [bmc64-5.7.0-rgb-pi-scart.zip](https://github.com/jomardl/bmc64/raw/rgb-pi-scart/download/bmc64-5.7.0-rgb-pi-scart.zip)
   (built from this branch, no ROMs) and copy its four files over the ones on the card: `kernel8.img`, `machines.txt`, `config.txt`
   and `cmdline.txt`.
4. Put your ROMs in `C64/` on the card, named `kernal`, `basic`, `chargen` and `d1541II`.
   They are copyrighted and not included. See [INSTALLATION.md](INSTALLATION.md#rom-files).
5. Leave HDMI unplugged, fit the SCART cable and power on. It starts on
   `RGB-Pi SCART 2304x272@50.08Hz`.

To start on HDMI instead, keep the stock `config.txt` and `cmdline.txt`. Then pick
`C64 / PAL / DPI / RGB-Pi SCART 2304x272@50.08Hz` in the machine switch menu, power off, unplug HDMI,
fit the SCART cable and power on.

Don't bring over a `settings.txt` from another setup: its scaling and H Center settings
override the ones in `machines.txt`.

## Modes

| Entry | Line rate | Frame rate | Pixel clock |
|---|---|---|---|
| `RGB-Pi SCART 2304x272@50.08Hz` | 15.625 kHz | 50.08 Hz | 46.875 MHz |
| `RGB-Pi SCART alt 1920x282@50.125Hz` | 15.639 kHz | 50.125 Hz, as a real C64 | 36.908 MHz |

The alt picture is about 6% wider, with 10 more lines.

## Sound

The entries use `audio_out=analog`, so the sound is on the Pi 4's 3.5 mm stereo jack. The Pi 400
has no jack.

To send it through the SCART plug instead, choose `Sound` > `Output (reboot)` > `SCART plug` in the
menu, move off the item and confirm the reboot. The menu shows it only while a SCART (DPI) mode is
running. The choice is kept across restarts and machine switches. It is `dpi_audio=true` in
`cmdline.txt`, and puts the sound on GPIO 18 and 19, where the cable expects it, instead of the jack.

## Running from a USB stick

BMC64 5.7.0 needs an SD card even when the Pi itself can start from USB. This branch can run from
a stick, with no card in the slot:

- Prepare the stick exactly like the card (FAT32, Master Boot Record, same files), and leave it
  plugged in while BMC64 runs. ROMs, disk images, settings and machine switches are all on it. The
  menus still call it `SD`.
- With no usable SD card, BMC64 looks for a stick that has `machines.txt` at its top level, for up
  to 10 seconds. Add ` boot_usb=true` to the first line of `cmdline.txt` to try the stick first,
  which is better with a faulty card slot. If there is no such stick it still uses the SD card.
- Every kernel you switch to has to come from this branch. The stock ones stop without an SD card.
- The Pi's own bootloader must be able to start from USB. On the Pi 4 that is the default from the
  [3 September 2020 bootloader](https://github.com/raspberrypi/rpi-eeprom/blob/master/firmware-2711/release-notes.md)
  on.

Not confirmed on hardware yet.

## Build

See [BUILDING.md](BUILDING.md); the command is `./make_all.sh pi4`. The kernel is
`kernel8-rpi4.img`; on the card it is named `kernel8.img`.

## If something is wrong

- Rolling or unstable picture: try the alt entry.
- Blank: hold Ctrl+F7 for 5 seconds after boot, then release. This goes back to HDMI.
- For a log, add ` enable_logging=file` to the first line of `cmdline.txt`, boot once, then read
  `bmc64.log` on the card.
- Don't run the BMC64 updater: it puts the stock kernel back.
