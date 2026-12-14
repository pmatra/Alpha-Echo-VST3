autowatch = 1;
inlets = 1;
outlets = 0;
var panel=this.patcher, target=0, params=[], watch=null;
var names=["Mode","Clock","Division","Routing","Time","Feedback","Mix","Low cut","High cut","Drive","Wow","Flutter","Width","Output gain"];
var lo=[0,0,0,0,5,0,0,20,2000,0,0,0,0,-36];
var hi=[3,1,7,1,2000,95,100,1800,20000,100,100,100,100,12];
var skew=[1,1,1,1,.5,1,1,.5,.65,1,1,1,1,1];
function status(s){panel.getnamed("status").message("set",s);}
function previous(){
 var me=new LiveAPI(null,"this_device");
 var path=String(me.unquotedpath || me.path).replace(/"/g,"");
 if(path==="this_device"){
  var parent=new LiveAPI(null,"this_device canonical_parent");
  var ids=parent.get("devices"),last=0;
  for(var k=0;k<ids.length;k++)if(Number(ids[k])>0){
   if(Number(ids[k])===Number(me.id))return last?new LiveAPI(null,"id "+last):null;
   last=Number(ids[k]);
  }
  return null;
 }
 var m=path.match(/^(.* devices )([0-9]+)$/);
 if(!m || Number(m[2])<1)return null;
 return new LiveAPI(null,m[1]+(Number(m[2])-1));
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
  var dev=previous();
  if(!dev || !Number(dev.id) || String(dev.get("class_name"))!=="PluginDevice"){
   status("Place after Alpha Echo Studio");return;
  }
  if(String(dev.get("name")).indexOf("Alpha Echo Studio")<0){status("Expected Alpha Echo Studio");return;}
  var n=dev.getcount("parameters"), found=0;
  var path=String(dev.unquotedpath || dev.path).replace(/"/g,"");
  for(var k=1;k<n;k++){
   var obj=new LiveAPI(null,path+" parameters "+k);
   var name=String(obj.get("original_name")).toLowerCase().replace(/"/g,"");
   for(var i=0;i<14;i++)if(names[i].toLowerCase()===name && !params[i]){
    var api=new LiveAPI(observe(i),path+" parameters "+k);
    params[i]={api:api,min:Number(api.get("min")),max:Number(api.get("max"))};found++;break;
   }
  }
  if(found!==14){clearbindings();status("Expose all 14 controls, then Link");return;}
  target=Number(dev.id);
  for(var j=0;j<14;j++){params[j].api.property="value";reflect(j,params[j].api.get("value"));}
  status("Linked  /  14 controls");
 }catch(e){clearbindings();status("Check device order, then Link");post("Alpha Echo: "+e+"\n");}
}
function change(i,x){
 try{
  var p=params[i];if(!target || !p)return;
  var dev=previous();
  if(!dev || Number(dev.id)!==target){bind();return;}
  var t=Math.min(1,Math.max(0,(Number(x)-lo[i])/(hi[i]-lo[i])));
  if(isFinite(t))p.api.set("value",p.min+(p.max-p.min)*Math.pow(t,skew[i]));
 }catch(e){clearbindings();status("Press Link to reconnect");}
}
function bang(){bind();}
function notifydeleted(){clearbindings();}

