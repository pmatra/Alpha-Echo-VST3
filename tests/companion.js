const vm=require("vm"),fs=require("fs"),assert=require("assert");
const patch=JSON.parse(fs.readFileSync("./Companion/Alpha Echo Link.maxpat")).patcher;
const vars=patch.boxes.map(b=>b.box.varname),state={},writes=[];
let dev=71,n=15;
const ctx={post:console.log,patcher:{getnamed(k){assert(vars.includes(k));return {message:(s,v)=>state[k]=v}}},LiveAPI:function(cb,path){
 this.path=path==="this_device"?"live_set tracks 0 devices 1":path;
 this.id=path==="this_device"?72:dev;
 this.getcount=()=>n;
 let i=Number(path.split(" ").pop())-1;
 this.get=k=>({class_name:"PluginDevice",name:"Alpha Echo Studio",original_name:ctx.names[i],min:0,max:1,value:.5}[k]);
 this.set=(key,v)=>writes.push([i,v]);
}};
vm.createContext(ctx);vm.runInContext(fs.readFileSync("./Companion/AlphaEchoLink.js","utf8"),ctx);
ctx.bang();assert.equal(ctx.target,71);assert.equal(writes.length,0);
for(let i=0;i<14;i++)for(let f of [0,.25,.5,.75,1]){
 let x=ctx.lo[i]+(ctx.hi[i]-ctx.lo[i])*f;
 ctx.change(i,x);let [k,v]=writes.at(-1);assert.equal(k,i);
 ctx.reflect(i,v);assert(Math.abs(state["dial"+i]-x)<=.501);
}
dev=91;ctx.change(5,22);assert.equal(writes.length,70);
n=13;ctx.bang();assert.equal(ctx.target,0);console.log('70 conversions, reordering, incomplete mapping and read-only startup passed');

