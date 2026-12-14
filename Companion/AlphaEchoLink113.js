autowatch = 1;
inlets = 1;
outlets = 0;
var panel=this.patcher, target=0, params=[], watch=null;
var names=["Mode","Clock","Division","Routing","Time","Feedback","Mix","Low cut","High cut","Drive","Wow","Flutter","Width","Output gain"];
var lo=[0,0,0,0,5,0,0,20,2000,0,0,0,0,-36];
var hi=[3,1,7,1,2000,95,100,1800,20000,100,100,100,100,12];
var skew=[1,1,1,1,.5,1,1,.5,.65,1,1,1,1,1];
function status(s){panel.getnamed("status").message("set",s);}

var side="";
function clean(v){return String(v).replace(/[",]+/g," ").replace(/\s+/g," ").replace(/^ | $/g,"").toLowerCase();}
function adjacent(){
 var me=new LiveAPI(null,"this_device");
 var parent=new LiveAPI(null,"this_device canonical_parent");
 var ids=parent.get("devices"), list=[],index=-1;
 for(var j=0;j<ids.length;j++)if(Number(ids[j])>0){
  if(Number(ids[j])===Number(me.id))index=list.length;
  list.push(Number(ids[j]));
 }
 if(index<0)return null;
 var path=String(me.unquotedpath||me.path).replace(/"/g,"");
 var m=path.match(/^(.* devices )([0-9]+)$/);
 for(var offset=-1;offset<=1;offset+=2){
  var k=index+offset;
  if(k<0||k>=list.length)continue;
  var candidate=new LiveAPI(null,m?m[1]+k:"id "+list[k]);
  if(Number(candidate.id)!==list[k])continue;
  if(clean(candidate.get("class_name"))==="plugindevice" && /^alpha echo studio(?:\s|$)/.test(clean(candidate.get("name")))){
   side=offset<0?"left":"right";return candidate;
  }
 }
 return null;
}
function clearbindings(){
 target=0;
 for(var i=0;i<params.length;i++)if(params[i]){try{params[i].api.property="";params[i].api.id=0;}catch(e){}}
 params=[];
}
function reflect(i,v){
 var p=params[i];if(!p)return;
 var t=Math.min(1,Math.max(0,(Number(v)-p.min)/(p.max-p.min)));
 var val=lo[i]+(hi[i]-lo[i])*Math.pow(t,1/skew[i]);
 panel.getnamed("dial"+i).message("set",i===13?Math.round(val*10)/10:Math.round(val));
}
function observe(i){return function(a){if(a && a[0]==="value")reflect(i,a[1]);};}
function bind(){
 clearbindings();
 try{
  var dev=adjacent();
  if(!dev){status("Place Studio beside Link");return;}
  var n=dev.getcount("parameters"), found=0;
  var path=String(dev.unquotedpath || dev.path).replace(/"/g,"");
  for(var k=1;k<n;k++){
   var obj=new LiveAPI(null,path+" parameters "+k);
   var name=clean(obj.get("original_name"));
   for(var i=0;i<14;i++)if(names[i].toLowerCase()===name && !params[i]){
    var api=new LiveAPI(observe(i),path+" parameters "+k);
    params[i]={api:api,min:Number(api.get("min")),max:Number(api.get("max"))};found++;break;
   }
  }
  if(found!==14){clearbindings();status("Expose all 14 controls, then Link");return;}
  target=Number(dev.id);
  for(var j=0;j<14;j++){params[j].api.property="value";reflect(j,params[j].api.get("value"));}
  status("Studio "+side+"  /  14 linked");
 }catch(e){clearbindings();status("Check device order, then Link");post("Alpha Echo: "+e+"\n");}
}
function change(i,x){
 try{
  var p=params[i];if(!target || !p)return;
  var dev=adjacent();
  if(!dev || Number(dev.id)!==target){bind();return;}
  if(i===4||i===7||i===8)x=Math.round(x);
  var t=Math.min(1,Math.max(0,(Number(x)-lo[i])/(hi[i]-lo[i])));
  if(isFinite(t))p.api.set("value",p.min+(p.max-p.min)*Math.pow(t,skew[i]));
 }catch(e){clearbindings();status("Press Link to reconnect");}
}
function bang(){bind();}
function notifydeleted(){clearbindings();}

var bank=[
[0,0,4,0,340,44,32,90,7600,26,24,14,100,0],
[1,1,4,0,375,30,25,20,20000,0,0,0,100,0],
[2,1,3,1,490,72,42,240,4600,48,33,18,100,0],
[3,1,2,1,280,46,36,110,14500,0,0,0,78,0]];
function checktarget(){
 var dev=adjacent();
 if(!target || !dev || Number(dev.id)!==target){status("Press Link first");return false;}
 return true;
}
function applybank(v){
 if(!checktarget())return;
 if(!(v instanceof Array)||v.length!==14)throw Error("Invalid preset");
 for(var i=0;i<14;i++)if(typeof v[i]!=="number"||!isFinite(v[i])||v[i]<lo[i]||v[i]>hi[i]||(i<4 && Math.round(v[i])!==v[i]))throw Error("Invalid value");
 for(var j=0;j<14;j++){
  var p=params[j],t=(v[j]-lo[j])/(hi[j]-lo[j]);
  p.api.set("value",p.min+(p.max-p.min)*Math.pow(t,skew[j]));
 }
 status("Preset loaded");
}
function factory(n){
 panel.getnamed("factory").message("set",0);
 if(n>=1&&n<=4)try{applybank(bank[n-1]);}catch(e){status("Check link and automation");}
}
function readlink(path){
 var file;
 try{
  file=new File(path,"read");
  if(!file.isopen||file.eof>4096)throw Error();
  var v=JSON.parse(file.readstring(file.eof));
  if(v.format!=="AlphaEchoLink1")throw Error();
  applybank(v.values);
 }catch(e){status("Cannot load Link preset");}finally{if(file&&file.isopen)file.close();}
}
function writelink(path){
 var file;
 try{
  if(!checktarget())return;
  var vals=[];
  for(var i=0;i<14;i++){
   var p=params[i],t=(Number(p.api.get("value"))-p.min)/(p.max-p.min);
   var v=lo[i]+(hi[i]-lo[i])*Math.pow(Math.max(0,Math.min(1,t)),1/skew[i]);
   if(!isFinite(v))throw Error();
   vals.push(i===13?Math.round(10*v)/10:Math.round(v));
  }
  if(!/\.json$/i.test(path))path+=".json";
  file=new File(path,"write");
  if(!file.isopen||file.eof!==0)throw Error();
  var data=JSON.stringify({format:"AlphaEchoLink1",values:vals});
  file.writestring(data);if(file.position!==data.length)throw Error();
  status("Link preset saved");
 }catch(e){status("Use a new writable JSON file");}finally{if(file&&file.isopen)file.close();}
}
