# Builds web_page.h from page.html, assets.json and icon.png. Run: python tools/web/build.py
# assets.json: the owl and the light of each LED row, calculated from the 3D model. icon.png: for the home screen.
import json, pathlib
here = pathlib.Path(__file__).parent; root = here.parent.parent
h = (here / 'page.html').read_text(encoding='utf-8'); a = json.loads((here / 'assets.json').read_text())
for key, val in (('@W@', a['w']), ('@H@', a['h']), ('@MAPS@', a['MAPS']), ('@OWL@', a['OWL']),
                 ('@BOX@', json.dumps(a['BOX'])), ('@EYES@', json.dumps(a['EYES']))):
    assert key in h, key
    h = h.replace(key, str(val))
assert ')PAGE"' not in h and h.isascii()
icon = (here / 'icon.png').read_bytes()
rows = ',\n'.join(','.join(str(b) for b in icon[i:i + 32]) for i in range(0, len(icon), 32))
(root / 'web_page.h').write_text('// filin - the control page and its icon, sent to the phone as they are. Made by tools/web/build.py: do not edit.\n'
                                 '#pragma once\n#include <Arduino.h>\n\n'
                                 'const char WEB_PAGE[] PROGMEM = R"PAGE(' + h.strip() + '\n)PAGE";\n\n'
                                 f'const uint8_t WEB_ICON[{len(icon)}] PROGMEM = {{\n{rows}\n}};\n', encoding='utf-8', newline='\n')
print('web_page.h', len(h), 'bytes')
