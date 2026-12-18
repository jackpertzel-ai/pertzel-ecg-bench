# Pertzel Lab: a home ECG bench (Season 2, Week 1)

The code for the guide **How to build an ECG at home**. The guide (PDF) and the week's write-up are at
[jco.ventures/lab/season-2-week-1.html](https://jco.ventures/lab/season-2-week-1.html). The reel is on Instagram,
[@j_co_adventures](https://www.instagram.com/j_co_adventures).

## Read this first

This is a learning build. It is not a medical device. Nothing here is health advice.

The pads never touch your skin while the board is plugged into a computer, a wall charger or anything else fed
from the wall. With the pads on, the board runs from a USB power bank that is not charging.

The guide has the parts, the wiring, every step, and a plain list of what has been checked and what has not. When
it was written (6 December 2026), nobody had run the pads-on part from a power bank, me included, and a check of the
pads' electrical safety on the finished build was still outstanding. Only my own board has been tried.

## What is here

| | |
|---|---|
| `how-to-build-an-ecg-at-home.md` | The guide as text, with its pictures in `pictures/`. Start here. You can give this file to an AI assistant and ask it to coach you through the build. |
| `PertzelECGBench/` | The viewer firmware for an ESP32-S3: `PertzelECGBench.ino` and `viewer_page.h`. Keep the two files together in this folder (Arduino needs it that way). |
| `FirstRead/` | A first tiny sketch that prints the voltage at GPIO4. It compiles; no run of it on a board is on record. |
| `LICENSE.txt`, `CREDITS.txt` | The licences and the credits. |

## What this code is

The firmware from my build notes of 6 December 2026. It was built and uploaded to my ESP32-S3 board (an
ESP32-S3-WROOM-1 module) with command-line tools (arduino-cli and esptool) and the Espressif esp32 package 3.3.10,
and the upload was verified. Only that board has been tried. The guide's steps use the Arduino IDE with the same
settings; that route has not been tried. The code uses the stock Arduino-ESP32 libraries and needs no others.

The board makes its own Wi-Fi network and its own password on first start, and prints both on the serial port. No
network name or password is written in the code.

## Built it?

Open an issue with what worked and what didn't, pass or fail: a different board or a different result is useful.
Please leave out anything about your own health.

## Licence

The code in `PertzelECGBench/` and `FirstRead/` is under the MIT licence. The guide and the pictures are not: you
may read them, print them and pass them on as they are. See `LICENSE.txt`, and `CREDITS.txt` for the public
recording inside `viewer_page.h`.
