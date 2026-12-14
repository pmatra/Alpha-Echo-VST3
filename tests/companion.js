const vm=require("vm"),fs=require("fs"),assert=require("assert");
const patch=JSON.parse(fs.readFileSync("./Companion/Alpha Echo Link 1.1.3.maxpat")).patcher;
const vars=patch.boxes.map(b=>b.box.varname),state={},writes=[];
let dev=71,n=15,left="Alpha Echo Studio",right="Other";
const ctx={post:console.log,patcher:{getnamed(k){assert(vars.includes(k));return {message:(s,v)=>state[k]=v}}},LiveAPI:function(cb,path){
 this.path=path==="this_device"?"live_set tracks 0 devices 1":path;
 this.id=path==="this_device"?72:path.endsWith("devices 2")?73:dev;
 this.getcount=()=>n;
 let i=Number(path.split(" ").pop())-1;
 this.get=k=>({class_name:"PluginDevice",devices:["id",dev,"id",72,"id",73],name:(this.id===73?right:left).split(" "),original_name:(ctx.names[i]||"").split(" "),min:0,max:1,value:.5}[k]);
 this.set=(key,v)=>writes.push([i,v]);
}};
vm.createContext(ctx);vm.runInContext(fs.readFileSync("./Companion/AlphaEchoLink113.js","utf8"),ctx);
ctx.bang();assert.equal(ctx.target,71);assert.equal(writes.length,0);
for(let i=0;i<14;i++)for(let f of [0,.25,.5,.75,1]){
 let x=ctx.lo[i]+(ctx.hi[i]-ctx.lo[i])*f;
 ctx.change(i,x);let [k,v]=writes.at(-1);assert.equal(k,i);
 ctx.reflect(i,v);assert(Math.abs(state["dial"+i]-x)<=.501);
}
dev=91;ctx.change(5,22);assert.equal(writes.length,70);
n=13;ctx.bang();assert.equal(ctx.target,0);console.log('70 conversions, reordering, incomplete mapping and read-only startup passed');

n=15;ctx.bang();for(let i=1;i<=4;i++){ctx.factory(i);assert.equal(writes.length,70+14*i)};console.log("Factory preset writes passed")
const files={};
ctx.File=function(path,mode){this.isopen=true;this.eof=(files[path]||'').length;this.close=()=>{};this.writestring=s=>{files[path]=s;this.position=s.length};this.readstring=()=>files[path]};
ctx.writelink('sound');ctx.readlink('sound.json');assert.equal(writes.length,140);ctx.writelink('sound');assert.equal(state.status,'Use a new writable JSON file');console.log('mock files passed');

left="Alpha Echo";right="Alpha Echo Studio";ctx.bang();assert.equal(ctx.target,73);assert.equal(ctx.side,"right");
left="Alpha Echo Studio";ctx.bang();assert.equal(ctx.target,dev);
left=right="Alpha Echo";ctx.bang();assert.equal(ctx.target,0);
console.log("Both sides, legacy exclusion and left priority passed");

for(const [i,min,max] of [[4,5,2000],[7,20,1800],[8,2000,20000]]){
 const box=patch.boxes.find(x=>x.box.id==='dial'+i).box;
 const a=box.saved_attribute_attributes.valueof;
 assert.deepStrictEqual([a.parameter_type,a.parameter_mmin,a.parameter_mmax],[0,min,max]);
 assert.equal(box.presentation,1);
}
console.log('Full-range dial definitions passed');
