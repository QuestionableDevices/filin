# Examples

[Back to the owl](README.md) · [How to connect it](GUIDE.md#part-1-use-your-owl)

The phone page talks to the owl with small web requests. Any computer on the same Wi-Fi can send them too. If `filin.local` does not open on your computer, use the owl's number from your router instead.

These examples were checked with the owl's software running on a PC.

## From the command line
On Windows write `curl.exe` instead of `curl`.

```sh
# start scene 2, Flight. The first scene is 0
curl -d "load=1" http://filin.local/api/scene

# brightness 30 %
curl -d "master=30" http://filin.local/api/set

# breathe slowly
curl -d "fx=4" -d "speed=20" http://filin.local/api/set

# wink
curl -d "a=wink" http://filin.local/api/do

# wings and eyes off
curl -d "on=0" http://filin.local/api/set

# what is it doing now?
curl http://filin.local/api/state
```

## From Python: one red wing, one blue wing

```python
import json, urllib.request

OWL = "http://filin.local"

def send(path, data):
    with urllib.request.urlopen(OWL + path, data.encode(), timeout=5) as r:
        return json.load(r)

left, right, eyes = "FF2800", "0A3CFF", "FFA000"
send("/api/set", "fx=0&colors=" + left * 7 + right * 7 + eyes * 2)
```

`colors` always holds 16 colors in one piece: 7 for the left wing, 7 for the right wing, 2 for the eyes. In each wing the first color belongs to the lowest light, which throws the wings up.

To keep it as scene 8, send one more line:

```python
send("/api/scene", "save=7&name=Two colors")
```

## All commands
| Send to | What | Values |
|---|---|---|
| `/api/set` | `on` | 1 on, 0 off |
| | `master` | brightness, 5 to 100 |
| | `fx` | 0 Steady, 1 Rainbow, 2 Flying, 3 Glide, 4 Breathe, 5 Embers, 6 Twinkle, 7 Aurora |
| | `speed`, `depth` | 0 to 100 |
| | `lb`, `rb`, `eb` | brightness of the left wing, right wing and eyes, 0 to 100 |
| | `blink`, `blinkSec` | blinking 1 or 0, and about how many seconds between blinks, 3 to 60 |
| | `show`, `showSec` | change scenes by itself 1 or 0, and after how many seconds, 5 to 600 |
| | `colors` | 16 colors, see above |
| `/api/scene` | `load` | 0 to 7 |
| | `save`, `name` | 0 to 7, and a name of up to 16 characters |
| `/api/do` | `a` | `blink`, `wink`, `flap`, `startle` |

Every command answers with the new state as JSON.

## Your own first scenes in the software
Open `filin.ino` and find `defaultScenes`. One line is one scene:

```cpp
//                    name          effect  speed  depth  wings up  wings flat  eyes
scenes[1] = makeLook("Fire wings", FX_FLYING, 60, 100, 0xFF2000, 0xFF9000, 0xFFA000);
```

A new owl starts with these scenes. On an owl that already has saved scenes, open the page and bring back the first scenes. This removes the scenes you saved.
