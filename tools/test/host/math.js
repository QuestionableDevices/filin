// node math.js page.html values.txt, also with the parts for the microphone taken out of the page: biggest difference between the page's own effect math and effects.h
const fs=require("fs"),s=fs.readFileSync(process.argv[2],"utf8"),want=fs.readFileSync(process.argv[3],"utf8").trim().split(/\s+/).map(Number);
const a=s.indexOf("// ---- effects:"),b=s.indexOf("// ---- the lamp on the wall");if(a<0||b<a)throw Error("effects not found in the page");
const m=new Function(s.slice(a,b)+";return {fxWing,fxEye,gain,gained,rate,spot,flapPos,shockPos,shockLid,shockGlint,masterLvl,lvl,lid,FLAP,FLAP_FADE,SHOCK_IN,SHOCK_HOLD,SHOCK_OUT,music:typeof music==='undefined'?null:music,beatStep:typeof beatStep==='undefined'?null:beatStep}")(),got=[],C=[[255,120,0],[10,60,255],[200,220,255]];
for(let fx=0;fx<(m.music?10:8);fx++)for(const depth of [0,60,100])for(const speed of [20,60,100])for(let w=0;w<2;w++){
 const k={fx,depth,speed},cs=[0,1,2,3,4,5,6].map(p=>C[(w+p)%3]);for(let p=0;p<7;p++)got.push(m.gain(k,p));got.push(m.rate(k));
 for(let t=0;t<400000;t+=9773){if(m.music)Object.assign(m.music,{on:(t%5003)/5003,beat:(t%701)/701,level:(t%1103)/1103});for(const c of [...m.fxWing(k,cs,w,t),m.fxEye(k,C[w],w,t)])got.push(...c)}}
if(!/T\+=dt\*rate\(st\);/.test(s)||!/flapAt<3\*FLAP-FLAP_FADE/.test(s))throw Error("the clock of the page is different");
for(let w=0;w<2;w++)for(let t=0;t<2300;t+=7)got.push(m.flapPos(t,w),m.shockPos(t,w,(t%100)/99),m.shockLid(t));
for(let i=0;i<=100;i++)got.push(...m.spot(i*.06,.19+i*.004),...m.gained([250,100,i*2],i*.03),m.shockGlint(i/100),m.masterLvl(i),m.lvl(i),m.rate({fx:0,speed:i}));
got.push(m.FLAP,3,m.FLAP_FADE,m.SHOCK_IN,m.SHOCK_HOLD,m.SHOCK_OUT);
for(let t=0;t<320;t++)got.push(m.lid(t));
if(m.music){const b={on:0,beat:0,level:0,hit:false};for(let i=0;i<400;i++){m.beatStep(b,i%37===0,16+i%5);got.push(b.beat)}}
if(got.length!==want.length)throw Error(got.length+" values, "+want.length+" wanted");
console.log(got.reduce((m,g,i)=>Math.max(m,isNaN(g)?1e9:Math.abs(g-want[i])),0).toFixed(4),got.length);
