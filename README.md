<div align="center">

# Filin

**An owl for your wall. Its wings are made of light.**

[See it](#see-it) · [What it can do](#what-it-can-do) · [How it works](#how-it-works) · [3D models](3D_MODELS.md) · [Build it](#build-it) · [Connect it](GUIDE.md#part-1-use-your-owl) · [Examples](EXAMPLES.md) · [Help](GUIDE.md#6-when-something-does-not-work)

<img src="pictures/hero.jpg" alt="The owl on a dark wall with golden wings of light">

<em>Made with AI from the 3D model. Not a photo.</em>

</div>

> **Test version, December 2026.** The software passes its tests on a PC. The newest version has not run on a real lamp yet. The fits were tried on printed test pieces, and the first complete owl was printed on 29 December 2026. Some points are not confirmed yet, and nobody has measured the light on the wall or the heat in the body: see [what is tested](GUIDE.md#what-is-tested). If you build it now, you are one of the first. Something does not fit or work? Open an issue.

By day Filin is a small dark owl. In the evening 28 LEDs inside its body shine through narrow openings and draw wings, horns and tail feathers on the wall, about a meter wide. The wings can beat, glide and breathe. The eyes glow and blink.

You print it, solder a few wires and control it from any phone. No app, no account, no cloud.

| | |
|---|---|
| **Owl** | 23 cm high, about 240 g of plastic |
| **Wings of light** | about 1 m wide |
| **Lights** | 28 LEDs for the wings, 2 for the eyes |
| **Board** | ESP32-C3 Super Mini |
| **Power** | USB-C, 5 V, 2 A |
| **Parts for one owl** | about $15, plus the USB adapter (December 2026) |

## See it

![The owl beats its wings of light](pictures/wings.gif)<br>
*The scene Flight. Calculated from the 3D files and the light effects in the software. Not a photo.*

**Eight scenes are ready. You can change all of them.**

![Eight scenes: Night owl, Flight, Glide, Snow owl, Embers, Aurora, Rainbow, Forest](pictures/eight_scenes.jpg)<br>
*One moment of each scene, calculated from the 3D files. Not photos.*

![The owl with its wings of light above a sofa](pictures/room.jpg)<br>
*How big it is: the owl is 23 cm high, the wings of light are about 1 m wide. Made with AI from the 3D model. Not a photo.*

**[Turn the owl in 3D](3d/whole_owl.stl)** · [All parts in 3D](3D_MODELS.md) · [Files to edit (STEP)](3D_MODELS.md#files-to-edit)

## What it can do

- **Moving wings:** flying, gliding, breathing and more, with your speed and colors
- **Eight scenes** you can change and save
- **Each wing and the eyes** in their own color
- **Works on your home Wi-Fi** at `filin.local`. Everybody at home can use it
- **Without a phone:** switch it on, then quickly off and on again, and the next scene starts
- **Private:** no camera, nothing goes to the internet. It comes without a microphone; if you add the [optional one](MIC.md), it is off until you turn it on
- **Open:** your computer or your smart home can control it too, see the [examples](EXAMPLES.md)

The page comes from the owl itself. You open it in the browser of your phone, there is nothing to install.

<img src="guide/app.jpg" width="260" alt="The control page on a phone">

## How it works

![Four pictures: each light throws the wings at another height](pictures/one_light.jpg)<br>
*Calculated from the 3D files. Not photos.*

The body has narrow openings on both sides, and the LEDs sit in a row behind them. Every LED shines through all openings at once, so **one light is one position of the wings**. The lowest light throws them up, the highest one throws them flat. When the light runs along the row, the wings beat. Nothing in the owl moves.

## Build it

1. **Get the parts:** the [parts list](GUIDE.md#1-parts) has all numbers and prices (December 2026)
2. **Print:** [six files](3D_MODELS.md) on a bed of 256 x 256 mm, PLA or PETG
3. **Solder:** [ten wires](GUIDE.md#3-wires) between the board and the lights
4. **Load the software:** [open `filin.ino` in the Arduino IDE](GUIDE.md#4-put-the-software-on-the-board)
5. **Put it together** and [hang it up](GUIDE.md#3-hang-it-up)

You need a 3D printer, a soldering iron and an evening or two. The [full guide](GUIDE.md) shows every step.

![The parts of the owl, pulled apart](pictures/owl_in_parts.jpg)

| You want to | Go to |
|---|---|
| Build your own owl | [Guide, part 2](GUIDE.md#part-2-build-your-owl) |
| Connect a finished owl | [Guide, part 1](GUIDE.md#part-1-use-your-owl), or the [web page with pictures](https://questionabledevices.github.io) |
| Look at the parts and download them | [3D models](3D_MODELS.md) |
| Control the owl from a computer | [Examples](EXAMPLES.md) |
| Change the software | The light effects are in `effects.h`, the page is in `tools/web/` |
| Fix a problem | [When something does not work](GUIDE.md#6-when-something-does-not-work) |

## Good to know
- Read [Safety first](GUIDE.md#safety-first) before you leave the owl switched on.
- Everybody on your home Wi-Fi can control the owl. Do not put it on a public network.

## License
| What | License | In short |
|---|---|---|
| Software | [MIT](LICENSE) | Use it as you like, keep the name in it |
| 3D files, pictures and guide | [CC BY-SA 4.0](LICENSE-3D) | Print, change, share and sell it. Name Kre0L, and share changed versions under the same license. |

The names Filin and BQD and the logo may stay on the part as credit. Owls sold by others are not made, checked or supported by Kre0L. This is a test version: heat in the body has not been measured. If you sell it, its safety is your responsibility.

## Who made it
Idea, design decisions, building and testing: **Kre0L**. Two AI tools helped:
- **Claude** (Anthropic): software, control page, 3D parts, light calculation and this guide
- **Antigravity** (Google): pictures and first 3D shape of the owl

The software uses [Adafruit NeoPixel](https://github.com/adafruit/Adafruit_NeoPixel) (LGPL 3.0) and the [ESP32 Arduino core](https://github.com/espressif/arduino-esp32) (LGPL 2.1).
