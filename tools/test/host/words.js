// node words.js page.html filin.ino: the languages of the page. Prints "ok" and the languages, or what is wrong.
const fs=require("fs"),s=fs.readFileSync(process.argv[2],"utf8").replace(/\r/g,""),ino=fs.readFileSync(process.argv[3],"utf8"),bad=[],NO_NOTE=["en","ru"];
const a=s.indexOf("// ---- languages ----"),b=s.indexOf("var FXN=");if(a<0||b<a)throw Error("languages not found in the page");
const body=s.slice(s.indexOf("<body>"),s.indexOf("<script>")),section=s.slice(a,b),rest=s.slice(b);
// the texts that stand in the page itself, and what is left without a key
const texts=[...body.matchAll(/<(\w+)\b[^>]*?\bdata-t="(\w+)"[^>]*>(.*?)<\/\1>/gs)].map(m=>({key:m[2],slider:/<output>/.test(m[3]),text:m[3].replace(/ *<output>.*/,"")}));
const hidden=[...body.matchAll(/<[^>]*\bdata-a="(\w+)"[^>]*>/g)].map(m=>({key:m[1],text:/aria-label="([^"]*)"/.exec(m[0])[1]}));
if(texts.length!==(body.match(/data-t="/g)||[]).length)bad.push("a data-t could not be read");
const left=body.replace(/<!--.*?-->/gs,"").replace(/<(\w+)\b[^>]*?\bdata-t="\w+"[^>]*>.*?<\/\1>/gs,"").replace(/<option.*?<\/option>/g,"");
for(const m of left.matchAll(/>([^<]*[A-Za-z][^<]*)</g))if(m[1].trim()!=="Wi-Fi")bad.push("no key for the text: "+m[1]);
for(const m of left.matchAll(/<[^>]*aria-label="[^>]*>/g))if(!/data-a=/.test(m[0]))bad.push("no key for the label: "+m[0]);
for(const m of rest.matchAll(/["'>]([A-Z][a-z]+(?: [a-z']+)+[^"'<]*)/g))bad.push("English text in the script: "+m[1]);
// a small page, enough for the part that knows the languages
function open(phone,kept){
 const el=o=>({children:[],dataset:{},setAttribute(k,v){this[k]=v},getAttribute(k){return this[k]},append(...x){this.children.push(...x)},add(x){this.children.push(x)},...o}),store=kept?{lang:kept}:{};
 const T=texts.map(t=>el({dataset:{t:t.key},...(t.slider?{firstChild:{data:t.text+" "},lastElementChild:{tagName:"OUTPUT"}}:{innerHTML:t.text})})),A=hidden.map(t=>el({dataset:{a:t.key},"aria-label":t.text})),pick=el({}),notes=[el({}),el({})].map(n=>Object.defineProperty(n,"innerHTML",{set(){n.children=[]}}));
 const document={documentElement:{},createElement:()=>el({})},all=q=>({"[data-t]":T,"[data-a]":A,".auto":notes})[q];
 const w=new Function("document","all","$","navigator","localStorage","Option","relabel",section+";return {EN,WORDS,tr,told,sceneName,speak,lang:()=>lang}")(document,all,()=>pick,{language:phone},{getItem:k=>store[k]??null,setItem(k,v){store[k]=v}},function(text,value){return {text,value}},()=>{});
 w.speak(w.lang());   // what the page does at its start
 return {...w,document,store,pick,notes,h:()=>T.find(t=>t.dataset.t==="setup").innerHTML}}
const {EN,WORDS}=open("en"),langs=["en",...Object.keys(WORDS)];
for(const t of [...texts,...hidden])if(EN[t.key]!==t.text)bad.push(t.key+": stands twice with different texts");
const count=(t,r)=>(t.match(r)||[]).sort().join(" "),FIXED=[/\{\d\}/g,/<[^>]+>/g,/filin\.local|\.local/g,/\bfilin\b/g,/4\.3\.2\.1/g,/BOOT/g,/Wi-Fi/g,/USB/g,/iPhone|Android|Safari|Chrome/g,/#FFB52E/g];
const numbers=t=>count(t.replace(/<[^>]*>|\{\d\}|#FFB52E/g," ").replace(/(\d),(\d)/g,"$1.$2"),/\d+(?:\.\d+)?/g);
for(const l of Object.keys(WORDS)){const T=WORDS[l],say=(k,x)=>bad.push(l+"."+k+": "+x);
 for(const k in EN)if(!(k in T))say(k,"is missing");
 for(const k in T){if(k==="auto")continue;if(!(k in EN)){say(k,"is not in English");continue}
  if(typeof T[k]!=="string"||!T[k].replace(/<[^>]*>/g,"").trim()){say(k,"is empty");continue}
  if(k==="name"||k==="html")continue;
  for(const r of FIXED)if((r.source!=="Wi-Fi"&&r.source!=="USB")?count(EN[k],r)!==count(T[k],r):r.test(EN[k])&&!new RegExp(r.source).test(T[k])&&!/сет|网络/.test(T[k]))say(k,"other fixed names: "+T[k]);
  if(k!=="lUp"&&numbers(EN[k])!==numbers(T[k]))say(k,"other numbers: "+T[k]);
  if(T[k]===EN[k]&&!/^\{1\} mA$/.test(T[k]))say(k,"is still English")}
 const note=T.auto||"";
 if(NO_NOTE.includes(l)?"auto" in T:note.split("[English]").length!==2||note.length<25)say("auto","the note for automatic translations is wrong")}
if(EN.auto)bad.push("en: needs no note");
for(const l of langs){const p=open(l),note=!NO_NOTE.includes(l);
 if(p.h()!==(l==="en"?"Settings":WORDS[l].setup)||p.document.documentElement.lang!==(l==="en"?"en":WORDS[l].html)||p.pick.value!==l)bad.push(l+": the page does not start in it");
 for(const n of p.notes){if(n.hidden!==!note)bad.push(l+": note "+(note?"missing":"must not be here"));if(!note)continue;
  const q=open(l),x=q.notes[p.notes.indexOf(n)].children;if(x.length!==3||x[1].textContent!=="English"||(x[0]+x[2]).includes("["))bad.push(l+": the note has no button");
  x[1].onclick();if(q.h()!=="Settings"||q.store.lang!=="en"||q.notes.some(y=>!y.hidden)||open(l,"en").h()!=="Settings")bad.push(l+": the button of the note does not switch to English")}}
for(const [phone,want] of [["ru-RU","Настройки"],["zh-TW","设置"],["ZH-cn","设置"],["de-DE","Settings"],["ja","Settings"],["","Settings"]])if(open(phone).h()!==want)bad.push("a phone in "+phone+" gets "+open(phone).h());
if(open("ru","zh").h()!=="设置"||open("ru","xx").h()!=="Settings")bad.push("the choice is not remembered");
// what comes from the owl: error texts, the names of the first scenes, the effects
const p=open("ru"),fails=[...ino.matchAll(/\bfail\("([^"]+)"\)/g)].map(m=>m[1]),names=[...ino.matchAll(/scenes\[(\d)\] = makeLook\("([^"]+)"/g)];
for(const f of new Set(fails))if(p.told(f)===f)bad.push("no translation for the error: "+f);
for(let i=1;i<9;i++)if(!fails.includes(EN["e"+i]))bad.push("the owl does not say: "+EN["e"+i]);
if(names.length!==8||names.some(m=>EN["n"+m[1]]!==m[2]||p.sceneName(m[2])!==WORDS.ru["n"+m[1]]))bad.push("the first scenes have other names in filin.ino");
if(p.sceneName("My lamp")!=="My lamp")bad.push("a typed scene name must stay");
const used=new Set([...section.matchAll(/\btr\("(\w+)"/g),...rest.matchAll(/\btr\("(\w+)"/g)].map(m=>m[1]));for(const k of used)if(!(k in EN)&&!["e","n","c","fx"].includes(k))bad.push("no text for "+k);
console.log(bad.length?[...new Set(bad)].join("\n"):"ok "+langs.join(" ")+" "+Object.keys(EN).length+" texts");
