# Runs the PC tests on Windows, no WSL needed. Needs g++ (MinGW-w64) and Python 3.
#   python tools/test/windows/run.py          all parts of test_firmware.py at the same time
#   python tools/test/windows/run.py 2 4      only these parts
#   python tools/test/windows/run.py serve    no tests: the lamp's page at http://127.0.0.1:8099 (starts fresh)
# The tests themselves are ../test_firmware.py. This file only builds, gives every part its own folder
# and port, and hides three differences to Linux: where a program is found, how it is killed, the sockets.
import os, pathlib, re, subprocess, sys, shutil, time, threading
here = pathlib.Path(__file__).resolve().parent; test = here.parent; root = test.parent.parent
out = test / 'run' / 'win'; exes = [out / 'hostfilin.exe', out / 'hostfilin_mic.exe']; exe = exes[0]   # MIC 0 and MIC 1
def parts():
    head, *rest = re.split(r'^# ==== PART (?=\d)', (test / 'test_firmware.py').read_text(encoding='utf-8'), flags=re.M)
    return head, {r.split(':', 1)[0].strip(): '# ' + r for r in rest}
if len(sys.argv) > 2 and sys.argv[1] == '--part':          # one part, started by the lines below
    os.environ['FILIN_PORT'] = port = sys.argv[3]
    started = []
    class Popen(subprocess.Popen):
        def __init__(s, args, **k): super().__init__({'../hostfilin': [str(exes[0])], '../hostfilin_mic': [str(exes[1])]}.get(args[0], args), **k); started.append(s)
        def kill(s): super().kill(); s.wait()
    subprocess.Popen = Popen
    head, rest = parts()
    try: exec(compile(head.replace(':8099', ':' + port) + rest[sys.argv[2]], 'part ' + sys.argv[2], 'exec'), {'__name__': '__main__', 'ROOT': str(root)})
    finally: [s.kill() for s in started if s.poll() is None]     # a part that breaks leaves no lamp running
    sys.exit()
out.mkdir(parents=True, exist_ok=True)
b = [subprocess.Popen(['g++', '-std=gnu++17', '-w', f'-DMIC={mic}', '-DSIGPIPE=SIGBREAK', f'-I{here}', f'-I{test / "host"}', f'-I{root}',
                       str(test / 'host/main.cpp'), '-o', str(e), '-static', '-lws2_32', '-lwinmm']) for mic, e in enumerate(exes)]
if any([x.wait() for x in b]): sys.exit('the PC build failed')
if sys.argv[1:] == ['serve']:
    d = out / 'serve'; shutil.rmtree(d, ignore_errors=True); d.mkdir()
    print('http://127.0.0.1:8099  Ctrl+C stops it', flush=True)
    sys.exit(subprocess.run([str(exe)], cwd=d).returncode)
names = sys.argv[1:] or list(parts()[1]); jobs = []; bad = 0
for i, n in enumerate(names):
    d = out / ('part' + n); shutil.rmtree(d, ignore_errors=True); d.mkdir()
    jobs.append([n, subprocess.Popen([sys.executable, '-u', __file__, '--part', n, str(8101 + i)], cwd=d,
                                     stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)])
t0 = time.time()
def wait(j): j += [j[1].communicate()[0], time.time() - t0]
ws = [threading.Thread(target=wait, args=(j,)) for j in jobs]; [w.start() for w in ws]; [w.join() for w in ws]
for n, j, text, sec in jobs:
    t = text.splitlines(); good = sum(l.startswith('PASS') for l in t); rest = [l for l in t if not l.startswith('PASS')]
    bad += bool(rest or j.returncode or not good); print(f'part {n}: {good} passed in {sec:.0f} s' + (', the rest:' if rest else ''), *rest, sep='\n  ' if rest else ' ')
sys.exit(1 if bad else 0)
