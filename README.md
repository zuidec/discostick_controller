# Discostick Controller

Firmware for the controller: a touchscreen that shows the state of the
collective, cyclic and pedals. It talks to all of them through the collective.

```
pedals ── cyclic ── collective ── controller
```

Runs on a DevEBox STM32H743 board plugged into the console daughterboard, with
an ST7796S display (480x320) and FT6336U touch.

## Build and flash

Needs the Arm GNU Toolchain 14.2.Rel1 (`arm-none-eabi`, x86_64 Linux), unpacked
in `~/.local/opt`. To use another location: `make TOOLCHAIN=/path/to/bin`.

**Don't use openSUSE's packaged `arm-none-eabi-gcc`.** The collective's README
explains why. To check a build, this should print 0:

```
arm-none-eabi-objdump -d build/discostick_controller.elf | grep -c 'bkpt.*0x00ab'
```

```
git submodule update --init --recursive

make             # build, prints flash/RAM use
make flash       # build and flash the controller (needs STM32_Programmer_CLI)
make compdb      # clean build that writes compile_commands.json (needs bear)
make V=1         # show the full compiler commands
make OPT=-O2     # other optimization level (default -Og), run make clean first
```

Builds use every CPU core. For errors that are easier to read, use `make -j1`.

`make flash` finds the controller by its chip's unique ID, so other ST-Links can
stay connected. A replacement board has to be added to
`Drivers/discostick_common/scripts/boards.conf` first.

Settings for the common library, such as the flash chip and logging, are in
`discostick_config.h`. LVGL's are in `Drivers/lv_conf.h`.

New source files have to be added to the lists in the `Makefile`, except LVGL's,
which are found automatically.

## UARTs

All 115200 8N1.

| UART | TX / RX | Connected to | Name in code |
|---|---|---|---|
| USART2 | PA2 / PA3 | Collective, through the RS-232 chip | `uart_coll` |
| USART3 | PB10 / PB11 | Log output | `uart_log` |
| UART4 | PD1 / PD0 | Unused: initialized, no DMA | |

- `RS232_EN` (PB0) is an **input**. The collective drives it high, which is where
  "Collective connected" in the boot log comes from.
- The UART choices in the saved settings are only shown in the UI. The firmware
  always uses the UARTs above.

### RS-232 cable

| Controller J6 | Signal | Collective J12 |
|---|---|---|
| 1 | GND | 1 |
| 2 | Controller IN, collective OUT | 3 |
| 3 | Controller OUT, collective IN | 2 |
| 4 | EN | 4 |

An idle data line should measure about -5 V to GND. If it doesn't, check the
RS-232 chip driving it: V- (pin 6) should be about -5.5 V, and a shorted
charge pump capacitor (C1-C4) will stop it.

## Packets

Each device sends reports without being asked. On the first one from a device,
the controller marks its axis as connected and asks for its calibration, which
shows up in the log:

```
[I][console]Thrust calibration received: min 3661, max 578, zero 3661
```

- **Calibration is only requested once.** If all three attempts fail, it isn't
  requested again until the controller restarts.
- **The controller answers every command with NACK.** It only displays data, so
  no device needs to send it commands.
- **Not finished:** `upload_calibration_factors()` and
  `load_calibration_factors()` in `comms.c` are empty, so calibration changes
  made on the screen aren't sent to the device.

## Display

**Don't raise the SPI clock past 30 MHz.** The ST7796S is only rated for about
15 MHz (66 ns per clock when writing). At 48 MHz it misread setup commands,
which are only sent once, at boot. That caused:

- Exactly half the screen staying blank (command `0xB6`, the line count)
- A distorted, upside down or mirrored picture
- Problems that came and went with unrelated code changes or optimization levels

If any of that comes back, slow down the commands first and leave the pixels
alone. The commented `BaudRatePrescaler` lines in `display.c` are the places to
do it. With the 60 MHz SPI clock, `SPI_BAUDRATEPRESCALER_4` gives 15 MHz and `_2`
gives 30 MHz. The prescalers in those comments are from the old 192 MHz clock.

Other settings in `spi.c` that matter:

- **`MasterSSIdleness` = 5 cycles:** gives chip select time to settle.
- **`MasterKeepIOState` enabled:** keeps clock and chip select driven between
  transfers instead of floating.
- **Display pins at `VERY_HIGH` speed:** with `LCD_RS` on `LOW`, half the screen
  was blank.

Commands go out in 8-bit mode, and only pixels in 16-bit mode, which puts their
bytes in the right order.

If touch doesn't start, `disp_init()` returns early and the screen stays blank,
so check the touch lines in the boot log too.

## UI

`Drivers/ui` comes from EEZ Studio, and **the EEZ project isn't in this repo**.
Some of the exported files have been edited by hand, so check the diff after
exporting again:

- **`screens.c`:** the dropdown styling in the comment at the top has to be pasted
  back in.
- **Fonts:** both need `__attribute__((section(".flash2")))`, which puts them in
  the second flash bank.

## Pins

The generated code in `Core/` is the reference. **The `.ioc` may not be fully
up to date**, so check the diff after regenerating from CubeMX.

| Function | Pins |
|---|---|
| Display | SPI2 on PB13 (clock), PB14 (MISO), PB15 (MOSI), PB12 (CS). PD9 reset, PD10 command/data |
| Touch | I2C1 on PB7 (SDA), PB8 (SCL). PB5 interrupt (not used, touch is polled), PB9 reset |
| Config flash (W25Q64) | QSPI on PB2, PB6, PD11-13, PE2 |
| SD slot on the display | PD8 chip select, held high so it stays off |
| SD slot on the main board | SDMMC1 on PC8-12, PD2. Not used, but **needs a card to boot** (see below) |
| Button K1 | PE3 (interrupt, does nothing yet) |
| LED | PA1 |
| Debug | SWD on PA13 / PA14 |

## SD card

**The controller needs a working SD card in the main board's slot to boot**, even
though nothing reads or writes it. If `HAL_SD_Init()` fails, `Error_Handler()`
stops the program before the log UART and display start, so it looks completely
dead. Removing `MX_SDMMC1_SD_Init()` from `main()` would avoid that.

With `ClockDiv = 0`, the HAL limits ordinary cards to a safe speed but runs UHS
cards at the full 192 MHz. Set a divider before using the slot for anything.

## Memory

| Region | Size | Used for |
|---|---|---|
| Flash | 512 KB | Program |
| Flash bank 2 | 512 KB | Fonts, or anything marked `.flash2` |
| RAM (D1) | 512 KB | Variables, heap, LVGL's 128 KB pool |
| RAM_D2 | 288 KB | Display buffer 1 |
| RAM_D3 | 64 KB | Display buffer 2 |
| DTCM | 128 KB | Stack |

- **DMA1 and DMA2 can't reach DTCM, and the stack is there.** Never pass a local
  variable to a DMA transfer.
- **The data cache is off.** Turning it on would need cache handling for the
  display and UART buffers.

## Clocks

25 MHz crystal, 480 MHz CPU, 240 MHz AHB, 120 MHz APB.

| Clock | Speed | Used by |
|---|---|---|
| PLL1P | 480 MHz | CPU and buses, which also run QSPI (48 MHz), UARTs and I2C |
| PLL1Q | 192 MHz | SDMMC1 |
| PLL2P | 60 MHz | SPI2. SPI1 and SPI3 would share it, and it's the ADC's default |

## Filesystem

If the filesystem won't mount at boot, the log UART asks whether to reformat and
waits 10 seconds for `y`. Reformatting erases the saved settings. Check the flash
chip in `discostick_config.h` first, because the wrong one also stops it mounting.
