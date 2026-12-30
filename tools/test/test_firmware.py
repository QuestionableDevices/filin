# Runs the real firmware on a PC and tests it. In tools/test (Linux or WSL):
#   g++ -std=gnu++17 -w -Ihost -I../.. host/main.cpp -o hostfilin && python3 test_firmware.py
# On Windows without WSL: python tools/test/windows/run.py
# Then open http://127.0.0.1:8099 while ./hostfilin runs, to use the page without the lamp.
import subprocess,os,time,json,urllib.request as U,urllib.parse as P,struct,shutil,glob
B='http://127.0.0.1:8099'
def req(p,d=None,raw=False):
    r=U.Request(B+p,data=P.urlencode(d).encode() if d is not None else None)
    try: x=U.urlopen(r,timeout=5); b=x.read().decode(); 
    except U.HTTPError as e: return e.code,e.read().decode()
    return b if raw else json.loads(b)
def run(exe='../hostfilin'):
    os.makedirs('run',exist_ok=True); p=subprocess.Popen([exe],cwd='run',stdout=open('run/log','a'),stderr=subprocess.STDOUT); time.sleep(.7); return p
def run_mic(what):   # the firmware with MIC 1. What is on the pin of the mic stands in run/mic, see host/driver/i2s_std.h
    if os.name!='nt' and not globals().get('MIC_EXE'):
        globals()['MIC_EXE']=True; subprocess.run(['g++','-std=gnu++17','-w','-DMIC=1','-Ihost','-I../..','host/main.cpp','-o','hostfilin_mic'],check=True)
    os.makedirs('run',exist_ok=True); plays(what); return run('../hostfilin_mic')
def plays(what): open('run/mic','w').write(what)
def skew(ms):req('/__skew?ms=%d'%ms,raw=True); time.sleep(.05)
def px(): return req('/__px')
def press(n,pin=3):
    for _ in range(n):
        req(f'/__pin?p={pin}&v=0',raw=True);time.sleep(.06);req(f'/__pin?p={pin}&v=1',raw=True);time.sleep(.06)
    time.sleep(.45)
def ok(n,c,x=''): print('PASS' if c else 'FAIL',n,x if not c else '')
def saves(): return open('run/log').read().count('SAVE settings')
def soon(f):   # waits up to 3 s, a busy PC must not fail a test
    for _ in range(60):
        if f(): return True
        time.sleep(.05)
    return False
def moved(path):   # where an unknown address leads
    r=U.build_opener(type('N',(U.HTTPRedirectHandler,),{'redirect_request':lambda *a:None}))
    try: r.open(B+path); return 0
    except U.HTTPError as e: return e.code,e.headers['Location']
# home Wi-Fi: the networks around the lamp stand in run/air, see host/WiFi.h
def air(*nets): open('run/air','w').write(''.join('%s|%s|%d\n'%n for n in nets))
radio=lambda q='': req('/__radio'+q)
CASA,NEXT=('Casa','geheim123',-50),('Next door','xxxxxxxx',-80)
state=lambda: req('/api/state'); at=lambda: req('/api/home')['state']
def ends(want): return soon(lambda:at()!='trying') and at()==want
def on(name): return soon(lambda:radio()['on']==name)
def watch(sec):
    o=[]; t0=time.time()
    while time.time()-t0<sec: o.append(px())
    return o
def beats(seen):   # how often the wing comes down: light 7 gets bright and dark again
    n=0; up=True   # what is bright at first is the scene
    for v in seen:
        b=v['7'][18]
        if not up and b>100: up=True; n+=1
        if up and b<30: up=False
    return n
def red(v): return v['5'][0]>150 and v['5'][3]>150 and sum(v['5'][1:3]+v['5'][4:6]+v['6']+v['7'])==0
def signals(name,look):
    req('/api/set',look); time.sleep(.7); old=px()
    req('/api/home',{'ssid':'Casa','pass':'falsch123'}); bad=ends('pass'); time.sleep(.4); a=px(); time.sleep(2.2); b=px(); time.sleep(1.5); ok(name+': red eyes for about 3 s',bad and red(a) and red(b) and not red(px()),(a['5'],b['5'],px()['5']))
    req('/api/home',{'ssid':'Casa','pass':'geheim123'}); good=on('Casa'); seen=watch(3.1); time.sleep(.9); ok(name+': two slow wing beats',good and beats(seen)==2,beats(seen))
    if name!='lowest brightness': ok(name+': then as before',px()==old,(px(),old))

# ==== PART 1: buttons, page, saving, Wi-Fi name. Every part starts fresh and needs nothing from the others. ====
shutil.rmtree('run',ignore_errors=True); os.makedirs('run')
# old profile
o=bytes([255,0,0, 0,255,0, 150,100,200])+bytes([10,20,30]*7)+bytes([40,50,60]*7)+bytes([2,30,80,255])
assert len(o)==55; o+=b'\0'+struct.pack('<H',12000); s=sum(o)&0xffff; o+=struct.pack('<H',s); open('run/nvs_eeprom','wb').write(o)
p=run(); s=req('/api/state')
ok('old profile imported',s['colors'].startswith('28323C'*7+'0A141E'*7+'FF000000FF00') and s['fx']==2 and s['blinkSec']==12 and s['scenes'][7]['name']=='My colors',s)
p.kill(); shutil.rmtree('run'); os.makedirs('run'); p=run(); s=req('/api/state')
ok('fresh start, no power limit',s['scenes'][0]['name']=='Night owl' and s['on']==1 and s['defPass']==1 and s['limit']==0,s)
press(1); ok('1 press next',req('/api/state')['scene']==1)
press(1,9); ok('board button',req('/api/state')['scene']==2)
press(2,9); time.sleep(.2); a=px(); time.sleep(.3); ok('board button: 2 presses flap, same scene',a!=px() and req('/api/state')['scene']==2); time.sleep(2)
press(3,9); time.sleep(.6); ok('board button: 3 presses off and on',req('/api/state')['on']==0); press(3,9); ok('on again',req('/api/state')['on']==1)
m=req('/api/state')['master']; req('/__pin?p=9&v=0',raw=True);time.sleep(1.2);req('/__pin?p=9&v=1',raw=True);time.sleep(.5); ok('board button: hold changes the brightness',req('/api/state')['master']!=m)
press(3); time.sleep(.6); ok('3 presses off',req('/api/state')['on']==0 and sum(map(sum,px().values()))==0,px())
press(1); ok('press wakes same scene',req('/api/state')['on']==1 and req('/api/state')['scene']==2)
m=req('/api/state')['master']; req('/__pin?p=3&v=0',raw=True);time.sleep(1.2);req('/__pin?p=3&v=1',raw=True);time.sleep(.5);s=req('/api/state')
ok('hold changes brightness only',s['master']!=m and s['scene']==2,(m,s['master']))
req('/api/set',{'colors':'FFFFFF'*16,'fx':0,'lb':100,'rb':100,'eb':100,'master':100,'blink':0,'limit':1000});time.sleep(.8)
v=px(); ma=(sum(v['6'])+sum(v['7']))*2*20/255+sum(v['5'])*20/255; ok('current limit',900<ma<=1000,ma)
req('/api/set',{'limit':0});time.sleep(.2); ok('no limit full white',min(px()['7'])==255)
for bad in ({'colors':'12'},{'colors':'ZZ'*48}): ok('bad colors refused',req('/api/set',bad)[0]==400)
req('/api/set',{'master':99999,'speed':-5,'fx':77,'eb':'abc'}); s=req('/api/state'); ok('no remotes any more',req('/api/do',{'a':'pair'})[0]==400 and 'remotes' not in s); ok('ranges held',s['master']==100 and s['speed']==0 and s['fx']==7 and s['eb']==100)
ok('long name refused',req('/api/scene',{'save':1,'name':'x'*30})[0]==400)
s=req('/api/scene',{'save':5,'name':'a"b\\c'}); ok('odd name survives',s['scenes'][5]['name']=='a"b\\c')
req('/api/test',{'wing':1,'pair':2},raw=True); time.sleep(.1); v=px(); ok('LED test',v['6'][6:9]==[90]*3 and sum(v['6'])==270 and sum(v['7'])==0)
req('/api/test',{'off':1},raw=True) if 0 else U.urlopen(U.Request(B+'/api/test',data=b'off=1')).read()
req('/api/set',{'show':1,'showSec':5}); a=req('/api/state')['scene']; skew(5100); time.sleep(.2); ok('auto change',req('/api/state')['scene']==(a+1)%8); req('/api/set',{'show':0})
ok('captive redirect',moved('/hotspot-detect.html')==(302,'http://4.3.2.1/'))
before=req('/api/state'); skew(3500); time.sleep(.2); p.kill(); p=run(); s=req('/api/state')
ok('survives power cut',all(s[k]==before[k] for k in('scene','master','colors','fx','limit')),(s,before))
p.kill(); t=open('run/log').read(); ok('no memory errors in part 1','runtime error' not in t and 'Sanitizer' not in t,t[-1500:])

# ==== PART 8: own Wi-Fi name, power switch, sides, 8 presses, clock wrap. ====
shutil.rmtree('run',ignore_errors=True); os.makedirs('run'); p=run()
skew(3500); time.sleep(.2)
ok('short password refused',req('/api/wifi',{'ssid':'owl','pass':'123'})[0]==400)
U.urlopen(U.Request(B+'/api/wifi',data=b'ssid=owl%26co&pass=pa%3Bss%22word1')).read(); time.sleep(1.4); ok('restarts',p.poll()==0); p=run()
w=req('/api/wifi'); ok('new wifi kept',w=={'ssid':'owl&co','pass':'pa;ss"word1'},w)
p.kill(); p=run(); a=req('/api/state')['scene']; time.sleep(.5); p.kill(); p=run(); b=req('/api/state')['scene']; p.kill(); p=run(); c=req('/api/state')['scene']; ok('quick off/on: next scene each time',b==(a+1)%8 and c==(a+2)%8,(a,b,c))
time.sleep(3.3); p.kill(); p=run(); ok('normal power-on keeps scene',req('/api/state')['scene']==c); time.sleep(3.2)
req('/api/set',{'layout':3}); req('/api/test',{'wing':0,'pair':0},raw=True); time.sleep(.1); v=px(); ok('swap sides and direction',v['6'][18:21]==[90]*3 and sum(v['7'])==0,v); req('/api/set',{'layout':0}); req('/api/test',{'off':1},raw=True)
press(8,9); time.sleep(.8); ok('8 presses on the board button restart',p.poll()==0); p=run(); ok('wifi reset',req('/api/wifi')['ssid']=='filin')
skew(4294967295-20000-5000); time.sleep(.1)
for _ in range(3): skew(12000); time.sleep(.3)
press(1); ok('works past 49-day clock wrap',req('/api/state')['on']==1 and sum(map(sum,px().values()))>0)
p.kill(); t=open('run/log').read() if os.path.exists('run/log') else ''; ok('no memory errors in part 8','runtime error' not in t and 'Sanitizer' not in t,t[-1500:])

# ==== PART 2: one test per fixed fault. ====
shutil.rmtree('run',ignore_errors=True); os.makedirs('run'); p=run()
# fault 4: the auto show must not write the flash at every scene change
req('/api/scene',{'load':2}); req('/api/set',{'show':1,'showSec':5}); skew(3500); time.sleep(.1); n=saves(); r0=req('/api/state')['rev']
for _ in range(4): skew(2000); time.sleep(.1); skew(3100); time.sleep(.1)   # 2 s to the change, then 3 s in which a save would come
s=req('/api/state'); ok('auto show changes scenes without saving',s['scene']==6 and s['rev']==r0+4 and saves()==n,(s['scene'],s['rev']-r0,saves()-n))
p.kill(); p=run(); s=req('/api/state'); ok('power cut in the auto show: back to the scene picked by hand',s['scene']==2 and s['show']==1,s['scene'])
req('/api/set',{'show':0}); req('/api/scene',{'load':4}); n=saves(); skew(3500); ok('scene picked by hand is saved',soon(lambda:saves()==n+1),saves()-n)
# saving waits for 3 calm seconds, also when dirtyAt lies 1 ms ahead (it is made odd, because 0 means all saved)
time.sleep(.1); n=saves()
for i in range(60): req('/api/set',{'master':40+i%2})
ok('no flash writes while a slider moves',saves()==n,saves()-n)
# fault 3: the flap must start, start again and end without a jump. At full speed a flap moves a light by up to about half in one frame
req('/api/scene',{'load':7}); req('/api/set',{'master':100,'lb':100,'rb':100,'blink':0}); time.sleep(.8); full=px()['7']
def part(v,i): return v[i*3+1]/full[i*3+1]
for _ in range(3):   # a busy PC drops frames, which looks like a jump: a real one is there every time
    seen=[]; t0=time.time(); again=False
    while time.time()-t0<3:
        if not again and time.time()-t0>.35: again=True; req('/api/do',{'a':'flap'})
        if not seen: req('/api/do',{'a':'flap'})
        seen.append((time.time(),px()['7']))
    jumps=[abs(part(b,i)-part(a,i)) for (ta,a),(tb,b) in zip(seen,seen[1:]) for i in range(7) if tb-ta<.025]
    if max(jumps)<.75: break
ok('flap has no jumps',len(jumps)>1000 and max(jumps)<.75,(len(jumps),max(jumps)))
ok('flap still swings the wing',min(part(v,6) for _,v in seen)<.05 and min(part(v,0) for _,v in seen)<.05)
ok('scene is back after the flap',max(abs(a-b) for a,b in zip(seen[-1][1],full))<=1)   # 1: dithering
# fault 2: the lowest brightness must still give light, in the scenes as they are delivered. A side set to 0 stays dark
dark=[]
for i in (0,2,3,4,5,6,7):
    req('/api/scene',{'load':i}); req('/api/set',{'master':5,'blink':0}); time.sleep(.7); v=px()
    if not(sum(v['5'][:3]) and sum(v['5'][3:]) and sum(v['6']) and sum(v['7'])): dark.append(i)
ok('lowest brightness still gives light',not dark,dark)
v=px(); ok('steady scene: every light is on at the lowest brightness',all(sum(v[w][i*3:i*3+3]) for w in '67' for i in range(7)),v)
req('/api/set',{'master':100,'lb':0,'eb':0}); time.sleep(.2); v=px(); ok('0 still means dark for wings and eyes',sum(v['7'])==0 and sum(v['5'])==0 and sum(v['6'])>0,v)
p.kill(); t=open('run/log').read(); ok('no memory errors in part 2','runtime error' not in t and 'Sanitizer' not in t,t[-1500:])

# ==== PART 3: fault 1, dim light. ====
shutil.rmtree('run',ignore_errors=True); os.makedirs('run'); p=run()
# all light math keeps the part below one step, down to the output. At master 20 few steps are left
fine=lambda: req('/__fine')
req('/api/scene',{'load':7}); req('/api/set',{'master':20,'lb':80,'rb':80,'eb':80,'blink':0}); time.sleep(.8); s=req('/api/state')
col=[int(s['colors'][i:i+2],16) for i in range(0,96,2)]; f=fine(); G=[1.61,1.34,1.12,1,1.07,1.27,1.58]; want=[c*.64*(.02+.98*.04)*(G[i//3%7] if i<42 else 1) for i,c in enumerate(col)]
ok('dim light is exact before rounding, with the factor of each wing light',max(abs(a-b) for a,b in zip(f,want))<.001,(f,want))
v=px(); out=v['7']+v['6']+v['5']; ok('output is the rounded fine value',all(abs(a-b)<=1 for a,b in zip(out,f)),(out,f))
def climb(i):   # how many levels light i of the left wing takes in 1 s, output and fine
    a=set(); b=set(); t0=time.time()
    while time.time()-t0<1: a.add(px()['7'][i]); b.add(round(fine()[i],3))
    return len(a),len(b)
req('/api/scene',{'load':0}); req('/api/set',{'master':20,'blink':0}); time.sleep(.8); n=climb(2); ok('slow effect keeps its in-between steps',n[1]>25 and n[1]>2*n[0],n)
req('/api/scene',{'load':7}); time.sleep(.1); a=fine(); time.sleep(.1); b=fine(); ok('scene fade is fine too',any(x%1 for x in a) and a!=b)
# dithering: over time the output is the fine value, not the rounded one
req('/api/scene',{'load':7}); req('/api/set',{'master':20,'blink':0}); time.sleep(1.2); s=req('/api/state')
ok('dithering runs, sends between the frames',s['dither']==1 and s['sendHz']>=100,(s['dither'],s['sendUs'],s['sendHz']))
req('/__avg'); lo=[999]*48; hi=[0]*48; t0=time.time()
while time.time()-t0<3:
    v=px(); v=v['7']+v['6']+v['5']; lo=[min(a,b) for a,b in zip(lo,v)]; hi=[max(a,b) for a,b in zip(hi,v)]
a=req('/__avg'); f=fine(); e=max(abs(x-y) for x,y in zip(a,f)); ok('average light is exact to a quarter step',e<.2,(e,a,f))
ok('dithering moves by one step at most',max(b-a for a,b in zip(lo,hi))==1)
req('/api/set',{'on':0}); time.sleep(.8); req('/__avg'); time.sleep(.3); ok('off is fully dark',max(req('/__avg'))==0)
p.kill(); t=open('run/log').read(); ok('no memory errors in part 3','runtime error' not in t and 'Sanitizer' not in t,t[-1500:])

# ==== PART 4: home Wi-Fi: saving, looking for networks. ====
ino=open('../../filin.ino' if os.path.exists('../../filin.ino') else ROOT+'/filin.ino',encoding='utf-8').read()
default=lambda k: ino.split('#define DEFAULT_%s'%k)[1].split('"')[1]
ok('starting name and password are the ones in the printed QR code','WIFI:T:WPA;S:%s;P:%s;;'%(default('SSID'),default('PASS'))=='WIFI:T:WPA;S:filin;P:filinlight;;')
shutil.rmtree('run',ignore_errors=True); os.makedirs('run')
def saved(name,pw): open('run/nvs_home','wb').write(name.encode().ljust(33,b'\0')+pw.encode().ljust(65,b'\0'))
p=run(); s=req('/api/state'); ok('new lamp: no home Wi-Fi, page will ask',s['homeSsid']=='' and s['ownOk']==0,s)
p.kill(); saved('Casa','geheim123'); p=run(); s=req('/api/state'); ok('home Wi-Fi is loaded',s['homeSsid']=='Casa')
press(8); time.sleep(.8); p.wait(); p=run(); s=req('/api/state'); ok('8 presses forget the home Wi-Fi',s['homeSsid']=='' and not os.path.exists('run/nvs_home'),s)
air(NEXT,CASA,('Casa','geheim123',-70),('',"x",-20),('filin','filinlight',-30),('Caf\\"e','',-60)); t0=time.time(); r=req('/api/scan'); quick=time.time()-t0; ok('scan answers at once',r=={'busy':1} and quick<.3,(r,quick))
got=[]; ok('scan ends',soon(lambda:got.append(req('/api/scan')) or 'list' in got[-1]))
ok('list: strongest first, no doubles, no hidden ones, not the owl itself',got[-1]=={'list':[{'s':'Casa','r':-50,'l':1},{'s':'Caf\\"e','r':-60,'l':0},{'s':'Next door','r':-80,'l':1}]},got[-1])
ok('the next question looks again',req('/api/scan')=={'busy':1})
air(); soon(lambda:'list' in req('/api/scan')); skew(5000); got=[]; soon(lambda:got.append(req('/api/scan')) or 'list' in got[-1]); ok('nothing in the air: empty list',got[-1]=={'list':[]},got[-1])
p.kill(); t=open('run/log').read(); ok('the radio never made the light wait','BLOCKED' not in t,t[-500:])

# ==== PART 5: joining the home Wi-Fi, and losing it. ====
shutil.rmtree('run',ignore_errors=True); os.makedirs('run')
air(CASA,NEXT); p=run(); s=state(); ok('new lamp: own Wi-Fi on, page will ask',radio()['ap']==1 and radio()['dns']==1 and (s['home'],s['ownOk'],s['ip'])==(0,0,'4.3.2.1') and at()=='none',s)
ok('Wi-Fi sleep is off',radio()['sleep']==0)
r=req('/api/home',{'ssid':'Casa','pass':'falsch123'}); ok('a try starts at once',r=={'state':'trying'},r)
ok('wrong password: the page hears it',ends('pass')); ok('wrong password: not saved, own Wi-Fi still on',radio()['ap']==1 and not os.path.exists('run/nvs_home') and state()['homeSsid']=='')
time.sleep(1.5); ok('wrong password: the radio stops trying',radio()['busy']==0)
req('/api/home',{'ssid':'Nowhere','pass':'geheim123'}); time.sleep(1); ok('unknown network: still trying after a second',at()=='trying'); skew(18000); ok('unknown network: gives up before the page does',ends('none') and radio()['ap']==1)
ok('bad names and passwords refused',[req('/api/home',d)[0] for d in ({'ssid':'','pass':'geheim123'},{'ssid':'x'*33,'pass':'geheim123'},{'ssid':'Casa','pass':'kurz'})]==[400]*3)
req('/api/home',{'ssid':'Casa','pass':'geheim123'}); ok('second try works',ends('ok')); s=state(); ok('page gets the address',(s['home'],s['homeSsid'],s['ip'])==(1,'Casa','192.168.1.50') and req('/api/home')=={'state':'ok','ip':'192.168.1.50','host':'filin'},s)
ok('own Wi-Fi stays for the page, then goes',radio()['ap']==1); skew(56000); time.sleep(.2); ok('still there after 58 s',radio()['ap']==1); skew(4000); ok('off after 60 s',soon(lambda:radio()['ap']==0 and radio()['dns']==0) and radio()['on']=='Casa')
p.kill(); p=run(); ok('survives a power cut, own Wi-Fi stays off',on('Casa') and radio()['ap']==0 and state()['home']==1)
radio('?drop=2'); time.sleep(.1); ok('a short loss mends itself',on('Casa') and state()['home']==1 and radio()['ap']==0)
# router off and on again, a phone on the own Wi-Fi in between
air(NEXT); time.sleep(.2); ok('home gone: seen at once',state()['home']==0 and radio()['ap']==0); skew(118000); time.sleep(.2); ok('own Wi-Fi not yet on after 118 s',radio()['ap']==0)
skew(2500); ok('own Wi-Fi on after 2 minutes, page will ask',soon(lambda:radio()['ap']==1 and radio()['dns']==1) and state()['ownOk']==0 and state()['homeSsid']=='Casa')
s=req('/api/home',{'own':1}); ok('own Wi-Fi for now: not asked again',s['ownOk']==1 and not os.path.exists('run/nvs_ownonly'))
air(CASA); radio('?phones=1'); skew(121000); time.sleep(1.5); ok('no looking for home while a phone is on the own Wi-Fi',radio()['on']=='' and radio()['busy']==0)
radio('?phones=0'); skew(5000); ok('router back, phone gone: home again',on('Casa')); skew(61000); ok('and the own Wi-Fi goes',soon(lambda:radio()['ap']==0))
# power-on without the router
air(); p.kill(); p=run(); skew(27000); time.sleep(.2); ok('start without home: own Wi-Fi not yet on after 28 s',radio()['ap']==0); skew(3000); ok('start without home: own Wi-Fi on after 30 s',soon(lambda:radio()['ap']==1))
skew(121000); time.sleep(.3); ok('looks for home again after 2 minutes',radio()['busy']==1); skew(20500); time.sleep(.3); ok('and stops after 20 s',radio()['busy']==0); air(CASA); skew(121000); ok('finds it the next time',on('Casa'))
p.kill(); t=open('run/log').read(); ok('the radio never made the light wait, no memory errors','BLOCKED' not in t and 'runtime error' not in t,t[-500:])

# ==== PART 6: another home Wi-Fi, and back to the own one. ====
shutil.rmtree('run',ignore_errors=True); os.makedirs('run'); air(CASA,NEXT); p=run()
r0=state()['rev']; req('/api/home',{'ssid':'Casa','pass':'geheim123'}); ok('joined',ends('ok')); ok('open pages notice it',state()['rev']>r0)
req('/api/home',{'ssid':'Next door','pass':'nonsense1'}); ok('other Wi-Fi, wrong password: told so',ends('pass')); ok('and back on the old one, still saved',on('Casa') and at()=='pass' and state()['homeSsid']=='Casa')
req('/api/home',{'ssid':'Casa','pass':'nonsense1'}); ok('same Wi-Fi, wrong password: the old link does not count',ends('pass')); ok('and home again with the saved one',on('Casa'))
req('/api/home',{'ssid':'Next door','pass':'xxxxxxxx'}); ok('other Wi-Fi: moved',ends('ok') and radio()['on']=='Next door' and state()['homeSsid']=='Next door')
air(('Cafe','',-40)); req('/api/home',{'ssid':'Cafe','pass':''}); ok('open Wi-Fi works',ends('ok'))
press(8); time.sleep(.8); p.wait(); p=run(); s=state(); ok('8 presses: own Wi-Fi, page will ask',radio()['ap']==1 and (s['home'],s['homeSsid'],s['ownOk'])==(0,'',0),s)
req('/api/home',{'own':1}); p.kill(); p=run(); ok('own Wi-Fi chosen: kept after a power cut',state()['ownOk']==1 and radio()['ap']==1)
air(CASA); req('/api/home',{'ssid':'Casa','pass':'geheim123'}); ok('later still to the home Wi-Fi',ends('ok')); p.kill(); p=run(); ok('and that is kept too',on('Casa'))
p.kill(); t=open('run/log').read(); ok('the radio never made the light wait, no memory errors','BLOCKED' not in t and 'runtime error' not in t,t[-500:])

# ==== PART 7: what the lamp says by itself: wing beats and red eyes. ====
shutil.rmtree('run',ignore_errors=True); os.makedirs('run'); air(CASA); p=run()
signals('lights off',{'on':0})
req('/api/set',{'on':0}); skew(3500); time.sleep(.2); p.kill(); p=run(); joined=on('Casa'); seen=watch(1.5); ok('no wing beats after a normal power-on',joined and max(max(v['7']) for v in seen)==0)
p.kill(); t=open('run/log').read(); ok('no memory errors in part 7','runtime error' not in t,t[-500:])

# ==== PART 9: the same signals at the lowest brightness. ====
shutil.rmtree('run',ignore_errors=True); os.makedirs('run'); air(CASA); p=run()
signals('lowest brightness',{'on':1,'master':5})
p.kill(); t=open('run/log').read(); ok('no memory errors in part 9','runtime error' not in t,t[-500:])

# ==== PART 10: the same signals in a bright white scene. ====
shutil.rmtree('run',ignore_errors=True); os.makedirs('run'); air(CASA); p=run()
signals('all white and bright',{'on':1,'master':100,'lb':100,'rb':100,'eb':100,'fx':0,'blink':0,'colors':'FFFFFF'*16})
p.kill(); t=open('run/log').read(); ok('no memory errors in part 10','runtime error' not in t,t[-500:])

# ==== PART 11: the name filin.local on both Wi-Fis, and at home: no password for everybody, redirects. ====
shutil.rmtree('run',ignore_errors=True); os.makedirs('run'); air(CASA); p=run()
named=lambda host,where: soon(lambda:(lambda r:(r['mdns'],r['named'],r['starts']))(radio())==(host,where,1) and state()['host']==host)   # the name, where it answers, and started only once
ok('filin.local on the own Wi-Fi',named('filin','own'),radio()); ok('there 4.3.2.1 stays: every name leads to it, unknown addresses too',radio()['dns']==1 and state()['ip']=='4.3.2.1' and moved('/generate_204')==(302,'http://4.3.2.1/'))
req('/api/home',{'ssid':'Casa','pass':'falsch123'}); ok('a wrong password: the name stays on the own Wi-Fi',ends('pass') and named('filin','own'),radio()); req('/api/home',{'ssid':'Casa','pass':'geheim123'}); ok('named filin',ends('ok') and radio()['mdns']=='filin' and req('/api/home')['host']=='filin')
ok('just joined: the name on both, still filin',named('filin','own+home'),radio()); skew(61000); ok('a minute later: only at home',named('filin','home'),radio())
w=req('/api/wifi'); ok('at home the own password is not given out',w=={'ssid':'filin'} and 'filinlight' not in req('/api/state',raw=True)+req('/api/home',raw=True),w)
ok('at home unknown addresses lead to /',moved('/hotspot-detect.html')==(302,'/'),moved('/x'))
air(); time.sleep(.2); ok('back on the own Wi-Fi both are as before',moved('/x')==(302,'http://4.3.2.1/') and req('/api/wifi')['pass']=='filinlight')
skew(121000); ok('home Wi-Fi lost: the name on the own Wi-Fi again',named('filin','own'),radio())
air(CASA); skew(121000); ok('home again: still filin',on('Casa') and named('filin','own+home'),radio())
p.kill(); air(); p=run(); time.sleep(.6); a=radio(); skew(31000); ok('start without the home Wi-Fi: the name comes with the own one',a['starts']==0 and named('filin','own'),(a,radio()))
p.kill(); os.remove('run/nvs_home'); air(CASA,('mdns','filin',0)); p=run(); a=named('filin','own'); req('/api/home',{'ssid':'Casa','pass':'geheim123'}); ok('a second owl: filin on its own Wi-Fi, filin-2 at home, and the page is told so',a and ends('ok') and req('/api/home')['host']=='filin-2' and named('filin-2','own+home'),radio())
p.kill(); p=run(); ok('a second owl is filin-2',soon(lambda:state()['host']=='filin-2') and soon(lambda:at()=='ok') and req('/api/home')['host']=='filin-2',state()['host'])
p.kill(); t=open('run/log').read(); ok('no memory errors in part 11','runtime error' not in t,t[-500:])

# ==== PART 12: the page: same math as effects.h, web_page.h is up to date, icon. ====
H=os.path.dirname(os.path.abspath(__file__)) if '__file__' in globals() else ROOT+'/tools/test'; W=H+'/../web/'
shutil.rmtree('run',ignore_errors=True); os.makedirs('run')
fill=lambda s: s.replace('\r','')
import re
MIC_PART=r'(?s)(?:<!--|/\*)MIC(?:-->|\*/)(.*?)(?:<!--|/\*)END(?:-->|\*/)'   # what only an owl with a microphone gets
both=open(W+'page.html',encoding='utf-8',newline='').read(); pages=[re.sub(MIC_PART,'',both),re.sub(MIC_PART,r'\1',both)]
for m in (0,1):
    open(f'run/page{m}.html','w',encoding='utf-8',newline='').write(pages[m])
    b=subprocess.run(['g++','-std=gnu++17','-w',f'-DMIC={m}',H+'/host/math.cpp','-o',f'hostmath{m}.exe','-static'],capture_output=True,text=True); ok('math program builds',b.returncode==0,b.stderr[-400:]); open(f'run/math{m}.txt','w').write(subprocess.run([os.path.abspath(f'hostmath{m}.exe')],capture_output=True,text=True).stdout)
    j=subprocess.run(['node',H+'/host/math.js',f'run/page{m}.html',f'run/math{m}.txt'],capture_output=True,text=True); d=(j.stdout.split() or ['99'])[0]
    ok(f'page, MIC {m}: effects as in effects.h, at most half a step of 255 apart',float(d)<.5 and int(j.stdout.split()[1])>(42000,52000)[m],(j.stdout,j.stderr[-400:]))
built=fill(open(H+'/../../web_page.h',encoding='utf-8',newline='').read())
for m in (0,1):   # as the compiler sees it
    b=re.sub(r'(?s)\n#if MIC\nR"PAGE\((.*?)\)PAGE"\n#endif\n',lambda x:'R"PAGE('+x[1]+')PAGE"' if m else '',built).replace(')PAGE"R"PAGE(','')
    want=re.split('@(?:W|H|MAPS|OWL|BOX|EYES)@',fill(pages[m]).strip()); ok(f'web_page.h was built from this page.html, MIC {m}',len(want)==7 and all(x in b for x in want))
p=run(); r=U.urlopen(B+'/icon.png'); i=r.read(); ok('icon is served',i==open(W+'icon.png','rb').read() and r.headers['Content-Type']=='image/png')
h=req('/',raw=True); ok('power limit: the choices and the text',all(x in h for x in ('<option value="2000">','<option value="0">No limit','Only for weak USB adapters. If the owl flickers or restarts, choose a lower limit.'))); ok('page is served whole',h.startswith('<!DOCTYPE html>') and h.rstrip().endswith('</html>') and '@' not in ''.join(re.findall('=@[A-Z]+@',h)))
w=subprocess.run(['node',H+'/host/wall.js',W+'page.html'],capture_output=True,text=True); ok('preview: faint light keeps its color',float((w.stdout.split() or ['99'])[0])<8,(w.stdout,w.stderr[-400:]))
w=subprocess.run(['node',H+'/host/words.js','run/page0.html',W+'../../filin.ino'],capture_output=True,text=True,encoding='utf-8'); ok('languages: all keys, fixed names, language of the phone, note with the button to English',w.stdout.startswith('ok en ru zh '),(w.stdout,w.stderr[-600:]))
ok('sideways: preview and controls side by side','@media(max-height:500px) and (min-width:640px){.wrap{max-width:none;display:grid' in h)
ok('tab title Filin; after joining: wait for the phone; the back has a text, no code',all(x in h for x in ('<title>Filin</title>','</b> and wait until it is connected"','</b> и подождите, пока он подключится"','</b>，并等到连接成功"','the text on the back of the lamp is no longer right','надпись на спине филина станет неверной','背面印的文字就不对了')) and not re.search('own2:"[^"]*(?:QR|二维码)',h) and 'code on the back' not in h)
css=h[h.index('<style>'):h.index('</style>')].rstrip().split('\n'); ok('PC: owl left, controls right, tabs on top; the last rules, so nothing before them wins',css[-2].startswith('@media(min-width:900px) and (min-height:501px){') and '.wrap{max-width:1380px;display:grid;grid-template-columns:minmax(0,1fr) 456px' in css[-2] and 'nav{top:20px;bottom:auto' in css[-2] and css[-1].startswith('@media(min-width:900px) and (min-height:501px) and (hover:hover){#addTip,#addBtn{display:none}'),css[-2:])
ok('the page says who has the button, and that BOOT is behind a hole',all(x in h for x in ('Only if your owl has the extra button on pin 3. The BOOT button, through its hole in the back panel, does the same.','Кнопка BOOT, через её отверстие в задней панели, делает','BOOT 按钮（通过背板上的小孔按）')) and not re.search('button behind the back|BOOT за задней|背板后面的 BOOT',both))
ok('first screen: two ways, both as big buttons, the own Wi-Fi with its real name',h.count('<button class="way" id="way')==2 and all(x in h for x in ('Over your home Wi-Fi','Directly, without access to your home network','Через домашний Wi-Fi','way2:"Напрямую, без доступа в домашнюю сеть"','tr("way2p",esc(st.ownSsid))','{sheet(true);ways()}')) and 'useOwn' not in both)
ok('Settings: which way is active, and from home to direct after a question',all(x in h for x in ('tr(st.home?"way1":"way2")','You use the owl directly, over its own Wi-Fi <b>{1}</b>.','Вы управляете филином напрямую, через его Wi-Fi <b>{1}</b>.','>Use it directly, without access to the home network<','useDir:"Напрямую, без доступа в домашнюю сеть"','The owl leaves your home Wi-Fi and forgets its password.','Филин выйдет из домашней сети и забудет её пароль.','<div id="ownAsk" style="margin-top:12px" hidden>','{own:2}')) and h.count('{own:2}')==1)
ok('nothing on the page comes from the internet or goes there',set(re.findall(r'(?:https?:)?//[\w.-]+\.\w+',re.sub(r'(?m)(?:^|\s)//.*$','',both)))<={'http://filin.local'},re.findall(r'https?://[^"\' ]+',both))
ok('icon: in the head and in the home screen tip',h.count('href="/icon.png"')==2 and h.count('src="/icon.png"')==1 and 'data:image/png' not in h)
ok('older phones and heat: no color-mix, nothing see-through with blur','color-mix' not in both and 'backdrop-filter' not in both)
ok('stage: black like the picture, above the shadow, soft edges',re.search(r'\n\.stage\{[^}]*z-index:3;[^}]*background:#000[;}]',h) and re.search(r'\nbody::after\{[^}]*z-index:2\}',h) and re.search(r'\ncanvas\.owl\{[^}]*-webkit-mask-image:[^}]*;mask-image:',h))
ok('single lights: closed at the start, with color bars','<details id="single"><summary' in h and '#pair button i{' in h)
ok('no light of the old kind on the page, no owl that is not there',not re.search('FAKE|Landing|Hunting',both))
ok('tab bar is solid',re.search(r'\nnav\{[^}]*background:#[0-9a-f]{6};',h))
ok('single lights: 4 in a row','#pair{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));' in h)
ok('Color brightness, not Strength','>Color brightness <' in h and 'Strength' not in h)
w=subprocess.run(['node',H+'/host/words.js','run/page1.html',W+'../../filin.ino'],capture_output=True,text=True,encoding='utf-8'); ok('languages, with a microphone',w.stdout.startswith('ok en ru zh '),(w.stdout,w.stderr[-600:]))
ok('MIC 0: nothing about a microphone on the page',not re.search(r'(?i)\bmic|microphone|микрофон|麦克|music|"Beat"',h) and len(h)>50000,re.findall(r'(?i).{20}(?:\bmic|music).{20}',h))
p.kill()

# ==== PART 18: light movements: no jumps, at most 3 flashes a second, equal wing light, current limit, the moves. ====
H=os.path.dirname(os.path.abspath(__file__)) if '__file__' in globals() else ROOT+'/tools/test'
b=subprocess.run(['g++','-std=gnu++17','-O2','-w','-pthread',H+'/host/motion.cpp','-o','hostmotion.exe','-static'],capture_output=True,text=True); ok('motion program builds',b.returncode==0,b.stderr[-400:])
b=subprocess.run([os.path.abspath('hostmotion.exe')],capture_output=True,text=True); t=b.stdout.strip().split('\n')
for l in t: ok('motion: '+' '.join(l.split()),l.endswith(' ok'))
ok('motion: every movement was measured',b.returncode==0 and len(t)==10,b.stdout)
shutil.rmtree('run',ignore_errors=True); os.makedirs('run'); p=run(); fine=lambda: req('/__fine'); G=[1.61,1.34,1.12,1,1.07,1.27,1.58]
WHITE={'colors':'FFFFFF'*16,'fx':0,'lb':80,'rb':80,'eb':80,'master':80,'blink':0,'limit':0,'depth':100}; req('/api/set',WHITE); time.sleep(.8); f=fine(); k=.64*(.02+.98*.64)
ok('sliders at 80: every light has its factor',all(abs(f[i*3]-255*k*G[i%7])<.01 for i in range(14)) and abs(f[42]-255*k)<.01,f)
req('/api/set',{'colors':'FF8000'*16,'lb':100,'rb':100,'master':100}); time.sleep(.2); f=fine(); ok('sliders at 100: a light stops at 255 and keeps its color, no other light is pulled down',all(abs(f[i*3]-255)<.01 and abs(f[i*3+1]-128)<.01 for i in range(14)),f)
def flown(limit):
    req('/api/set',{**WHITE,'fx':2,'lb':100,'rb':100,'eb':100,'master':100,'limit':limit}); time.sleep(.7); o=[]
    for _ in range(300): f=fine(); o.append((sum(f[:42])*2+sum(f[42:]))*20/255); time.sleep(.004)
    return max(o)
a=flown(0); b=flown(400); ok('Flight: the current limit counts the factors and the boost',a>550 and 300<b<=400,(a,b))
req('/api/set',{'limit':0}); req('/api/test',{'wing':0,'pair':0},raw=True); time.sleep(.1); v=px(); ok('LED check without the factors',v['7'][:3]==[90]*3 and sum(v['7'])==270 and sum(v['5']+v['6'])==0,v); U.urlopen(U.Request(B+'/api/test',data=b'off=1')).read()
# the eyes take part: they change a little and never go dark
req('/api/set',{**WHITE,'fx':2}); time.sleep(.8); e=[]; t0=time.time()
while time.time()-t0<3: e.append(fine()[42])
ok('Flight: the eyes live',min(e)>.75*255*k and max(e)>1.1*min(e),(min(e),max(e)))
# Startle: comes in 95 ms, again and again, no jump, and the scene is back. Steady scene, so all that moves is the move
req('/api/set',WHITE); time.sleep(.7); full=fine()
for _ in range(3):   # a busy PC drops frames, which looks like a jump: a real one is there every time
    seen=[]; asked=[0,.3,.85,.95]; t0=time.time()
    while time.time()-t0<3:
        if asked and time.time()-t0>=asked[0]: asked.pop(0); req('/api/do',{'a':'startle'})
        seen.append((time.time(),fine()))
    jumps=[max(abs(x-y) for x,y in zip(a,b)) for (ta,a),(tb,b) in zip(seen,seen[1:]) if tb-ta<.025]
    if max(jumps)<110: break
ok('Startle, also asked again: no jumps',len(jumps)>500 and max(jumps)<110,(len(jumps),max(jumps)))   # 95 ms are 6 frames
ok('Startle: wings go up, eyes wide open, a blink',max(f[18] for _,f in seen)>=full[18] and min(f[18] for _,f in seen)<.05*full[18] and max(f[42] for _,f in seen)>1.4*full[42] and min(f[42] for _,f in seen)<.5*full[42],(full[18],full[42]))
ok('the scene is back after Startle',seen[-1][1]==full)
p.kill(); t=open('run/log').read(); ok('no memory errors in part 18','runtime error' not in t and 'Sanitizer' not in t,t[-500:])

# ==== PART 13: settings saved by an older firmware, with two paired remotes in the bytes that are unused now. ====
shutil.rmtree('run',ignore_errors=True); os.makedirs('run')
look=lambda name,fx: name.encode().ljust(17,b'\0')+bytes([fx,61,37])+bytes(range(1,43))+bytes([250,1,2,3,4,250])+bytes([71,72,73,0,33])
old=struct.pack('<I4B2H',0x46494C31,1,64,5,0,45,1200)+b'\x02'+bytes(range(100,124))+look('Mine',7); old+=b'\0'*(-len(old)%4)
open('run/nvs_settings','wb').write(old); open('run/nvs_scenes','wb').write(b''.join(look('Scene %d'%i,i) for i in range(8)))
p=run(); s=req('/api/state'); ok('old settings are read',(s['on'],s['master'],s['scene'],s['showSec'],s['limit'],s['fx'],s['speed'],s['depth'],s['lb'],s['rb'],s['eb'],s['blink'],s['blinkSec'])==(1,64,5,45,1200,7,61,37,71,72,73,0,33),s)
ok('old colors and scenes too',s['colors']==(bytes(range(1,43))+bytes([250,1,2,3,4,250])).hex().upper() and [x['name'] for x in s['scenes']]==['Scene %d'%i for i in range(8)],s)
p.kill(); ok('nothing was written over',open('run/nvs_settings','rb').read()[13:38]==old[13:38])

# ==== PART 14: the 8 first scenes come back, nothing else changes. ====
shutil.rmtree('run',ignore_errors=True); os.makedirs('run'); home=b'Casa'.ljust(33,b'\0')+b'geheim123'.ljust(65,b'\0'); open('run/nvs_home','wb').write(home)
p=run(); first=state()['scenes']; forest=req('/api/scene',{'load':7})
for i in (0,3,7): req('/api/set',{'colors':'102030'*16,'fx':4,'speed':9,'lb':20,'blink':0}); req('/api/scene',{'save':i,'name':'Mine %d'%i})
req('/api/set',{'master':33,'limit':1000,'layout':1,'showSec':45,'on':0}); a=state()
ok('own scenes are there',[a['scenes'][i]['name'] for i in (0,3,7)]==['Mine 0','Mine 3','Mine 7'],a)
ok('anything but first=1 is refused',req('/api/scene',{'first':0})[0]==400 and state()['scenes']==a['scenes'])
b=req('/api/scene',{'first':1}); ok('the 8 first scenes are back',b['scenes']==first,b)
ok('the look belongs to the marked scene again',b['scene']==7 and all(b[k]==forest[k] for k in ('colors','fx','speed','depth','lb','rb','eb','blink','blinkSec')),b)
same=('on','master','limit','layout','show','showSec','homeSsid','ownOk','defPass'); ok('all other settings stay, dark stays dark',all(b[k]==a[k] for k in same),[(k,a[k],b[k]) for k in same if a[k]!=b[k]])
skew(3500); time.sleep(.3); p.kill(); p=run(); s=state(); ok('also after a power cut',s['scenes']==first and s['colors']==forest['colors'] and all(s[k]==a[k] for k in same) and open('run/nvs_home','rb').read()==home,s)
p.kill(); t=open('run/log').read(); ok('no memory errors in part 14','runtime error' not in t and 'Sanitizer' not in t,t[-500:])

# ==== PART 15: what the microphone hears, without the lamp: is it found, are beats counted. And the lamp without one. ====
H=os.path.dirname(os.path.abspath(__file__)) if '__file__' in globals() else ROOT+'/tools/test'; T=H+'/../..'
shutil.rmtree('run',ignore_errors=True); os.makedirs('run')
b=subprocess.run(['g++','-std=gnu++17','-Wall','-O1','-fsanitize=undefined','-fsanitize-undefined-trap-on-error',H+'/host/ear.cpp','-o','hostear.exe','-static'],capture_output=True,text=True); ok('ear program builds, no warnings',b.returncode==0 and not b.stderr,b.stderr[-600:])
b=subprocess.run([os.path.abspath('hostear.exe')],capture_output=True,text=True); ok('made-up sounds: mic found or not, beats, loudness, no overflow',b.returncode==0 and b.stdout.startswith('ok '),(b.returncode,b.stdout[-600:]))
text=lambda f: open(T+'/'+f,encoding='utf-8').read()
ok('the test sketch works with the same numbers as the owl',text('mic.h')==text('tools/test/mic_test/mic.h'))
ok('the owl comes without a microphone','\n#define MIC 0\n' in text('filin.ino'))
import re
block=re.search(r'(?s)\n#define EYES_PIN.*?\nstatic_assert\([^\n]*',text('filin.ino'))[0]   # only the pins, the whole program is built above
def compiles(mic,change=lambda s:s):
    n=change(block); r=subprocess.run(['g++','-std=gnu++17','-fsyntax-only',f'-DMIC={mic}','-xc++','-'],input=n,capture_output=True,text=True)
    return 'One pin is used for two things' in r.stderr, r.returncode, n!=block, r.stderr[-300:]
pin=lambda name,n: lambda s: re.sub(r'(#define '+name+r' +)\d+',r'\g<1>%d'%n,s)
for m in (0,1): c=compiles(m); ok(f'pins are fine, MIC {m}',c[1]==0,c)
for m,name,n in ((0,'BUTTON_PIN',7),(0,'LEFT_PIN',9),(1,'MIC_SD',5),(1,'MIC_WS',9),(1,'MIC_SCK',4)): c=compiles(m,pin(name,n)); ok(f'one pin used twice stops the compiler: MIC {m}, {name} {n}',c[0] and c[1] and c[2],c)
c=compiles(1,pin('BUTTON_PIN',5)); ok('with a mic the old button pin does not count',c[1]==0 and c[2],c)
p=run(); a=state(); ok('MIC 0: no mic in the state',not {'mic','frameUs','micUs'}&set(a) and req('/__mic')=={'mic':0},a)
req('/api/set',{'mic':1}); ok('MIC 0: the switch does nothing',not os.path.exists('run/nvs_mic') and 'mic' not in state()); req('/api/set',{'fx':8}); ok('MIC 0: no movement 8',state()['fx']<8,state()['fx'])
p.kill()

# ==== PART 16: is a microphone there? ====
ear=lambda: req('/__mic')
for what in ('zero','noise','small'):
    shutil.rmtree('run',ignore_errors=True); os.makedirs('run'); p=run_mic(what); ok(f'no mic ({what}): looks for it, then gives up',soon(lambda:ear()['there']) and (time.sleep(3) or soon(lambda:not ear()['there'])),ear())
    s=state(); e=ear(); ok(f'no mic ({what}): the page hears nothing about one','mic' not in s and not e['runs'] and e['down']==1,(s.get('mic'),e))
    req('/api/set',{'mic':1,'fx':8}); time.sleep(.3); ok(f'no mic ({what}): cannot be turned on','mic' not in state() and not ear()['runs'] and not os.path.exists('run/nvs_mic'))
    p.kill()
for what in ('quiet','tone','beat'):
    shutil.rmtree('run',ignore_errors=True); os.makedirs('run'); p=run_mic(what); ok(f'mic ({what}): found, and off',soon(lambda:state().get('mic')==0) and not ear()['runs'],(state().get('mic'),ear()))
    p.kill()
ok('pins as in the drawing, pull-down on after the setup',e['pins']==[3,4,10] and e['down']==1,e)

# ==== PART 17: with a microphone: off until it is wanted, wings follow the beat, silence, nothing gets out. ====
ear=lambda: req('/__mic'); shutil.rmtree('run',ignore_errors=True); os.makedirs('run'); air(CASA)
p=run_mic('beat'); ok('found',soon(lambda:state().get('mic')==0)); LOOK={'colors':'FFFFFF'*16,'fx':8,'depth':100,'master':100,'lb':100,'rb':100,'eb':100,'blink':0}
req('/api/set',LOOK); time.sleep(1); a=watch(1); ok('off: the music movement stands still, the mic sleeps',state()['mic']==0 and not ear()['runs'] and all(x==a[0] for x in a))
calm=state()['ma']; req('/api/set',{'mic':1}); ok('on: it listens and says so',soon(lambda:state()['mic']==2) and ear()['runs']==1)
time.sleep(1.5); n=0; up=True; t0=time.time(); st=[]
while time.time()-t0<6:
    e=ear(); st.append(state())
    if up and e['beat']>.8: n+=1; up=False
    if e['beat']<.4: up=True
ok('Beat: 12 beats in 6 s',10<=n<=13,n)
still=lambda s:{k:v for k,v in s.items() if k not in ('up','heap','sendUs','sendHz','frameUs','micUs','rssi','dither','left')}
ok('the state tells nothing about the sound',all(still(x)==still(st[0]) for x in st) and st[0]['ma']==calm,[(k,st[0][k],x[k]) for x in st for k in still(x) if x[k]!=st[0][k]][:5])
ok('no name in the state that is not known',set(st[0])-set(a0 for a0 in still(st[0]))<={'up','heap','sendUs','sendHz','frameUs','micUs','rssi','dither','left'} and not {'loud','bass','level','beat'}&set(st[0]))
v=watch(1.5); w=[x['7'][18] for x in v]; ok('the wings really move',min(w)<40 and max(w)>150,(min(w),max(w)))
req('/api/set',{'fx':9}); plays('tone'); time.sleep(5); a=px(); ok('Level: loud, the top light is bright, the lowest dark',a['7'][0]>200 and a['7'][18]<30,a['7']); ok('the sound is read without waiting, the lights go on as fast as before',soon(lambda:state()['sendHz']>100),state()['sendHz'])   # a read that waits for sound would give 62
plays('quiet'); time.sleep(1); ok('silence: still listens',state()['mic']==2 and ear()['on']==1); time.sleep(4); m=ear()['on']; ok('silence: goes back slowly',0<m<1,m); time.sleep(3.5); a=px(); ok('silence: the still scene again',ear()['on']==0 and min(a['7'])>200,a['7'])
plays('beat'); time.sleep(1.5); ok('music again: wings again',ear()['on']==1)
req('/api/set',{'fx':0}); time.sleep(.2); ok('another movement: the mic sleeps',state()['mic']==1 and not ear()['runs'])
req('/api/set',{'fx':9}); time.sleep(.2); ok('back: it listens',ear()['runs']==1); req('/api/set',{'on':0}); time.sleep(.2); ok('lights off: the mic sleeps',state()['mic']==1 and not ear()['runs']); req('/api/set',{'on':1})
s=req('/__pin?p=3&v=0',raw=True); time.sleep(.6); x=state(); req('/__pin?p=3&v=1',raw=True); time.sleep(.6); ok('pin 3 is no button now',state()['scene']==x['scene'] and state()['on']==1 and state()['master']==100)
press(1,9); ok('BOOT still is',state()['scene']!=x['scene'])
p.kill(); p=run_mic('beat'); ok('stays on after a power cut',soon(lambda:state().get('mic') in (1,2)),state().get('mic'))
press(8,9); ok('off again after a Wi-Fi reset',soon(lambda:not os.path.exists('run/nvs_mic')),glob.glob('run/nvs_*')); p.kill(); p=run_mic('beat'); ok('and stays off',soon(lambda:state().get('mic')==0),state().get('mic'))
req('/api/set',{'mic':1,'fx':8}); time.sleep(.2); req('/api/set',{'mic':0}); time.sleep(.2); ok('off at once when turned off',state()['mic']==0 and not ear()['runs'])
p.kill(); t=open('run/log').read(); ok('no memory errors in part 17','runtime error' not in t and 'Sanitizer' not in t,t[-500:])

# ==== PART 19: two ways: over the home Wi-Fi, or directly over the own one. ====
import re
root='../..' if os.path.exists('../../filin.ino') else ROOT; code=re.sub(r'//.*','',''.join(open(root+'/'+f,encoding='utf-8').read() for f in ('filin.ino','mic.h','effects.h')))
shutil.rmtree('run',ignore_errors=True); os.makedirs('run'); air(CASA); p=run(); s=state()
ok('new lamp: asks, and the page knows the name of the own Wi-Fi',(s['ownOk'],s['homeSsid'],s['ownSsid'])==(0,'','filin'),s)
s=req('/api/home',{'own':1}); ok('directly: saved',s['ownOk']==1 and os.path.exists('run/nvs_ownonly')); p.kill(); p=run(); s=state(); time.sleep(1)
ok('directly: a restart keeps it, no home Wi-Fi is looked for',(s['ownOk'],s['home'],s['ip'],radio()['ap'],radio()['on'],radio()['busy'])==(1,0,'4.3.2.1',1,'',0),(s,radio()))
U.urlopen(U.Request(B+'/api/wifi',data=b'ssid=My+%22owl%22&pass=geheim1234')).read(); time.sleep(1.4); p.poll(); p=run(); s=state(); ok('another name: the page knows it, and it still works directly',s['ownSsid']=='My "owl"' and s['ownOk']==1,s)
p.kill(); shutil.rmtree('run',ignore_errors=True); os.makedirs('run'); air(CASA); p=run(); req('/api/home',{'ssid':'Casa','pass':'geheim123'}); a=ends('ok'); p.kill(); p=run(); ok('new lamp, over the home Wi-Fi: a restart keeps it',a and on('Casa') and state()['home']==1 and radio()['ap']==0)
def data(): return b''.join(open(f,'rb').read() for f in glob.glob('run/nvs_*'))
def direct(s): return s['ownOk']==1 and s['home']==0 and s['homeSsid']=='' and s['ip']=='4.3.2.1'
ok('at home: name and password are saved, the page knows the own name',b'Casa' in data() and b'geheim123' in data() and state()['ownSsid']=='filin')
r0=state()['rev']; s=req('/api/home',{'own':2}); a=radio(); ok('home to direct: the answer is out while the owl is still at home',s['home']==1 and a['on']=='Casa' and a['ap']==0,(s,a))
ok('then the own Wi-Fi comes on and the home one is cut',soon(lambda:radio()['ap']==1 and radio()['on']=='' and radio()['dns']==1) and direct(state()) and state()['rev']>r0,(radio(),state()))
ok('name and password of the home Wi-Fi are gone from the saved data',not os.path.exists('run/nvs_home') and b'Casa' not in data() and b'geheim123' not in data(),glob.glob('run/nvs_*'))
ok('filin.local moves with it',soon(lambda:(lambda r:(r['mdns'],r['named'],r['starts']))(radio())==('filin','own',1)) and moved('/x')==(302,'http://4.3.2.1/'),radio())
skew(125000); time.sleep(.8); ok('it does not go back, although the home Wi-Fi is there',radio()['on']=='' and radio()['busy']==0 and direct(state()),radio())
p.kill(); p=run(); time.sleep(1); ok('a restart keeps it',direct(state()) and radio()['ap']==1 and radio()['on']=='' and radio()['busy']==0,(state(),radio()))
req('/api/home',{'ssid':'Casa','pass':'falsch123'}); ok('direct to home, wrong password: stays on the own Wi-Fi',ends('pass') and direct(state()) and radio()['ap']==1 and not os.path.exists('run/nvs_home'),state())
p.kill(); p=run(); ok('also after a restart',direct(state()) and radio()['ap']==1,state())
req('/api/home',{'ssid':'Casa','pass':'geheim123'}); a=ends('ok'); p.kill(); p=run(); ok('direct to home, right password: kept',a and on('Casa') and state()['home']==1 and not os.path.exists('run/nvs_ownonly'))
air(); time.sleep(.3); req('/api/home',{'own':2}); ok('also when the home Wi-Fi is missing just now',soon(lambda:radio()['ap']==1) and direct(state()) and not os.path.exists('run/nvs_home'))
air(CASA); req('/api/home',{'own':2}); req('/api/home',{'ssid':'Casa','pass':'geheim123'}); ok('the last wish counts',ends('ok') and (time.sleep(1.2) or on('Casa')) and state()['home']==1,state())
req('/api/home',{'ssid':'Next door','pass':'xxxxxxxx'}); req('/api/home',{'own':2}); ok('also in the middle of a try',soon(lambda:direct(state())) and radio()['busy']==0 and radio()['ap']==1 and at()=='none',(state(),radio()))
ok('the firmware has nothing that could send to the internet',not re.search(r'HTTPClient|WiFiClient|NetworkClient|WiFiUDP|NetworkUDP|configTime|sntp|esp_http|hostByName|ArduinoOTA|HTTPUpdate|PubSub|getaddrinfo|\bsocket\(',code))
p.kill(); t=open('run/log').read(); ok('no memory errors in part 19','runtime error' not in t and 'Sanitizer' not in t and 'BLOCKED' not in t,t[-500:])
