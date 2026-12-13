# Lumberjack LED Vial

## Through-hole ortholinear 60% keyboard PCB

![lumberjack](https://github.com/peej/lumberjack-keyboard/raw/master/images/pcb.jpg)

12x5 ortholinear PCB for 60% tray mount cases with only through hole components.

* Keyboard Maintainer: [Paul James](https://github.com/peej)
* Hardware Supported: ATMEGA328p with vusb [PCB](https://github.com/peej/lumberjack-keyboard)

## Vial port and modifications

This fork adds Vial support and custom GPIO LED control for the ATmega328P-based Lumberjack.

- VIA and Vial are enabled for the `vial` keymap.
- Four default keymap layers (0–3) are provided.
- A Vial keyboard definition, unique keyboard ID, and physical unlock combination are included.
- Dynamic Tap Dance and Combo are supported. Eight entries of each are explicitly configured in `keymaps/vial/config.h`. The configuration has been tested successfully on hardware by the maintainer.
- Key Override and QMK Settings are disabled.
- Custom LED control uses C5 (LED1) and C4 (LED2). The intended behavior is LED1 on when idle and off while a key is held, and LED2 on when a non-base layer is active.

LED polarity is configured as active HIGH, matching the Rev1.9 PCB: both LED cathodes are connected to GND. The polarity correction has not yet been rebuilt or tested on hardware. The imported source has not yet been verified against the original archive or rebuilt.

## Building the Vial firmware

Use a Vial-QMK checkout rather than upstream QMK. Copy this repository's keyboard files into `keyboards/lumberjack_led_vial/` within the Vial-QMK tree.

From the root of that tree, run:

```sh
make lumberjack_led_vial:vial
```

Alternatively, using the QMK CLI (for example, in QMK MSYS):

```sh
qmk compile -kb lumberjack_led_vial -km vial
```

Expected firmware output: `lumberjack_led_vial_vial.hex`.

## Bootloader

Use usbasploader in [hsgw's repository](https://github.com/hsgw/USBaspLoader/tree/plaid).
