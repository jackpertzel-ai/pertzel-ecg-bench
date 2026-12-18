# How to build an ECG at home

The step-by-step guide to the Pertzel Lab reel. Season 2, week 1. Version 1, 6 December 2026. The latest copy and the code are at [jco.ventures/lab](https://jco.ventures/lab/).

You will build a small board that picks up the tiny electrical signal of your heartbeat through three stick-on pads and draws it as a moving line, called the trace, on a web page. This is the build from the reel, written out one step at a time, with the code.

**Using an AI assistant?** Give this whole file to Claude or ChatGPT and ask it to coach you through the build. There is a ready-made prompt near the end.

![{wide} A monitor showing ECG Studio's live monitor with a green heartbeat trace and an estimated heart rate](pictures/my-trace.jpg "What you are building towards. This is my own trace: one run, on myself, not checked against another device.")

## Read this first

**1. This is a learning build. It is not a medical device.**
The sensor's maker says so too: "Not a medical device". Nothing in this guide is health advice. This build cannot tell you anything about the health of your heart.

**2. The pads never touch your skin while the board is plugged into a computer or a wall charger.**

- You build, upload and test with the pads **off** your skin. For that part, the board is on your computer's USB.
- Before the pads go on, you unplug the board from the computer and run it from a USB power bank. The power bank is itself unplugged from its charger.
- You watch the trace over the board's own Wi-Fi. No cable goes to the computer.

Why: it is not about the 5 volts. A computer or a charger is joined to mains power, and a fault in it could reach you through the pads. So is any other USB socket that is fed from the wall, such as one on a monitor, a TV, a hub or a power strip. A power bank that is not charging has no such path.

The build's own notes set this rule: "Keep pads off skin for USB-powered wiring and meter checks." and "Keep the PC and charger disconnected from a worn assembly."

My own first run, the one in the reel, was made with the board plugged into my computer's USB. This guide does it the power bank way.

**3. Know what has been checked and what has not.**
The bench tests in my notes up to 4 December were done with the pads off and the board on USB. Nobody has run Part B from a power bank yet, me included. My notes also say this of the pads: "A check of electrode leakage and protection on the assembled system is still outstanding." That check is about how much stray current could reach the pads and what limits it. It has not been done on this build. The honest list is under "What has been checked, and what has not". If that is not enough for you, stop at the end of Part A: it is the whole build, with the pads off.

**4. Part B is not for everyone.**
Do not put the pads on if you have a pacemaker or any other implanted electronic device. Do not put them on broken or irritated skin. Do not put them on a child. Take the pads off if your skin reacts to them. These are ordinary cautions, not medical advice.

## The short version

**The parts.** A Gravity heart-rate sensor with its three pads, an ESP32-S3 board, two resistors (4.7 kΩ and 10 kΩ), a breadboard, a few jumper wires, a USB data cable and a USB power bank.

**The wiring.**

- ESP32-S3 5 V pin to the sensor's VCC.
- ESP32-S3 GND to the sensor's GND.
- Sensor OUT to the 4.7 kΩ resistor. The other end of that resistor is the junction.
- The junction goes to GPIO4 and to the 10 kΩ resistor. The other end of the 10 kΩ resistor goes to GND.

**The steps.**

1. Set up Arduino IDE and upload a first tiny sketch to the bare board.
2. Upload the viewer firmware. The board makes its own Wi-Fi.
3. Open the viewer at `http://192.168.4.1/`.
4. Build the two-resistor voltage divider and prove it with a multimeter.
5. Wire in the sensor.
6. Unplug from the computer, switch to the power bank, and only then put the pads on.
7. Turn on the 50 Hz filter and read the trace.

## How it works

The signal passes along a chain of five things:

**pads, sensor, two resistors, ESP32-S3 board, viewer**

1. **Pads.** Three stick-on pads. Two sense the signal. One is a reference.
2. **Sensor.** A DFRobot Gravity heart-rate sensor, part number SEN0213. Its maker says it "measures heart electrical activity, outputs analog ECG signals". It makes the tiny signal bigger and filters it. Out comes a voltage that moves with your heartbeat.
3. **Two resistors.** A 4.7 kΩ and a 10 kΩ resistor (kΩ means thousand ohms), wired as a **voltage divider**: two resistors in a row between a voltage and ground. The point where they join is the junction. It sits at a fixed share of the voltage. Here the share is 10 ÷ 14.7, about 68%, so 3.3 V from the sensor becomes about 2.24 V.
   Why: they scale the sensor's voltage down so it fits the ESP32's input. They do **not** filter. The filtering happens inside the sensor, and later in the viewer's 50 Hz filter.
4. **ESP32-S3 board.** A microcontroller board: a tiny computer on a small board. A **GPIO pin** (general-purpose input and output) is a pin that a program can read or control. This build reads pin 4, written **GPIO4**. Behind it is an **ADC** (analog-to-digital converter), which turns a voltage into a number from 0 to 4095. The viewer calls these numbers "ADC counts". The board takes a reading 200 times a second.
5. **Viewer.** A web page called ECG Studio. The board makes its own Wi-Fi network and serves the page over it. You open it in a browser.

## What you need

| How many | Part | Good to know |
| --- | --- | --- |
| 1 | ESP32-S3 board with header pins. Mine has two USB sockets and an ESP32-S3-WROOM-1 module with 16 MB of flash and 8 MB of extra memory (PSRAM). | The code only builds for an ESP32-S3. Only my board has been tried. To match it, look for 16 MB of flash and 8 MB of PSRAM. Espressif's own part names write that as N16R8. |
| 1 | DFRobot "Gravity: Analog Heart Rate Monitor Sensor (ECG) for Arduino", part number SEN0213, with its three-wire cable | It has a 3.5 mm jack (a round socket, like a headphone socket) for the pad cable. |
| 1 each | 4.7 kΩ and 10 kΩ resistors (1% preferred, ⅛ W or ¼ W) | Measure them before use. |
| 1 | **Breadboard** | A plastic board full of holes for building circuits without solder. Holes in the same short row are joined inside. A gap runs down the middle: the five holes on one side of it are not joined to the five on the other. The ESP32 board pushes in across that gap. |
| 4 to 6 | **Jumper wires**, insulated, to suit your board's pins | Short wires for joining breadboard rows and board pins. |
| 1 | USB-C **data** cable | A charge-only cable cannot carry data. |
| 1 | Computer with Wi-Fi and a browser (Chrome or Edge) | It joins the board's own Wi-Fi to show the viewer. |
| 1 | Digital multimeter | For the voltage checks. Its red lead goes in the socket marked V. |
| 1 set | Gravity electrode pads and the matching three-lead cable | Used only in Part B. |
| 1 | USB power bank (enclosed, regulated 5 V) and a cable for it | You need it for Part B. |

![The Gravity heart-rate sensor held in a hand, its lights on](pictures/sensor.jpg "The sensor. The white plug is the pad cable in its 3.5 mm jack.") ![An ESP32-S3 board pushed into a breadboard](pictures/board.jpg "The ESP32-S3 board on the breadboard.")

![Two resistors pushed into a breadboard beside jumper wires](pictures/resistors.jpg "The two resistors.") ![Three stick-on pads with their yellow, red and green leads](pictures/pads.jpg "The three pads and their leads.")

## Part A. On the bench. Pads stay off your skin.

In Part A the board is on your computer's USB. One habit for all of it: **unplug the USB cable before you move any wire.**

### Step 1. Set up the software

**Do.** Install Arduino IDE 2 on your computer. It is the free program that sends code to the board. In it, open Tools, then Board, then Boards Manager. Search for "esp32". Install the package by Espressif Systems. My build used version 3.3.10. If a newer one is offered, you can pick 3.3.10 from the version list to match mine.

**You should see.** "ESP32S3 Dev Module" in the list of boards.

**If not.** Ask your AI assistant to walk you through it (see "Using this with an AI assistant").

### Step 2. Meet your board

**Do.** Find three pins on your board's pin diagram: **GND** (ground), **GPIO4** (on my board it is marked IO4) and the **5 V** pin. Plug the bare board into the computer with the USB data cable. Nothing else is wired yet. Set the multimeter to DC volts. Hold the black probe on GND. Touch the red probe to the 5 V pin, then to the pin marked 3V3 (3.3 volts). Touch only one pin with each probe.

**You should see.** About 5 V, then about 3.3 V.

**If not.** Check the pin diagram again. Try another USB cable.

Now unplug the board.

### Step 3. Upload a first tiny sketch

A sketch is Arduino's word for a program.

**Do.** Plug the board back into the computer. In Arduino IDE, make a new sketch. Delete everything in it. Copy in the FirstRead code from the end of this guide. Under Tools, set Board to "ESP32S3 Dev Module" and Port to your board's port. Click Upload. When it finishes, open Tools, then Serial Monitor. This window shows the text the board sends. Set its speed to 115200.

**You should see.** A new line about ten times a second: a number, then "mV at GPIO4". (mV means millivolts, thousandths of a volt.) With nothing wired to GPIO4, the number is only noise.

**If not.**

- No port in the list: your cable may be charge-only. Use a data cable. If it still does not show, the board's UART socket may need a driver: its seller's page says which.
- The upload works but the Serial Monitor stays empty: look at Tools, then USB CDC On Boot. On a board with two USB sockets, plug into the one marked UART and leave this setting on Disabled. On a board that has only its built-in (native) USB socket, set it to Enabled and upload again.

### Step 4. Upload the viewer firmware

Firmware is the program that lives on the board.

**Do.** Download the code from <https://jco.ventures/lab/assets/pertzel-ecg-bench.zip> and unzip it. Its `PertzelECGBench` folder holds two files, `PertzelECGBench.ino` and `viewer_page.h`. Keep them together in that folder. Open the `.ino` file in Arduino IDE. Under Tools, choose the settings below. Click Upload. This replaces whatever program was on the board. Then open the Serial Monitor at 115200.

| Setting under Tools | On my board | As the menu prints it |
| --- | --- | --- |
| Board | ESP32S3 Dev Module | ESP32S3 Dev Module |
| USB CDC On Boot | Disabled (my cable is in the UART socket) | Disabled |
| Flash Mode | DIO | DIO 80MHz |
| Flash Size | 16 MB | 16MB (128Mb) |
| Partition Scheme | 3 MB APP / 9.9 MB FATFS | 16M Flash (3MB APP/9.9MB FATFS) |
| PSRAM | OPI PSRAM | OPI PSRAM |

Your board may differ. The firmware's notes say: "Match the actual hardware when using a different S3." My own build chose these same settings with command-line tools, not through these menus (see "Not checked yet").

**You should see.** Lines like these in the Serial Monitor:

```
Pertzel Lab | GPIO4 signal recorder
Wi-Fi network: Pertzel-ECG-XXXXXX
Wi-Fi password: xxxxxxxxxxxxxxxxxxxx
Open http://192.168.4.1/
USB stream: BEGIN or END on its own line. Network details: ?
```

Your board makes up its own network name and its own password. Write both down. Treat the password like any Wi-Fi password. It stays the same when the board is switched off.

**If not.**

- You missed the lines: set the line ending to "New Line", type `?` and press Enter.
- An error that says "Select an ESP32-S3 board": the Board setting is wrong.
- A repeating message that "Bench Wi-Fi or credential storage failed": check the settings against your board and upload again.

### Step 5. Open the viewer

**Do.** On your computer, open the Wi-Fi list. Join the network from Step 4 with its password. Open Chrome or Edge. In the address bar, type `http://192.168.4.1/` and press Enter.

**You should see.** A page called "Pertzel Lab ECG Studio" with the heading "Live monitor". A line moves across a ten-second window. "Sample rate" reads about 200 Hz (Hz means times a second). "Recorded samples" reads 0. With nothing wired to GPIO4, the line is only noise.

**If not.**

- Check you are on the board's Wi-Fi, not your home Wi-Fi.
- Type the address exactly. It starts with `http://`, not `https://`.
- The board's Wi-Fi is not connected to the internet, so other web pages will not load while you are on it. That is normal.
- If the page says "Link interrupted · retrying", bring it to the front and wait.

### Step 6. Build the voltage divider and prove it

Unplug the board first.

**Do.**

1. Set the multimeter to ohms (Ω) and measure both resistors. One reads about 4.7 k. The other reads about 10 k.
2. Push the 4.7 kΩ resistor into the breadboard with its two legs in two different empty rows. Call the first row IN. Call the second row the junction.
3. Push the 10 kΩ resistor in with one leg in the junction row and the other leg in a third row. Join that third row to the board's GND with a jumper wire.
4. Join the IN row to GND with a second jumper wire. This is your test wire. Plug the board in. Measure the junction with the multimeter (black probe on GND).
5. Unplug. Move the test wire from GND to the 3V3 pin. Plug in. Measure the junction again. It should read about 2.24 V. If it reads more than 3.3 V, stop and check your wiring before you go on.
6. Unplug. Add a jumper wire from the junction row to GPIO4. Plug in, open the viewer and read "Raw input". Unplug, move the test wire back to GND, plug in and read it again.
7. Unplug. Take the test wire out. Leave both resistors and the GPIO4 wire in place.

Use one test wire and move it. Never join 3V3 straight to GND.

**You should see.** Near 0 V at the junction with the test wire on GND. About 2.24 V with it on 3V3 (3.3 × 10 ÷ 14.7 = 2.24). In the viewer, a clearly higher "Raw input" number on 3V3 than on GND. My notes say: "A clear upward step in counts is the pass."

**If not.** Check each leg is in the row you think it is. Check the two resistors are not swapped.

Each unplug stops the board's Wi-Fi. Join it again if the page stops.

### Step 7. Wire in the sensor

Unplug the board first.

**Do.** Make the connections in this table. The sensor has three pins: VCC (power in), GND (ground) and OUT (the signal; DFRobot's diagram prints it as "Anglog Out"). Find them on DFRobot's pin diagram for the sensor: <https://wiki.dfrobot.com/sen0213/>. Do not go by wire colour. Leave the sensor's 3.5 mm jack empty.

| From | To |
| --- | --- |
| ESP32-S3 5 V pin | Sensor VCC |
| ESP32-S3 GND | Sensor GND. The far end of the 10 kΩ resistor is already on GND from Step 6. |
| Sensor OUT (the analog output) | The IN row, which is the free end of the 4.7 kΩ resistor |
| The other end of the 4.7 kΩ resistor | The junction, with GPIO4 and the top of the 10 kΩ resistor. Already done in Step 6. |
| Sensor 3.5 mm jack | The pad cable. Leave it out until Part B. |

<figure class="wide"><svg viewBox="0 0 720 250" width="100%" xmlns="http://www.w3.org/2000/svg" font-family="Nunito Sans, sans-serif">
<rect x="10" y="30" width="170" height="190" rx="14" fill="#FBEDEC" stroke="#C0443C" stroke-width="2"/>
<text x="95" y="56" text-anchor="middle" font-size="15" font-weight="800" fill="#1B232C">Sensor (SEN0213)</text>
<text x="168" y="92" text-anchor="end" font-size="14" font-weight="700" fill="#1B232C">VCC</text>
<text x="168" y="142" text-anchor="end" font-size="14" font-weight="700" fill="#1B232C">OUT</text>
<text x="168" y="192" text-anchor="end" font-size="14" font-weight="700" fill="#1B232C">GND</text>
<text x="22" y="142" font-size="11" font-weight="600" fill="#5A6470">3.5 mm jack:</text>
<text x="22" y="157" font-size="11" font-weight="600" fill="#5A6470">pads, Part B only</text>
<rect x="540" y="30" width="170" height="190" rx="14" fill="#EAF0FB" stroke="#3F5FC0" stroke-width="2"/>
<text x="625" y="56" text-anchor="middle" font-size="15" font-weight="800" fill="#1B232C">ESP32-S3 board</text>
<text x="552" y="92" font-size="14" font-weight="700" fill="#1B232C">5 V</text>
<text x="552" y="142" font-size="14" font-weight="700" fill="#1B232C">GPIO4</text>
<text x="552" y="192" font-size="14" font-weight="700" fill="#1B232C">GND</text>
<path d="M180 87 H540" fill="none" stroke="#C0443C" stroke-width="3"/>
<path d="M180 187 H540" fill="none" stroke="#1B232C" stroke-width="3"/>
<path d="M180 137 H250" fill="none" stroke="#087F79" stroke-width="3"/>
<rect x="250" y="124" width="92" height="26" rx="6" fill="#FFF4DE" stroke="#B26A00" stroke-width="2"/>
<text x="296" y="142" text-anchor="middle" font-size="13" font-weight="800" fill="#1B232C">4.7 kΩ</text>
<path d="M342 137 H540" fill="none" stroke="#087F79" stroke-width="3"/>
<circle cx="420" cy="137" r="5.5" fill="#087F79"/>
<text x="420" y="118" text-anchor="middle" font-size="12" font-weight="800" fill="#087F79">junction</text>
<path d="M420 137 V150" fill="none" stroke="#087F79" stroke-width="3"/>
<rect x="388" y="150" width="64" height="24" rx="6" fill="#FFF4DE" stroke="#B26A00" stroke-width="2"/>
<text x="420" y="167" text-anchor="middle" font-size="13" font-weight="800" fill="#1B232C">10 kΩ</text>
<path d="M420 174 V187" fill="none" stroke="#1B232C" stroke-width="3"/>
<circle cx="420" cy="187" r="4.5" fill="#1B232C"/>
<text x="360" y="78" text-anchor="middle" font-size="11" font-weight="700" fill="#C0443C">power to the sensor</text>
<text x="300" y="205" text-anchor="middle" font-size="11" font-weight="700" fill="#1B232C">ground</text>
<text x="462" y="156" text-anchor="start" font-size="11" font-weight="700" fill="#087F79">scaled down</text>
</svg><figcaption>The whole circuit. The sensor's OUT goes through the 4.7 kΩ resistor to the junction. The junction goes to GPIO4, and through the 10 kΩ resistor to ground.</figcaption></figure>

![{wide} The breadboard from above: the ESP32-S3 board, jumper wires and the two resistors](pictures/breadboard-wiring.jpg "My wiring: the board on the left, the two resistors on the right, jumper wires between.")

Then plug the board in and open the viewer.

**You should see.** The live monitor running as before. If you want to check with the meter (black probe on GND): on my build it read 1.60 V at the sensor's OUT and 1.07 V at the junction. The junction should be about 68% of OUT.

**If not.** If the viewer says "Input near zero", check the sensor's power and OUT wires, and push every jumper wire in firmly. I had to push my GPIO4 wire back in. After that, my typical reading went from 29 to 1,235. A wiggling line is not proof that the sensor is connected.

## Part B. Pads on. Power bank only.

From here on, the board runs from the power bank. If you ever need to plug it back into the computer, take the pads off your skin first.

Nobody has run this part from a power bank yet, me included. My own run, the one in the reel, was on my computer's USB, which this guide tells you not to do.

Two things to know before you start. While your computer is on the board's Wi-Fi it has no internet, so if you are using an AI assistant, run it on your phone. And the board's "USB stream" line and the viewer's "Use USB" button are for the bench, with the pads off: you will not need them here.

### Step 8. Switch to the power bank

**Do.** Unplug the USB cable from the computer. Check that the power bank is **not** plugged into its charger. Plug the board into the power bank. Keep only one USB cable in the board. On your computer, join the board's Wi-Fi again and open `http://192.168.4.1/`.

**You should see.** The same live monitor, with "Sample rate" at about 200 Hz. The network name and password have not changed.

**If not.** If the board will not start, or switches off after a while, try a different power bank. Many power banks switch themselves off when very little power is drawn. If no power bank keeps the board running, stop here: Part A is the whole build with the pads off. Do not fall back on a wall charger, the computer, or a power bank that is charging.

Use an ordinary enclosed USB power bank. Charge it on its own, through its own port, before you start. Do not wire up a bare battery.

### Step 9. Pads on

This is still a learning build. It is not a medical device, and nothing it shows is health advice.

**Stop. Check three things before a pad touches your skin.**

1. The board is not plugged into a computer.
2. The board is not plugged into a wall charger, or into any USB socket that is fed from the wall.
3. The power bank is not plugged into its charger.

The only USB cable in the board goes to the power bank.

**Do.** Plug the pad cable into the sensor's 3.5 mm jack. Clip its three leads onto the three pads. DFRobot's own picture of where the pads go is on <https://wiki.dfrobot.com/sen0213/docs/19008>. It draws a red pad marked RA on the wearer's right side of the chest (the left of the picture), a yellow pad marked LA on the wearer's left, and a green pad marked RL low on the wearer's right side. The cable's three leads are red, yellow and green. Its advice, in its words: "Keep sensor pads as close to the heart as you can" and "Make sure the RA and LA sensor pads are on correct sides of the heart". In the reel I did it another way: my wrists rest on two of the pads and the third, on the green lead, is on my leg. That is the placement in the reel. My notes do not say which wrist had which lead. Sit still and keep the leads still.

DFRobot's own page says to view the trace on a PC with the Arduino Serial Plotter. That needs a USB cable to a computer, so do not do it with the pads on.

![Two wrists resting on stick-on pads on a desk](pictures/pads-on-wrists.jpg "In the reel: my wrists resting on two of the pads. That run was on my computer's USB, which this guide tells you not to do.") ![A stick-on pad with a green lead on a leg](pictures/pad-on-leg.jpg "The third pad, on the green lead, on my leg.")

**You should see.** The trace changes as the pads make contact. The sensor has lights marked R and L. They are its lead-off indicators, one for each sensing lead, so they should change as each pad makes contact. I have not noted which way they go.

**If not.** If the viewer says "Small input range", check the R and L lights and press each pad down again. If the trace looks fuzzy, that may be mains hum. Go to Step 10.

### Step 10. Filter the hum and read the trace

Mains power alternates. Here in Australia it does so about 50 times a second, written 50 Hz. Nearby wiring and powered equipment can put that hum into the leads. On my own run, the viewer's "Raw signal quality" line read "50 Hz interference".

**Do.** In the viewer, set **Line filter** to **50 Hz**. If the mains in your country is 60 Hz, choose 60 Hz. Wait five to ten seconds.

**You should see.** A cleaner line with a peak that repeats. Then a number appears under "Estimated heart rate".

That number is the viewer's own estimate. It is worked out from the gaps between peaks, and it needs at least four usable gaps. On my one run, on myself, it read about 66 beats a minute. It was not checked against another device. It cannot tell you anything about the health of your heart.

**If not.** Read the small message under the number. It says what the viewer is waiting for. Keep still. Move the leads away from power cables.

The filter only changes the drawn line and the beat finder. Saved data stays raw.

To keep a recording, press **Record**, then **Stop**, then **Save CSV**. Keep recordings of your own body private unless you decide to share them.

**When you finish, take the pads off first.** Only then plug the board into anything else.

## What has been checked, and what has not

**Checked on my board, on USB power (from my build notes):**

- The wiring, with the pads off. "The current wiring has been tested off-body."
- The upload. On 6 December all 1,162,560 bytes of the program were read back from my board and matched.
- The viewer over Wi-Fi. On 4 December, with the pads off and that day's version of the page, the viewer received 20,105 readings in a row in 100 seconds, and the board averaged 200.00 readings a second. On 6 December the board served the page in this download byte for byte, and a test program received 3,001 readings in a row over Wi-Fi in 15.0 seconds.
- My notes do not say whether the pads were on or off for the two 6 December checks.

**Checked on a computer only, with no board involved:**

- The code in the download compiles. On 6 December both sketches were compiled from the download itself using command-line tools: the viewer firmware with the settings in Step 4, and FirstRead with the same settings except PSRAM. The viewer firmware came out the same as the one on my board in all but 70 of its 1,162,560 bytes: the compile time and two checksums.
- The heart-rate estimate, in computer tests of the page's own code. A made-up 73 beats-a-minute wave gave an estimate within 1. Sixty-six ten-second windows cut from four saved pads-off recordings gave no number, as they should.

**Not checked yet:**

- A run from a power bank. My notes: "Its physical test is deferred."
- The pads' electrical safety on the finished build. My notes: "A check of electrode leakage and protection on the assembled system is still outstanding."
- The heart-rate number on a person, against another device. The reel shows one run, on myself, and says so.
- Any board other than mine.
- The Arduino IDE route in Steps 1, 3 and 4. My build was compiled and uploaded with command-line tools (arduino-cli and esptool), not through the IDE's menus. The settings are the same ones.
- The FirstRead sketch running on a board. It compiled. No run is recorded.

## If something goes wrong

Each step has its own "If not". Three more things to check:

| What you see | What to check |
| --- | --- |
| The Heart light on the sensor flashes but the line is flat | With the pads off and the jack empty, measure OUT and the junction. The junction should be about 68% of OUT. If it is, follow the wire to the GPIO4 pin and measure there. |
| "ADC limit reached" | Some readings hit the end of the scale. If it also reports 50 Hz interference, turn on the 50 Hz filter. |
| "50 Hz interference" | Turn on the Line filter and move the leads away from power cables. The message may stay: that line describes the raw input, and the filter cleans only the drawn trace and the beat finder. |

## Using this with an AI assistant

You can give this guide to Claude or ChatGPT and ask it to coach you. Attach the guide, then paste this:

```
I am a beginner. I am building the home ECG in the attached guide from Pertzel Lab. Please be my bench helper.

1. Read the whole guide first. Follow its safety rules exactly. The most important one: the pads never touch my skin while the board is plugged into a computer, a wall charger or anything else fed from the wall, or while the power bank is charging. If I ask for a way round that rule, say no.
2. Start by listing every part I need. Then take me through the steps one at a time. After each step, ask me what I see before you go on.
3. Use plain words. Explain any term I have not met.
4. Do not change the pins, the resistor values or the wiring. Use the real code named in the guide. Do not write new firmware unless I ask. If you do, tell me it is untested.
5. If the guide does not cover something, say so. Do not guess.
6. This is not a medical device. Do not tell me what a reading means for my health.
```

**Facts the assistant needs**

- **Power.** Part A, pads off the skin: the board is on the computer's USB. Part B, pads on: the board runs from a USB power bank that is not charging, and no other USB cable is in the board. The author's own run was on a computer's USB; this guide does not do it that way. In Part B the computer is on the board's Wi-Fi and has no internet, so the assistant runs on a phone. The board's "USB stream" and the viewer's "Use USB" button are for the bench, pads off.
- **Board.** ESP32-S3 only. Mine is a dual-USB ESP32-S3-WROOM-1 with 16 MB of flash and 8 MB of extra memory (PSRAM). My USB cable is in the UART socket.
- **Sensor.** DFRobot "Gravity: Analog Heart Rate Monitor Sensor (ECG) for Arduino", SEN0213, with an AD8232 chip. It accepts 3.3 to 6 V and DFRobot recommends 5 V. Three pads: two sensing leads and one reference lead.
- **Wiring.** 5 V pin to sensor VCC. GND to sensor GND. Sensor OUT to one end of the 4.7 kΩ resistor. The other end goes to the junction. The junction goes to GPIO4 (ADC1_CH3) and to the 10 kΩ resistor. The other end of the 10 kΩ resistor goes to GND.
- **Divider.** 3.3 × 10 ÷ 14.7 = 2.24 V. The junction is about 68% of OUT. It scales. It does not filter.
- **Reading.** 12-bit ADC, 0 to 4095 counts, attenuation setting `ADC_11db`, 200 samples a second (one every 5,000 microseconds, from a hardware timer).
- **Firmware.** `PertzelECGBench.ino` with `viewer_page.h` beside it. The Espressif esp32 package (3.3.10 was used). No extra libraries. Settings as in Step 4. The author built and uploaded it with command-line tools (arduino-cli and esptool); the Arduino IDE 2 route in the guide uses the same settings and has not been tried.
- **Wi-Fi.** The board is its own access point. The name is `Pertzel-ECG-` plus six characters. The password is 20 characters, made on first start and kept after power off. Both are printed on the serial port at 115200 at start, and again when you send `?` and a new line. At most two devices can join. The board does not join a home router and needs no internet.
- **Viewer.** `http://192.168.4.1/` in Chrome or Edge. It must be that exact address. Live monitor, ten-second window, raw ADC counts. Line filter: Off, 50 Hz or 60 Hz. Record, Stop, Save CSV.
- **Heart-rate estimate.** It needs four usable beat gaps. A blank is normal when the signal is poor.
- **What "working" looks like.** The serial lines in Step 4. About 200 Hz in the viewer. About 2.24 V at the junction in the Step 6 test. On my build with the sensor wired: 1.60 V at OUT, 1.07 V at the junction and a typical reading of 1,235 counts. With pads on and the 50 Hz filter: a repeating peak and an estimate (about 66 on my one run).
- **Not verified.** Everything under "Not checked yet" above.

## The code

### 1. FirstRead: the first tiny sketch (copy this)

This is the whole file, `FirstRead.ino`, from the build.

```cpp
#include <Arduino.h>
constexpr uint8_t adcPin = 4;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(adcPin, ADC_11db);
}

void loop() {
  Serial.print(analogReadMilliVolts(adcPin));
  Serial.println(" mV at GPIO4");
  delay(100);
}
```

What it does, line by line:

- `adcPin = 4` picks GPIO4.
- `Serial.begin(115200)` opens the link to the Serial Monitor at speed 115200.
- `analogReadResolution(12)` asks for 12-bit readings, which are numbers from 0 to 4095.
- `analogSetPinAttenuation(adcPin, ADC_11db)` sets the pin's input range. The full firmware uses the same setting.
- `loop()` reads the pin in millivolts, prints it, waits 100 milliseconds, and repeats.

If the upload stops with an error about a strange character, retype the two quote marks as plain straight quotes. Copying from a PDF sometimes changes them.

Status: it compiled cleanly for the ESP32S3 Dev Module on 1 December 2026. The build's files do not record it being run on the board.

### 2. The viewer firmware (download)

Download: <https://jco.ventures/lab/assets/pertzel-ecg-bench.zip>

The download holds the viewer firmware, the FirstRead sketch, this guide as a text file, a licence and the credits. The code is mine, written with Codex. It is free to use and change under the MIT licence, with no warranty. The guide and its pictures stay mine: share them as they are.

The viewer page carries one 30-second public recording for its replay demo: PhysioNet BIDMC v1.0.0, record 02 (Pimentel et al.), shared under the ODC-By 1.0 licence. The page shows that credit. No data recorded from me is in the download. Its pictures include a photo of my own trace on the screen.

The full firmware is two files:

| File | Size | What it is |
| --- | --- | --- |
| `PertzelECGBench.ino` | 365 lines | The program. It reads GPIO4, makes the Wi-Fi network and serves the viewer. |
| `viewer_page.h` | 5,834 lines, 217,427 bytes | The whole ECG Studio web page, packed into one file for the board. |

It is too big to print here or to copy out of a PDF, so it is a download. It needs no extra libraries. The firmware's notes say: "The firmware uses stock Arduino-ESP32 libraries."

What it does: it reads GPIO4 200 times a second. On my board it keeps the last 12,000 readings, which is 60 seconds. It serves the viewer page and the readings over the board's own Wi-Fi.

How to upload it and what you should see: Step 4.

## Where the facts come from

My build notes and code, written with Codex between 1 and 6 December 2026. DFRobot's pages for the SEN0213 sensor. PhysioNet's page for the BIDMC dataset. Espressif's own files and pages for the ESP32-S3: the names of the settings, and its part names. The reel and its fact check.

Pertzel Lab · [jco.ventures/lab](https://jco.ventures/lab/) · @j_co_adventures
