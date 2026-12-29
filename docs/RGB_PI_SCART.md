# RGB-Pi SCART cable on the Pi 4

This fork adds 15 kHz RGB output over the Raspberry Pi's GPIO pins to BMC64 5.7.0, for the
original RGB-Pi SCART cable (the one that plugs onto the GPIO header). Sound comes from the Pi's
stereo jack, or optionally the SCART plug. The RGB-Pi 2 is a different product, an HDMI to SCART
adapter, and doesn't need this.

**Status:** C64 PAL only. The RGB picture works on a Pi 4. Sound, on the jack or through the
SCART plug, has not been confirmed on hardware yet.

## Build

See [BUILDING.md](BUILDING.md); the command is `./make_all.sh pi4`. The kernel is
`kernel8-rpi4.img`; on the card it is named `kernel8.img`.

## Install

1. Format the card as FAT32 with a Master Boot Record.
2. Copy the [BMC64 5.7.0 release](https://github.com/randyrossi/bmc64/releases/tag/v5.7.0) to it,
   then replace `kernel8.img` with the one built here and `machines.txt` with
   [sdcard/machines.txt](../sdcard/machines.txt).
3. Put your own C64 ROMs in `C64/` on the card, named `kernal`, `basic`, `chargen` and `d1541II`.
   They are copyrighted and not included. See [INSTALLATION.md](INSTALLATION.md#rom-files).
4. Boot on HDMI, without the SCART cable. In the machine switch menu pick
   `C64 / PAL / DPI / RGB-Pi SCART 2304x272@50.08Hz`.
5. Power off, unplug HDMI, fit the SCART cable, power on.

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

## If something is wrong

- Rolling or unstable picture: try the alt entry.
- Blank: hold Ctrl+F7 for 5 seconds after boot, then release. This goes back to HDMI.
- For a log, add ` enable_logging=file` to the first line of `cmdline.txt`, boot once, then read
  `bmc64.log` on the card.
- Don't run the BMC64 updater: it puts the stock kernel back.
