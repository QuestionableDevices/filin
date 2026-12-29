// node math.js page.html values.txt, also with the parts for the microphone taken out of the page: biggest difference between the page's own effect math and effects.h
const fs=require("fs"),s=fs.readFileSync(process.argv[2],"utf8"),want=fs.readFileSync(process.argv[3],"utf8").trim().split(/\s+/).map(Number);
const a=s.indexOf("// ---- effects:"),b=s.indexOf("// ---- the lamp on the wall");if(a<0||b<a)throw Error("effects not found in the page");
const m=new Function(s.slice(a,b)+";return {fxPixel,flapPos,masterLvl,lvl,lid,music:typeof music==='undefined'?null:music,beatStep:typeof beatStep==='undefined'?null:beatStep}")(),got=[],C=[[255,120,0],[10,60,255],[200,220,255]];
for(let fx=0;fx<(m.music?10:8);fx++)for(const depth of [0,60,100])for(let w=0;w<2;w++)for(let p=0;p<7;p++)for(let t=0;t<40000;t+=977){if(m.music)Object.assign(m.music,{on:(t%5003)/5003,beat:(t%701)/701,level:(t%1103)/1103});got.push(...m.fxPixel({fx,depth},C[(w+p)%3],w,p,t))}
if(!/\*\.25\*Math\.pow\(16,st\.speed\/100\)/.test(s))throw Error("speed is different");
for(let i=0;i<=100;i++)got.push(m.flapPos(i/101),m.masterLvl(i),m.lvl(i),.25*Math.pow(16,i/100));
for(let t=0;t<320;t++)got.push(m.lid(t));
if(m.music){const b={on:0,beat:0,level:0,hit:false};for(let i=0;i<400;i++){m.beatStep(b,i%37===0,16+i%5);got.push(b.beat)}}
if(got.length!==want.length)throw Error(got.length+" values, "+want.length+" wanted");
console.log(Math.max(...got.map((g,i)=>Math.abs(g-want[i]))).toFixed(4),got.length);
