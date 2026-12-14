import sys
import numpy as np
from pedalboard import load_plugin

p = load_plugin(sys.argv[1])
for sr in (44100, 48000, 96000):
    x = np.zeros((2, sr * 2), np.float32)
    x[:, 0] = .5
    p.clock = "Free"
    p.mix = 100
    p.time = 250
    p.drive = p.wow = p.flutter = 0
    p.feedback = 50
    p.routing = "Ping-pong"
    p.width = 100
    for mode in ("Classic tape","Dub space","Modern stereo","Clean digital"):
        p.mode = mode
        y = p(x, sr, buffer_size=257)
        assert np.isfinite(y).all() and np.max(abs(y)) > .01
        first = np.argmax(abs(y),axis=1)
        print(sr,mode,first)
        if mode == "Clean digital":
            assert tuple(np.argmax(abs(y)>1e-5,axis=1)) == (sr//4, sr//2)
        if mode == "Modern stereo":
            assert abs(first[0]-sr*.1875)<=1
    p.clock = "BPM sync"
    p.division = "1/4"
    y = p(x, sr)
    assert np.argmax(abs(y[0])) == sr//2
    state = p.raw_state
    p.mix = 0
    assert np.array_equal(p(x,sr),x)
    p.raw_state = state
    assert p.mix == 100

assert p.name == 'Alpha Echo Studio'
assert len(p.parameters) >= 13
for block in (1, 64, 511, 2048):
    p.clock = 'Free'
    p.mix = 100
    p.feedback = 95
    p.time = 5
    p.mode = 'Clean digital'
    x = np.zeros(48000, np.float32)
    x[0] = 1
    y = p(x, 48000, buffer_size=block)
    assert np.isfinite(y).all()
    assert np.argmax(np.abs(y).flatten() > .001) == 240

p.mix = 0
p.output_gain = -6
x = np.full((2, 4096), .25, np.float32)
assert np.allclose(p(x, 48000), x * 10**(-6/20), atol=1e-5)
saved = p.raw_state
p.output_gain = 12
x[0] = 4
y = p(x, 48000)
assert .944 < np.max(abs(y)) < .944062
assert np.allclose(y[0], y[1]*16)
p.raw_state = saved
assert abs(p.output_gain + 6) < .01

