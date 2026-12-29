# Filin owl lamp: user guide

Filin is an owl for your wall. Lights inside the body throw moving wings onto the wall around it. You control it from any phone, without an app.

- **You have a finished owl:** read [part 1](#part-1-use-your-owl).
- **You want to build one:** start with [part 2](#part-2-build-your-owl), then part 1.

## Safety first
- **Test version, December 2026:** this owl has not been built as a whole yet. Fits, strength and light come from the 3D model.
- Use a good 5 V USB adapter with 2 A or more.
- How warm the closed body gets has not been measured yet. Do not leave the owl on without watching it, and never cover it.
- Do not look into the lights from close by.
- Unplug the owl before you open it.

---

# Part 1: Use your owl

## 1. Connect it to your Wi-Fi
You do this once. It takes about 3 minutes. You need a phone and the password of your home Wi-Fi.

![Three screens: choose the network, type the password, done](guide/first_start.png)

1. **Plug in the owl.** Do not hang it up yet, because the code is on its back.
2. **Scan the big code, "START HERE",** with the camera of your phone. Tap **Join**. The phone now uses the owl's own Wi-Fi, called `filin`.
3. **Wait for the owl's page.** It should open by itself. If it does not, open `4.3.2.1` in the browser. If the phone says "no internet", stay connected.
4. **Tap your home Wi-Fi** in the list and type its password.
5. **Watch the owl.** Two slow wing beats: it worked. Red eyes: it did not, try again.
6. **Put your phone back on your home Wi-Fi** and open `filin.local`.

## 2. Put it on your home screen
Then the owl is one tap away. Open `filin.local` first.

| Phone | How |
|---|---|
| iPhone | In Safari: **Share**, then **Add to Home Screen** |
| Android | In Chrome: **three dots**, then **Add to Home screen** |

Other people at home do the same. They only need your home Wi-Fi. In **Settings > Open it on another phone** you find a code they can scan.

## 3. Hang it up
You need two screws in the wall, side by side, **34 mm apart**, at the same height. The heads must be smaller than 9 mm, the screws thinner than 4.5 mm. Let the heads stand out about 6 mm from the wall: the back panel is 3 mm thick and must fit behind them.

Lead the cable away downward, put both keyholes over the screws and let the owl slide down. It should sit flat on the wall. Pull gently to check that it holds.

A plain, light wall and a dark room give the best wings. Leave about half a meter free on each side.

## 4. The page
![The three tabs: Scenes, Colors, Settings](guide/page.png)

**Scenes**

- The round button switches the lights on and off.
- The big bar is the brightness.
- Tap a picture to change the scene.
- **Moves:** Flap beats the wings three times. Blink and Wink move the eyes. Startle is a short white flash.
- **Change scenes by itself** goes through all scenes.

**Colors**

- Choose what to color: both wings, one wing, or the eyes. Then pick a color.
- **Movement** is how the light moves: steady, flying, gliding, breathing and more. Speed and Contrast change its character.
- Tap **Save as scene** to keep your look. There are 8 places, so it replaces one of the old scenes. The page tells you which one.

**Settings**

- **Wi-Fi:** which network the owl uses, and its address.
- **More:** power limit, LED check, and the owl's own Wi-Fi. **First scenes** brings back the 8 scenes of a new owl.

## 5. Without a phone
Plug the owl in. **Within 3 seconds** pull the plug and put it back: next scene. Repeat it quickly to go further.

The owl counts how long it was on, not how long it was off. So if it has been on for a while, the first pull only restarts it, the second quick one changes the scene.

If you switched the owl off on the page, it stays dark when you plug it in again. Switch it on on the page, or plug it in and do the quick pull.

## 6. When something does not work

| Problem | What to do |
|---|---|
| The big code does not scan | Join by hand in the phone's Wi-Fi settings. Name `filin`, password `filinlight` |
| The page does not open after joining | Stay on `filin` and open `4.3.2.1`. If the browser warns that the page is not secure, continue |
| My Wi-Fi is not in the list | The owl only sees 2.4 GHz Wi-Fi. Many routers have a separate name for it. Move the owl closer to the router |
| Red eyes after the password | Check the password. Capital and small letters count |
| `filin.local` does not open | Is the phone on the home Wi-Fi, not on a guest network? Turn off any VPN. Some older phones do not find the name: use the number address from **Settings > Wi-Fi** |
| It worked, now the page is gone | New router or new password? The owl then turns on its own Wi-Fi again after about 2 minutes. Take it down and connect it again |
| Left and right are swapped | **Settings > Check the LEDs > Swap left and right** |
| The wings go down instead of up | **Settings > Check the LEDs > Swap up and down** |
| A part of one wing stays dark | **Settings > Check the LEDs** shows which light is broken |
| The owl flickers or restarts | The USB adapter is too weak. Use one with 2 A or more, or choose a lower limit in **Settings > Power limit** |
| You built the owl yourself, and the Wi-Fi or the start is bad | See [Wi-Fi or start problems](#7-wi-fi-or-start-problems) |
| The light is dimmer than it should be | Check the brightness, and that **Settings > Power limit** says **No limit** |

**Reset the Wi-Fi settings:** unplug the owl, take out the two screws of the back panel and take it off. Plug the USB cable into the panel alone and press the small BOOT button on the board 8 times quickly. It worked when the Wi-Fi `filin` shows up on your phone. Your scenes stay.

## 7. Who can control it
Everyone on your home Wi-Fi. The owl has no account, sends nothing to the internet and has no camera. It comes without a microphone. Your Wi-Fi password is stored on the board inside the owl, so reset the Wi-Fi settings before you give the owl away.

**Only if somebody built the optional microphone into your owl:** it is off until you turn it on in **Settings > Microphone**, and a reset of the Wi-Fi settings turns it off again. It listens only while the movement Beat or Level is showing, and then the page shows a red sign at the top. The owl turns the sound into loudness and beat and throws it away at once. It does not record, save or send anything. If there is no **Microphone** in the settings, your owl has none.

---

# Part 2: Build your owl

You need a 3D printer with a bed of 256 x 256 mm, a soldering iron, and an evening or two.

## 1. Parts

**One owl costs about $15 in parts, or $28 with the USB adapter.**

![The board, ESP32-C3 Super Mini](guide/board.jpg)

**This is part 1, the board. It must be an ESP32-C3 Super Mini.** It has 8 holes on each side. The ESP32-C6 Super Mini looks almost the same, but usually has 10. It does not work here: another chip, and too long for its seat.

**To buy** (prices in US dollars, found in online shops on 28 December 2026, without tax and shipping)

| No. | Part | Amount | What it is for | Cost in one owl | Pack used for the price |
|---|---|---|---|---|---|
| 1 | ESP32-C3 Super Mini | 1 | The small computer with Wi-Fi. 18 x 22.8 mm, USB-C | $5.95 | 1 for $5.95 |
| 2 | LED strip WS2812B, 5 V, 100 LEDs per meter, 10 mm wide, IP30 | 28 LEDs | The wings. Cut into 4 pieces of 7 LEDs. IP30 means without a rubber coating | $2.52 | 1 m for $8.99 |
| 3 | Round WS2812B boards, 10 mm, one LED each | 2 | The eyes | $0.32 | 100 for $15.99 |
| 4 | Plug FC-10P, 2 x 5 contacts, 2.54 mm | 1 | On the back panel. Closing the panel makes the connection | $0.52 | 25 for $12.91 |
| 5 | Box header DC3-10P, 2 x 5, 2.54 mm, straight | 1 | In the body, takes the plug | $0.29 | 36 for $10.34 |
| 6 | Flat cable, 10 wires, 28 AWG, 1.27 mm spacing | 12 cm, buy 15 | From the board to the plug | $0.40 | 3 m for $7.98 |
| 7 | M3 screws with a round head, 10 or 12 mm | 2 | Close the back panel. Not longer than 13 mm, head up to 7 mm wide | $0.32 | 50 for about $8 |
| 8 | Thin wire, about 26 AWG, three colors | about 2 m | From the LEDs to the box header | $0.50 | set for about $12 * |
| 9 | PLA or PETG, dark | about 230 g | Body, legs, tail, panel, bridge | $3.22 | 1 kg for $13.99 |
| 10 | PLA or PETG, white | about 15 g | First layers of the panel, eye covers. Same material as the dark one | $0.21 | 1 kg for $13.99 |
| 11 | Glue, slow epoxy | a little | Eyes, tail, legs, bridge, box header | $0.50 | about $6 * |
| 12 | USB adapter 5 V, 2 A or more, with USB-C cable | 1 | Buy one with a safety mark (UL or ETL in the USA). The USB-C plug must be narrower than 13 mm | $12.99 | 1 for $12.99 |

If you have nothing at home and buy every pack, you pay about $130 once. Many parts are then left over, so share them with a friend or look for single pieces. Prices change, and * is an estimate.

You also need two wall screws, solder, some heat shrink tube, and a multimeter.

**To print**

| File | Part | Weight |
|---|---|---|
| `1a_back_panel_qr.stl` and `1b_tail.stl` | Back panel with the two codes, tail | about 40 g together, with supports |
| `2_body.stl` | Body | about 160 to 167 g with supports, depends on the slicer |
| `3_legs.stl` | Two legs | 29 g with supports |
| `4_eye_covers.stl` | Eye covers, two pairs, one is spare | 1 g |
| `5_contact_bridge.stl` | Bridge that holds the box header | 2 g |

## 2. Print
Settings for all parts: 0.4 mm nozzle, 0.2 mm layers, 3 walls, 15 % infill. The files are in the folder `print` and already lie the right way. Do not turn them.

| Order | File | Supports | Brim | Notes |
|---|---|---|---|---|
| 1 | `5_contact_bridge.stl` | **off** | no | Small, so print it first. Try the box header in it: it must slide in with a little play. If you know that yours fits, print it together with the back panel |
| 2 | `1a_back_panel_qr.stl` | **off** | no | Two colors, see below |
| 3 | `1b_tail.stl` | on, tree, 35 degrees | no | Hollow behind, so the light can pass. Take all supports out: what stays there makes a shadow |
| 4 | `2_body.stl` | on, tree, 35 degrees | 5 mm | About 9 hours |
| 5 | `3_legs.stl` | on, tree, 35 degrees | 5 mm | |
| 6 | `4_eye_covers.stl` | on | no | White, 0.12 mm layers. Two pairs, one is spare |

**The back panel in two colors**

1. Start with white. The first layer must also be 0.2 mm high.
2. Pause at layer 4 and change to the dark filament.
3. Break off the two small blocks under the hooks.

![Back panel seen from the wall](guide/back_panel.png)

**Before you print the body, check the panel:**

- The phone can read the big code.
- The ESP board clicks into its seat.
- The screw heads fit into their pockets.

**The body:** watch the first layer, it stands on a narrow rim. Afterward pull the supports out through the open back with long pliers. Wear eye protection, and be careful with the thin edges of the openings.

Body file changed on 29 December 2026: open eyes, simpler inside, and a little more room for the eye LED. An owl printed from an older file still works. If its cover does not sit flat, the LED touches it: sand the back of the cover a little. If you have printed the very first file, cut the thin wall in front of the eye LED away before you put the LED in. Wear eye protection.

## 3. Wires
![Wiring diagram](guide/wiring.png)

The small numbers are the ten contacts of the plug. The same number below the line is the same contact on the side of the body. Here you see where the pins sit on the board:

![Pins of the ESP32-C3 Super Mini, seen from the side with the buttons](guide/board_pins.png)

You look at the side with the buttons, the USB socket is at the top. The red block at the other end is the antenna. Use a board without soldered pin strips: metal beside the antenna can stop the Wi-Fi. **Always follow the letters printed on your own board.** Many pinout pictures from shops show the back of the board: there left and right are swapped.

- **Three small cables with three wires each** go from the box header to the LEDs, without joints on the way. LED seat on pin 6: contacts **1, 5, 9**. LED seat on pin 7: **2, 6, 10**. Eyes: **3, 7, 8**.
- The two strips of one seat work together: join their DIN, their 5V and their G with short wires at the bottom.
- One seat goes to pin **6**, the other to pin **7**. If you swap them, you can correct it later on the page.
- The arrows on the strips point **up**, so DIN is at the bottom.
- Eyes: pin **5** to DIN of the first eye, DOUT of the first to DIN of the second. The letters are on the back of the round boards. 5V and GND go from the first eye to the second in the same way.
- **At the ESP:** twist the three 5V wires into one end, solder it and cover it with heat shrink tube. Only this one end goes into the hole **5V**. Do the same with the three G wires and the hole **G**. On the LEDs, G is called GND.
- **The plug:** everything between the ESP and the body goes through it. How to build it in: [the plug, step by step](docs/panel_plug.md).
- The order of the contacts differs between strips. Follow the letters on your strip, not the drawing.

**The ten wires of the flat cable.** **Count from the red edge:** the red wire is 1, the other edge is 10. Wire 4 is not used: count it too, but do not strip or solder its end.

| Wires | Use |
|---|---|
| 1, 2, 3 | 5V |
| 4 | not used |
| 5, 6, 7 | G |
| 8 | pin 5, eyes |
| 9 | pin 6, one LED seat |
| 10 | pin 7, the other LED seat |

> **Never swap 5V and G: the LEDs die.** On the solder side of the box header the order is mirrored. Plug the cable in by hand first, find each pin with the beeper of a multimeter and mark it. Check that 5V and G are not joined before you switch it on for the first time.

## 4. Put the software on the board
Do this **before** you close the owl.

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In the Boards Manager install **esp32 by Espressif**, version 3.3.
3. In the Library Manager install **Adafruit NeoPixel**.
4. Download this project and unpack it. **Rename the folder to `filin`**, or the Arduino IDE does not find all files. Open `filin.ino` in it.
5. Choose the board **ESP32C3 Dev Module** and the port of your board.
6. **If you update an owl that is already in use:** in the menu **Tools**, "Erase All Flash Before Sketch Upload" must be **Disabled**. Otherwise your scenes and the Wi-Fi settings are lost.
7. Click **Upload**.

No port to choose? Hold the BOOT button on the board while you plug it in.

## 5. Test all lights
Connect the owl as in part 1, or stay on the owl's own Wi-Fi, open `4.3.2.1` and tap **Use the owl's own Wi-Fi** (you can connect it later in **Settings**). Go to **Settings > Check the LEDs** and step through all 14 pairs. Every pair must light up on both strips. Repair now, it is much harder later.

## 6. Put it together
**The body and its three cables**

![Left: the open body from behind, with the bridge, the box header, the LED seats and the three cables. Right: the solder side of the box header with the numbers of its ten contacts](guide/body.png)

- **Left (or top), the open body from behind:** the orange bridge is glued to the two screw posts and holds the box header. One cable goes to each LED seat (1, 5, 9 and 2, 6, 10), one to the first eye (3, 7, 8).
- **Right (or bottom), the solder side of the box header, seen from inside the owl:** slot up, the contacts 1, 3, 5, 7, 9 are above and 2, 4, 6, 8, 10 below. This is the usual order, not compared with a real part. **Check each pin with the beeper of a multimeter:** if it says something else than the picture, the beeper is right.
- **Keep the middle of the head free: the light for the beams above the head crosses there.** Bend all wires flat against the back of the box header and lead them out to both sides, along the arms of the bridge to the screw posts. From there go forward along the outer wall of the head. Then lead the two LED cables down the front wall between the two LED seats and solder them to the lower end of the strips. Fix the wires with small drops of glue. Cut the wires for the LED seats 18 cm long, for the first eye 10 cm, between the two eyes 6 cm.

**Step by step.** The large numbers in this picture are the steps below.

![Step 1: LED boards in their holes in the flat inner wall, the cable 3, 7, 8 comes from the box header to the first DIN, then from the first DOUT to the second DIN. Step 2: two LED strips in their seat. Step 5: ESP in its seat, the wires cross and go to the pins. Step 6: contact bridge with the box header](guide/details.png)

1. **Eyes:** put each LED board into its hole in the flat inner wall from behind. The two small parts on the board go into the notches. Push the cover in from the front, tilted under the brow. The cover must not touch the LED. Use a small drop of glue. The numbers 3, 7 and 8 in this picture are contacts of the box header, not pins of the ESP. The orange bridge is glued in later, in step 6.
2. **LED strips:** stick two strips side by side into each seat, arrows up.
3. **Test again** before you glue anything else.
4. **Tail** from below and **legs** from the front, with glue.
5. **ESP:** antenna end under the lip, then press the USB end down until it clicks. Put the plug into its holder and the flat cable under the two bridges. Below the second bridge split the end of the cable: the 5V and G wires in one group, the three signal wires in the other. **The two groups cross there**, as in the picture. Then lead them **around the ESP seat**, one group on each side, and in to their pins from the side. **Keep all wires away from the lip:** the Wi-Fi antenna sits under it, and metal beside it can stop the Wi-Fi. Pins 20, 21 and 0 next to it stay empty. The four small walls beside the cable stay empty, unless you add the [optional microphone](MIC.md), which nobody has tested yet.
6. **Socket in the body:** glue in the contact bridge with the box header, [step by step here](docs/panel_plug.md).
7. **Close it:** hook the panel in at the bottom, swing it shut and put in the two screws. Do not squeeze a wire. Nothing may hang between the LED seats and the side openings, or it throws a shadow on the wings.

Now go to [part 1](#part-1-use-your-owl).

## 7. Wi-Fi or start problems
First try the board alone, without the flat cable. If it works then, a wire is the reason. Unplug the USB cable before you change anything.

| Problem | What to do |
|---|---|
| The Wi-Fi `filin` does not show up, is weak or drops | Keep pins **20, 21 and 0** empty. They sit beside the antenna, and a wire, solder or a pin strip there can stop the Wi-Fi. Lead all wires around the ESP seat |
| The board does not start with the wires on | Keep pins **2, 8 and 9** empty. The chip reads them when it starts, and a wrong level there can stop it. Then check that 5V and G are not joined |
| It starts, but restarts when the LEDs get bright | The USB adapter is too weak, or a 5V or G joint is bad. Use 2 A or more |
| Nothing happens after plugging in | Do not hold the BOOT button while you plug it in: the board then waits for new software. Unplug it and try again |
| The Wi-Fi is still bad with the board alone | Set `WIFI_LOW_POWER` to `1` near the top of `filin.ino` and upload again. It helps some boards with a poor antenna. If not, try another board |

