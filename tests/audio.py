import numpy as np, sys, wave, pathlib
from pedalboard import load_plugin
p=load_plugin(sys.argv[1])
print(p.name,list(p.parameters))
modes=['Classic tape','Clean digital','Dub space','Modern stereo']
p.clock='Free'
p.routing='Normal'
p.low_cut=20
p.high_cut=20000
p.width=100
p.drive=p.wow=p.flutter=0
for sr in [44100,48000,88200,96000,192000]:
 x=np.zeros((2,4*sr),np.float32)
 t=np.arange(sr)/sr
 x[0,:sr]=8*np.sin(2*np.pi*440*t)
 x[1,:sr]=x[0,:sr]/4
 x[0,0]=np.nan
 x[1,0]=np.inf
 p.feedback=95
 p.time=5
 p.mix=65
 p.output_gain=12
 for m in modes:
  p.mode=m
  y=p(x,sr,buffer_size=128)
  print(sr,m,np.max(abs(y)),np.max(abs(y[:,-sr//4:])))
  assert np.isfinite(y).all() and .94<np.max(abs(y))<.944062 and np.max(abs(y[:,-sr//4:]))<.001
sr=48000
p.output_gain=0
p.mix=100
p.feedback=0
p.time=250
p.mode='Clean digital'
x=np.zeros((2,sr*3),np.float32)
x[0,:sr]=.3*np.sin(2*np.pi*1000*np.arange(sr)/sr)
y=p(x,sr,buffer_size=64)
assert np.max(abs(y[1]))==0
assert np.argmax(abs(y[0])>.001)==12001
print('buffer difference',np.max(abs(y-p(x,sr,buffer_size=1024))))
a=abs(np.fft.rfft(y[0,24000:48000]))
print('1k gain dB',20*np.log10(a[500]/3600),'THD dB',20*np.log10(np.linalg.norm(a[1000::500])/a[500]))
p.mix=35
p.feedback=46
p.routing='Ping-pong'
p.low_cut=90
p.high_cut=12000
x.fill(0)
t=np.arange(sr)/sr
for j,f in enumerate([220,329.63,440,523.25]):
 i=j*18000
 x[:,i:i+sr]+=.21*(1-np.exp(-900*t))*np.exp(-7*t)*sum(np.sin(2*np.pi*f*k*t)/k for k in range(1,6))
parts=[x]
for m in modes:
 p.mode=m
 y=p(x,sr,buffer_size=256)
 assert np.isfinite(y).all() and np.max(abs(y-x))>.01
 parts.append(y)
z=np.hstack(parts).T
with wave.open('Studio-demo.wav','wb') as w:
 w.setparams((2,2,sr,0,'NONE','NONE'))
 w.writeframes(np.rint(z*32767).astype('<i2').tobytes())
print('demo peak',np.max(abs(z)))


