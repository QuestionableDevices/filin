# Builds web_page.h from page.html, assets.json and icon.png. Run: python tools/web/build.py
# Parts between <!--MIC--> and <!--END-->, in the script /*MIC*/ and /*END*/, are for owls with a microphone: with MIC 0 in
# filin.ino the compiler leaves them out.
# assets.json: the owl and the light of each LED row, calculated from the 3D model. icon.png: for the home screen.
import json, pathlib, re
here = pathlib.Path(__file__).parent; root = here.parent.parent
h = (here / 'page.html').read_text(encoding='utf-8'); a = json.loads((here / 'assets.json').read_text())
for key, val in (('@W@', a['w']), ('@H@', a['h']), ('@MAPS@', a['MAPS']), ('@OWL@', a['OWL']),
                 ('@BOX@', json.dumps(a['BOX'])), ('@EYES@', json.dumps(a['EYES']))):
    assert key in h, key
    h = h.replace(key, str(val))
assert ')PAGE"' not in h and '\0' not in h and '<meta charset="utf-8">' in h[:200]     # the texts are UTF-8
parts = re.split(r'(?:<!--|/\*)(MIC|END)(?:-->|\*/)', h.strip() + '\n')     # text, MIC, text, END, text ...
assert parts[1::2] == ['MIC', 'END'] * (len(parts) // 4), 'MIC and END do not come in pairs'
page = ''.join(f'\n#if MIC\nR"PAGE({x})PAGE"\n#endif\n' if i % 2 else f'R"PAGE({x})PAGE"' for i, x in enumerate(parts[::2]))
icon = (here / 'icon.png').read_bytes()
rows = ',\n'.join(','.join(str(b) for b in icon[i:i + 32]) for i in range(0, len(icon), 32))
(root / 'web_page.h').write_text('// filin - the control page and its icon, sent to the phone as they are. Made by tools/web/build.py: do not edit.\n'
                                 '#pragma once\n#include <Arduino.h>\n\n'
                                 'const char WEB_PAGE[] PROGMEM = ' + page + ';\n\n'
                                 f'const uint8_t WEB_ICON[{len(icon)}] PROGMEM = {{\n{rows}\n}};\n', encoding='utf-8', newline='\n')
print('web_page.h', len(''.join(parts[::4]).encode()), 'bytes, with a microphone', len(''.join(parts[::2]).encode()))
