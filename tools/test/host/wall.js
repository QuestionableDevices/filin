// node wall.js page.html: how far the preview's wall is from the exact color, in steps of 255, from bright to very faint light
const s=require("fs").readFileSync(process.argv[2],"utf8"),a=s.indexOf("var LUT="),b=s.indexOf("var BOX=");if(a<0||b<a)throw Error("wall() not found in the page");
const N=400,amt=Float32Array.from({length:N},(_,i)=>Math.pow(.97,i)),pic={data:new Uint8ClampedArray(N*4)};
const wall=new Function("MW","acc","cell","amt","pic","sc",s.slice(a,b)+";return wall")(N,new Float32Array(N*3),Array(7).fill(Int32Array.from(amt.keys())),Array(7).fill(amt),pic,{putImageData(){}});
let worst=0;for(const c of [[120,40,255],[200,220,255],[255,40,200],[255,120,0]]){wall([c].concat(Array(13).fill([0,0,0])));
 for(let i=0;i<N;i++)for(let k=0;k<3;k++)worst=Math.max(worst,Math.abs(pic.data[i*4+k]-255*Math.pow(1-Math.exp(-amt[i]*c[k]/64*1.6),1/2.2)))}
console.log(worst.toFixed(2));
