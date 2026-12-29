# Optional microphone

**Optional and not tested: nobody has built this with a real microphone yet.**

[Back to the owl](README.md) · [Building guide](GUIDE.md#part-2-build-your-owl)

The normal owl has no microphone and does not need one. The software for it is written and passes its tests on a PC, with made-up sounds. If you try it, you are the first: please tell how it went in an issue.

## What it does
The owl gets two more movements that follow music:

- **Beat:** the wings beat with the drum
- **Level:** the louder the music, the higher the wings

Quiet and loud music should both work, the owl adjusts itself. When the music stops, the wings slowly go back to the still scene. The preview on the phone cannot hear the room, so it shows a sample beat.

## Privacy
- The microphone is **off** until you turn it on in **Settings > Microphone**. A reset of the Wi-Fi settings turns it off again
- It listens only while Beat or Level is showing. Then the page shows a red sign at the top
- The owl turns the sound into loudness and beat and throws it away at once. It does not record, save or send anything. The page gets neither the sound nor these numbers
- The owl has no account: everybody on your home Wi-Fi can open the page, and can turn the microphone on there
- Without a microphone inside, the page shows nothing about one. The normal software (`MIC 0`) has no microphone code in it at all

## The part
One **INMP441** microphone board (I2S), the **round one, 14 mm**, about $3 to $5. Use it without pin strips. The holder is already on the back panel: the four small walls beside the flat cable.

## Wires
**Unplug the USB cable before you solder.**

| Microphone | ESP32-C3 Super Mini |
|---|---|
| SCK | 3 |
| SD | 4 |
| WS | 10 |
| VDD | **3.3, never 5V** |
| GND | G |
| L/R | GND, with a short wire on the microphone board |

> **VDD to 3.3, never 5V:** 5V kills the microphone.

![Left: the back panel from inside, the microphone sits in its holder beside the flat cable. Right: its six wires, SCK to 3, SD to 4, WS to 10, VDD to 3.3, GND to G, L/R to GND](guide/mic.png)

- Follow the letters printed on your own board, not the drawing.
- The hole **G** takes the wire of the microphone and the G wires of the flat cable.
- Keep all wires away from the antenna end of the ESP. Pins 20, 21 and 0 beside it stay empty.
- An extra button on pin 3 has to go: the microphone needs that pin.

## Put it into the holder
1. Turn the side with the small sound hole **toward the inside of the owl**. The wires are on this side too.
2. Put soft foam tape, about 2 mm thick, on the other side, the one with the metal chip. It has to be thicker than the chip.
3. Press the board into the holder. **The sound hole stays free:** no tape, no glue and no wire over it. In the drawing the WS wire runs very close to the hole: lead yours around it.

## Try it, in this order
**1. The microphone on a loose board, outside the owl.** Solder it to a spare ESP32-C3 Super Mini.

- Open `tools/test/mic_test/mic_test.ino` in the Arduino IDE and choose the board as in the [guide](GUIDE.md#4-put-the-software-on-the-board).
- In the menu **Tools** set "USB CDC On Boot" to **Enabled**, or you will see no text. Upload, then open the Serial Monitor at 115200.
- In a quiet room it must say `Mic found`. If it says `No mic`, check the wires.
- Play music with a clear drum. `BEAT` should come with the drum.

**2. The same inside the closed owl.** Build the microphone in, load `mic_test.ino` onto the owl's own board, close the owl and play the music again. In an owl that is already in use, "Erase All Flash Before Sketch Upload" must be **Disabled**, or your scenes and the Wi-Fi settings are lost. The lights do nothing useful in this test. Go on only if `BEAT` still comes with the drum.

**3. Only then the real software.** In `filin.ino` change `#define MIC 0` to `#define MIC 1` and upload it as in the [guide](GUIDE.md#4-put-the-software-on-the-board). Turn the microphone on in **Settings > Microphone**, then choose Beat or Level in **Colors**. No **Microphone** in the settings? Then the owl did not find it at the start: check the wires.

**With `MIC 1` a button on pin 3 stops working. The BOOT button on the board still does everything.**

## What is not known
- **How well it hears inside the body.** Sound comes in only through the openings for the light. Nobody has tried if that is enough for a clear beat
- **If it weakens the Wi-Fi.** The microphone board has metal on it and sits about 2 cm from the ESP board. Compare the Wi-Fi before and after
- If the limits for "silence" and "beat" fit real music. They come from the data sheet and from made-up sounds
