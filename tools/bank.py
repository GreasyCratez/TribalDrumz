"""The factory patterns: python tools/bank.py [--no-level]   writes src/td_factory.h

A part's steps are one letter each, "|" is only for the eye:

    .  rest      x  a hit      X  a hard one      o  a soft one      -  a ghost      2 3 4 6 8  a roll of so many      ?  a hit that comes half the time

"..x. x4" in a list of lines repeats a line four times. tune: part -> semitones, one for each hit in turn. Motion: part -> {knob: 0..127 or None, step by step}.
Every pattern here is our own; none is taken from a record or from another machine's memory.
"""
import json
import math
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import panel  # noqa: E402

root = Path(__file__).resolve().parents[1]
LEVELS = root / "tools/bank_levels.json"
PART = [q[0] for q in panel.PARTS] + ["ac"]
KNOB = [k[0] for k in panel.KNOBS]
SAW, SQR, TRI, HOLD, HISS, ENV = range(6)
SMOOTH, TRIG = 1, 2
WHITE, PINK, METAL, CRACKLE = range(4)
LEVEL = {"x": 100, "X": 127, "o": 72, "-": 46, "?": 92}
ROLL = {"2": 1, "3": 2, "4": 3, "6": 4, "8": 5}
PATTERNS = []


def bits(c, tune, accent):
    if c == ".":
        return None
    level = {"x": 127, "o": 70}[c] if accent else LEVEL.get(c, 92)
    return 1 | level << 1 | (tune + 24) << 8 | ROLL.get(c, 0) << 14 | (5 if c == "?" else 10) << 17


def track(text):
    out = ""
    for line in text.strip().splitlines():
        m = re.fullmatch(r"(.*?)(?:\s+x(\d))?", line.strip())
        s = re.sub(r"[ |]", "", m[1])
        assert len(s) % 16 == 0 or len(s) < 16, line
        out += s * int(m[2] or 1)
    assert len(out) <= 64, (len(out), text)
    return out


def ramp(a, b, n):
    return [int(round(a + (b - a) * i / (n - 1))) for i in range(n)]


def wave(a, b, n, turns=1.0):
    return [int(round((a + b) / 2 - (b - a) / 2 * math.cos(2 * math.pi * turns * i / n))) for i in range(n)]


def pattern(name, sounds, steps, tune=None, moves=None, delay=None, **both):
    """sounds: part -> its knobs; steps: part -> its letters; moves: part -> ({knob: values}, how); delay: {ddep/dtime: values}"""
    sound, out, lanes = dict(both), [], []
    texts = {k: track(v) for k, v in steps.items()}
    longest = max(len(t) for t in texts.values())
    for i, pre in enumerate(PART):
        t = texts.get(pre, "")
        sound["acclen" if pre == "ac" else pre + "_len"] = len(t) or longest
        n = 0
        for at, c in enumerate(t):
            tt = (tune or {}).get(pre)
            b = bits(c, tt[n % len(tt)] if tt else 0, pre == "ac")
            if b is not None:
                out.append((i, at, b))
                n += 1
        for k, v in sounds.get(pre, {}).items():
            sound[pre + "_" + k] = v
    for pre, (d, how) in (moves or {}).items():
        sound[pre + "_mot"] = how
        for k, v in d.items():
            lanes.append((PART.index(pre) * len(KNOB) + KNOB.index(k), v))
    if delay:
        sound["dtype"] = 1
        lanes += [(10 * len(KNOB) + ("ddep", "dtime").index(k), v) for k, v in delay.items()]
    for k, v in sound.items():
        q = panel.params[panel.ID[k]]
        assert q["group"] == "sound" and q["lo"] <= v <= q["hi"], (name, k, v)
    lanes = [(m, [0 if x is None else 1 + max(0, min(127, int(x))) for x in (list(v) * 64)[:64]]) for m, v in lanes]
    PATTERNS.append(dict(name=name, sound=sound, steps=out, moves=lanes))


# ---- sounds used more than once --------------------------------------------------------------------------------------------------
def mix(a, **b):
    return dict(a, **b)


DEEP = dict(wave=0, pitch=14, depth=13, speed=66, type=ENV, decay=66, boost=55)                    # long, round
CLUB = dict(wave=0, pitch=16, depth=22, speed=63, type=ENV, decay=48, boost=72)                    # tight, with a knock
HARD = dict(wave=0, pitch=17, depth=32, speed=66, type=ENV, decay=44, boost=96)                    # pushed until it breaks
SOFT = dict(wave=0, pitch=16, depth=10, speed=62, type=ENV, decay=40, boost=35)
WOOD = dict(wave=1, pitch=23, depth=16, speed=67, type=ENV, decay=30, boost=30)
SNARE = dict(wave=0, pitch=37, depth=34, speed=74, type=HISS, decay=29, boost=12)
CRACK = dict(wave=1, pitch=42, depth=46, speed=90, type=HISS, decay=25, boost=20)
RIM = dict(wave=1, pitch=57, depth=26, speed=80, type=SQR, decay=16)
TOM = dict(wave=0, pitch=27, depth=9, speed=52, type=ENV, decay=52, boost=25)
CONGA = dict(wave=1, pitch=43, depth=6, speed=64, type=ENV, decay=34)
BELL = dict(wave=1, pitch=41, depth=30, speed=65, type=TRI, decay=38)
CLAVE = dict(wave=0, pitch=72, depth=3, speed=70, type=ENV, decay=20)
ZAP = dict(wave=0, pitch=20, depth=70, speed=60, type=ENV, decay=42)
BLIP = dict(wave=0, pitch=60, depth=12, speed=44, type=SQR, decay=30)
BASS = dict(wave=1, pitch=17, depth=8, speed=70, type=ENV, decay=50, boost=62)
RATTLE = dict(wave=WHITE, pitch=79, decay=13)
SHAKE = dict(wave=WHITE, pitch=90, decay=7, level=60)

# --------------------------------------------------------------------------------------------------------------------------------
pattern("Red Dirt Drive",
        dict(s1=CLUB, s2=SNARE, s3=mix(CONGA, pan=-30), s4=mix(CONGA, pitch=49, pan=34), n1=RATTLE, ch=dict(decay=28), oh=dict(decay=40), cp=dict(level=60)),
        dict(s1="x... x... x... x..o  x3\nx... x... x..x x.o.", s2=".... x... .... x..-  x3\n.... x... ..-. x.o3", n1=".... x... .... x...  x4",
             s3="..x. .x.. ..x. .o..  x4", s4="...x ..x. .... x.xo  x4", ch="x.o. x.o. x.o. x.ox  x4", oh="..x. ..x. ..x. ..x.  x4", cp=".... .... .... ....  x3\n.... .... .... x...",
             ac="x... ..x. x... ..x.  x4"),
        moves=dict(s4=(dict(pitch=wave(58, 78, 64, 2)), SMOOTH)), swing=54, ddep=16, dtime=33)
pattern("Tin Can Parade",
        dict(s1=WOOD, s2=CRACK, s3=BELL, s4=mix(BELL, pitch=48, depth=22, pan=24), ch=dict(wave=2, decay=24), oh=dict(wave=2, decay=38), n2=dict(wave=METAL, pitch=38, decay=13, level=50)),
        dict(s1="X..x ..x. X..x ..x.  x2", s2=".... X..o .o.. X...  x2", s3="x.x. xx.x .x.x x.x.  x2", s4="...x ..x. ...x ..2.  x2", ch="xoxo xoxo xoxo xo3o  x2", oh=".... ...x .... ....  x2",
             n2=".... .... ..x. ....  x2", ac="x..x ..x. x..x ....  x2"), swing=58)
pattern("Basement Engine",
        dict(s1=mix(HARD, decay=40), s2=dict(wave=0, pitch=30, depth=24, speed=72, type=TRI, decay=36, boost=60), s3=ZAP, n1=dict(wave=PINK, pitch=60, decay=20, boost=40), ch=dict(wave=3, decay=22), oh=dict(wave=1, decay=36)),
        dict(s1="X... X... X... X...  x4", s2="..x. ..xx ..x. .x.x  x4", s3=".... .... .... ....\n.... .... .... ..x.  \n.... .... .... ....\n.... .... ..x. ..2.", n1=".... x... .... x...  x4",
             ch=".xx. .xx. .xx. .xx.  x4", oh="..x. ..x. ..x. ..x.  x4", ac="..x. .... ..x. ...x  x4"),
        moves=dict(s2=(dict(pitch=wave(28, 66, 64), depth=wave(68, 104, 64, 2)), SMOOTH)), ddep=30, dtime=20)
pattern("Slow Porch",
        dict(s1=DEEP, s2=mix(SNARE, pitch=33, decay=33), n1=mix(RATTLE, wave=PINK, pitch=84, decay=20), ch=dict(wave=1, decay=26, level=62), oh=dict(wave=1, decay=44, level=60), s3=mix(TOM, pan=-20), cp=dict(wave=3, level=50)),
        dict(s1="x..o .... ..x. .o..\nx... ...x ..xo ....", s2=".... X... .-.. X..-\n.... X..- .-.. X.-.", n1=".... x... .... x...  x2", ch="x.xo x.xo x.xo x.x2  x2", oh=".... .... .... ....\n.... .... .... ..x.",
             s3=".... .... .... ....\n.... .... .... ...x", cp=".... x... .... x...  x2", ac="x... x... ..x. x...  x2"), swing=62)
pattern("Glass Elevator",
        dict(s1=SOFT, s2=mix(CLAVE, pitch=66), s3=dict(wave=0, pitch=54, depth=0, decay=46, pan=-36), s4=dict(wave=0, pitch=54, depth=0, decay=46, pan=36), ch=dict(wave=3, decay=20, level=60), n2=dict(wave=CRACKLE, pitch=50, decay=53, level=50), cp=dict(wave=2, level=55)),
        dict(s1="x... ..x. x... ....  x4", s2="..x. .... .x.. ....  x4", s3="x... x... x... x...  x4", s4="..x. ..x. ..x. ..x.  x4", ch="..x. ..x. ..x. ..xo  x4", n2="x... .... .... ....  x4", cp=".... x... .... x...  x4", ac="x... x... x... x...  x4"),
        tune=dict(s3=[0, 7, 3, 10, 0, 7, 5, 8], s4=[12, 15, 19, 22, 12, 17, 15, 20]), ddep=52, dtime=67)
pattern("Broken Escalator",
        dict(s1=mix(CLUB, pitch=15), s2=CRACK, s3=mix(TOM, pitch=33), n1=mix(RATTLE, decay=7), ch=dict(decay=22), oh=dict(decay=34), cr=dict(wave=2, decay=34, level=55)),
        dict(s1="x.x. .... ..xx ....\nx.x. .... ..x. .x..", s2=".... x..x .x.. x..x\n.... x..x .x.. ..x.", s3=".... .... .... ..x.\n.... .... .... ...3", n1="..-. .-.. -... .-..  x2", ch="x.x. x.x. x.x. x.x.\nx.x. x.x4 x.x. x.x.", oh=".... .... .... ....\n.... .... ..x. ....",
             cr="x... .... .... ....\n.... .... .... ....", ac="x... x... ...x ....  x2"))
pattern("Cassette Funeral",
        dict(s1=mix(DEEP, depth=8, boost=80), s2=mix(SNARE, pitch=30, decay=34, boost=50), n2=dict(wave=CRACKLE, pitch=36, decay=73, level=62), ch=dict(wave=1, pitch=36, decay=30, level=58), s4=dict(wave=1, pitch=46, depth=-6, speed=20, type=TRI, decay=66, level=48)),
        dict(s1="x... ..x. .x.. ....\nx... ..x. .... x...", s2=".... x... .... x..o  x2", n2="x... .... .... ....  x2", ch="x.o. x.o. x.oo x.o.  x2", s4="x... .... .... ....\n...x .... ..x. ....", ac="x... x... .... x...  x2"),
        tune=dict(s4=[0, -2, 3]), raw=1, swing=60, ddep=34, dtime=53)
pattern("Copper Wire Bounce",
        dict(s3=CLUB, s1=dict(wave=1, pitch=52, depth=18, speed=70, type=SQR, decay=30), s2=dict(wave=0, pitch=58, decay=34), cp=dict(wave=1), ch=dict(decay=24), oh=dict(decay=38), n1=SHAKE),
        dict(s3="x... x... x... x...  x2", s1="x..x ..x. .x.. x.x.  x2", s2="x..x ..x. .x.. x.x.  x2", cp=".... x... .... x...  x2", ch="..o. ..o. ..o. ..oo  x2", oh="..x. ..x. ..x. ..x.  x2", n1="xoxo xoxo xoxo xoxo  x2", ac="x..x .... .x.. x...  x2"),
        tune=dict(s1=[0, 0, 5, 3, 0, 7, 10], s2=[0, 3, 0, 7, 5, 0, 12]), ring1=1, ddep=26, dtime=33)
pattern("Fourteen Stairs",
        dict(s1=WOOD, s2=SNARE, s3=mix(CONGA, pan=-24), s4=BLIP, n1=RATTLE, ch=dict(wave=3, decay=22), oh=dict(wave=3, decay=36)),
        dict(s1="x..x ..x. x.x. ..", s2=".... x... ..x. .o", s3="..x. .x.x ...x x.", s4="x... .x.. .", n1=".... x... ..x. ..", ch="x.x. x.x. x.x. x.", oh=".... ..x. .... ..", ac="x... x... x"), swing=50, ddep=20, dtime=27)
pattern("Neon Laundromat",
        dict(s1=mix(DEEP, decay=56), s2=mix(SNARE, pitch=39), n1=mix(RATTLE, pitch=74), s3=BELL, s4=mix(ZAP, pan=20, level=55), ch=dict(decay=24), oh=dict(decay=42), cp=dict(level=58)),
        dict(s1="x..x ..x. ..x. ..x.\nx..x ..x. .... x.x.", s2=".... x... .... x...  x2", n1=".... x... .... x...  x2", s3="x.xx .xx. x.xx .x.x  x2", s4=".... .... .... ....\n.... .... ...x ...2", ch="xxxx xxxx xxxx xxxx  x2", oh=".... ..x. .... ....  x2",
             cp=".... x... .... x..2  x2", ac="x... x... x... x...  x2"), ddep=18, dtime=33)
pattern("Marrow",
        dict(s1=mix(HARD, pitch=13, decay=60), s2=dict(wave=1, pitch=31, depth=60, speed=88, type=SAW, decay=34, boost=70), n1=dict(wave=METAL, pitch=42, decay=33, boost=30), n2=dict(wave=PINK, pitch=48, decay=60, level=60), ch=dict(wave=2, pitch=34, decay=26)),
        dict(s1="X... .... ..X. ....\nX... .... ..X. ..X.", s2=".... .... X... ....\n.... .... X... ...3", n1="..x. ..x. ..x. ..x.  x2", n2="x... .... .... ....\n.... .... .... ....", ch="xx.x x.xx .xx. xx.x  x2", ac="x... .... x... ..x.  x2"),
        moves=dict(n1=(dict(pitch=wave(34, 74, 32, 1)), SMOOTH)), raw=1, ddep=36, dtime=60)
pattern("Paper Lanterns",
        dict(s1=mix(SOFT, pitch=19), s2=mix(CONGA, pan=-40), s3=mix(CONGA, pitch=48, pan=10), s4=mix(CONGA, pitch=53, pan=42), n1=SHAKE, cp=dict(wave=2, level=50), oh=dict(wave=1, decay=30, level=50)),
        dict(s1="x... ..x. ..x. ....  x4", s2="x..x ..x. x... x.o.  x4", s3="..x. x..x ..xx ..x.  x4", s4=".... ..o. .x.. .x.x  x4", n1="xo-o xo-o xo-o xo-o  x4", cp=".... x... .... x...  x4", oh=".... .... .... ..x.  x4", ac="x... ..x. x... x...  x4"), swing=57, ddep=14, dtime=20)
pattern("Sub Station",
        dict(s1=mix(DEEP, decay=76, boost=62), s2=RIM, s3=BASS, ch=dict(decay=22), oh=dict(decay=34), cp=dict(wave=0), n2=dict(wave=CRACKLE, pitch=62, decay=27, level=50)),
        dict(s1="x... .... ..x. ....\nx.x. .... ..x. ....", s2="...x .... .x.. ....  x2", s3=".... ..x. .... x...\n.... ..x. .... x.x.", ch="x2x. x.x3 x.x2 x.6x\nx.x. x2x. x3x. x.x8", oh=".... .... .... ....\n.... ..x. .... ....", cp=".... .... x... ....  x2", n2=".... .... .... ..x.  x2", ac="x... .... x... ....  x2"),
        tune=dict(s3=[0, 3, 0, -2, 5]))
pattern("Ferris Wheel Rust",
        dict(s1=CLUB, s2=dict(wave=1, pitch=47, depth=-24, speed=42, type=TRI, decay=52, pan=-20), s3=dict(wave=1, pitch=51, depth=20, speed=38, type=SAW, decay=48, pan=24), ch=dict(wave=2, decay=22), n1=dict(wave=METAL, pitch=55, decay=20, level=55), cp=dict(wave=3, level=60)),
        dict(s1="x... x... x... x...  x3", s2="x..... x.....", s3="...x ....x...", ch="..x. ..x. ..x. ..x.  x3", n1=".... x... .... x...  x3", cp=".... .... .... ....\n.... .... .... ....\n.... .... .... x.2.", ac="x... .... x... ....  x3"), ddep=44, dtime=47)
pattern("Cold Brew Shuffle",
        dict(s1=SOFT, s2=mix(SNARE, pitch=40, decay=26), n1=mix(RATTLE, decay=7), s3=mix(BASS, wave=0), ch=dict(wave=1, decay=22), oh=dict(wave=1, decay=36), s4=mix(CLAVE, level=50, pan=28)),
        dict(s1="x..x ..o. .xx. ....  x2", s2=".... x..- .-.. x...\n.... x..- .-.. x.-2", n1=".... x... .... x...  x2", s3="x... ..x. ..x. ...x  x2", ch="x.xx x.xx x.xx x.xx  x2", oh=".... .... .... ..x.  x2", s4="...x .... ..x. ....  x2", ac="x... x... .x.. x...  x2"),
        tune=dict(s3=[0, 0, 3, -2, 0, 7, 5, 3]), swing=66)
pattern("Thunder Toy",
        dict(s1=mix(HARD, depth=40, speed=62), s2=CRACK, s3=mix(TOM, pitch=24, pan=-30), s4=mix(TOM, pitch=32, pan=30), cr=dict(wave=1, decay=46), ch=dict(decay=20), n2=dict(wave=PINK, pitch=40, decay=53, boost=50, level=62)),
        dict(s1="X..X ..X. X... ....\nX..X ..X. .X.X ....", s2=".... X... .... X...  x2", s3=".... .... ...x .xx.\n.... .... .... .x6.", s4=".... .... .... x..x\n.... .... .... x..4", cr="x... .... .... ....\n.... .... .... ....", ch="x.x. x.x. x.x. x.x.  x2", n2="x... .... .... ....  x2", ac="x..x x... ...x x...  x2"), ddep=12, dtime=27)
# B
pattern("Ant Highway",
        dict(s1=mix(SOFT, decay=30), s2=mix(BLIP, pitch=70, decay=16, pan=-34), s3=mix(BLIP, pitch=77, decay=12, pan=34), n1=dict(wave=CRACKLE, pitch=66, decay=7), ch=dict(wave=3, pitch=62, decay=12), cp=dict(wave=2, pitch=70, decay=20, level=48), s4=mix(RIM, level=60)),
        dict(s1="x... x... x... x...  x4", s2="x.xx .x.x x.x. xx.2  x4", s3=".x.. x.x. .xx. ..x.  x4", n1="..x. .xx. ..x. .x.x  x4", ch=".x.x .x.x .x.x .x.3  x4", cp=".... x... .... x...  x4", s4="...x .... ...x ..x.  x4", ac="x... x... x... x...  x4"),
        moves=dict(s2=(dict(pitch=wave(80, 104, 64, 3)), TRIG), s3=(dict(pitch=wave(108, 84, 64, 2)), TRIG)), ddep=28, dtime=0)
pattern("Velvet Hammer",
        dict(s1=mix(CLUB, pitch=14, decay=54), s2=mix(SNARE, pitch=35, decay=35, boost=45), n1=mix(RATTLE, pitch=70, decay=20), ch=dict(wave=0, decay=26), oh=dict(wave=0, decay=48), cp=dict(wave=3, level=62), s3=mix(BASS, decay=58)),
        dict(s1="x... ...x .x.. ..x.\nx... ...x .x.. ....", s2=".... X... .... X...\n.... X... .... X.oo", n1=".... x... .... x...  x2", ch="x.x. x.x. x.x. x.x.  x2", oh=".... .... .... ..x.\n.... .... .... ....", cp=".... x... .... x...  x2", s3="x... ...x .... ..x.\nx... ...x .... x...", ac="x... x... .x.. x...  x2"),
        tune=dict(s3=[0, 0, -4, -4, -4, -2]), swing=55)
pattern("Lost Satellite",
        dict(s1=mix(SOFT, pitch=12, decay=58), s2=dict(wave=0, pitch=62, depth=38, speed=78, type=TRI, decay=50, pan=-30), s4=dict(wave=0, pitch=66, depth=24, speed=12, type=HOLD, decay=60, pan=26), n1=dict(wave=METAL, pitch=70, decay=47, level=46), n2=dict(wave=CRACKLE, pitch=30, decay=87, level=50)),
        dict(s1="x... .... ...x ....  x4", s2="..x. .... .... .x..  x4", s4=".... ...x .... ....\n.... .... ..x. ....  \n.... ...x .... ....\n.... .... ..x. ...x", n1=".... .... x... ....  x4", n2="x... .... .... ....  x4", ac="x... .... x... ....  x4"),
        tune=dict(s2=[0, 5, -2, 7, 3]), ring2=1, ddep=66, dtime=73)
pattern("Market Day",
        dict(s1=mix(SOFT, pitch=17), s2=mix(BELL, pitch=44, decay=30), s3=mix(BELL, pitch=52, decay=28, pan=22), s4=mix(TOM, pitch=34, decay=40, pan=-26), n1=mix(SHAKE, pan=30), cp=dict(wave=1, level=56), oh=dict(wave=2, decay=30, level=52), n2=mix(SHAKE, wave=PINK, pan=-30)),
        dict(s1="x..x x..x x..x x..x  x2", s2="x.x. ..x. .x.x ....\nx.x. ..x. .x.. x...", s3=".... x... x... ..x.  x2", s4="..x. .xx. ..x. .xxx  x2", n1="xoxo xoxo xoxo xoxo  x2", cp="...x ..x. ...x ..x.  x2", oh=".... .... .... ..x.  x2", n2="..x. ..x. ..x. ..x.  x2", ac="x..x ..x. ...x ..x.  x2"), swing=54)
pattern("Iron Lung Disco",
        dict(s1=CLUB, s2=BASS, s3=mix(BASS, wave=0, pitch=29, decay=36), n1=dict(wave=PINK, pitch=66, decay=20, level=62), ch=dict(wave=0, decay=22), oh=dict(wave=0, decay=40), cp=dict(wave=0), cr=dict(wave=0, decay=40, level=48)),
        dict(s1="x... x... x... x...  x4", s2="..x. ..x. ..x. ..xx  x4", s3="...x ...x ...x ...x  x4", n1=".... x... .... x...  x4", ch="x.xx x.xx x.xx x.xx  x4", oh="..x. ..x. ..x. ..x.  x4", cp=".... x... .... x...  x4", cr="x... .... .... ....\n.... .... .... ....\n.... .... .... ....\n.... .... .... ....", ac="..x. ..x. ..x. ..x.  x4"),
        tune=dict(s2=[0, 0, 0, 0, 0, 3, 3, 3, 5, 5, 5, 5, 3, 3, -2, -2, -2, -2, -2, 0], s3=[0, 0, 7, 0, 3, 3, 10, 3, 5, 5, 12, 5, -2, -2, 5, -2]))
pattern("Five and Dime",
        dict(s1=mix(CLUB, decay=36), s2=SNARE, s3=mix(CLAVE, pitch=64), n1=RATTLE, ch=dict(decay=20), s4=mix(CONGA, pan=-26), oh=dict(wave=3, decay=30)),
        dict(s1="x..x ..x. ..", s2=".... x... x.", s3="x.x. x", n1=".... x... ..", ch="x.xx x.xx x.", s4="..x. .xx", oh=".... .... .x", ac="x... x... x."), ddep=22, dtime=27)
pattern("Rust Belt Waltz",
        dict(s1=mix(DEEP, decay=52), s2=mix(SNARE, decay=32), n1=mix(RATTLE, wave=METAL, pitch=52), ch=dict(wave=2, decay=22), oh=dict(wave=2, decay=38), s3=mix(TOM, pan=24)),
        dict(s1="x... .... .x..", s2=".... x... x..-", n1=".... x... x...", ch="x.o. x.o. x.oo", oh=".... .... ..x.", s3=".... .... .... ..x.", ac="x... x... x..."), swing=58, ddep=18, dtime=33)
pattern("Hail On A Van",
        dict(s1=mix(HARD, boost=80, decay=38), s2=mix(CRACK, pitch=47, decay=18), n1=dict(wave=CRACKLE, pitch=84, decay=20), n2=dict(wave=METAL, pitch=80, decay=7), ch=dict(wave=3, decay=16), oh=dict(wave=3, decay=30), s3=mix(ZAP, depth=48, decay=30)),
        dict(s1="x.x. ..x. .x.. x...\nx.x. ..x. .x.. ..xx", s2=".... x..x .... x.2.\n.... x..x ..x. x.4.", n1="..x. .... x..x ....  x2", n2=".x.3 .x.x .6.x .x.4  x2", ch="xxxx xx2x xxxx x3xx  x2", oh=".... ..x. .... ....  x2", s3=".... .... .... ...x\n.... ...x .... ...3", ac="x... x... .x.. x...  x2"))
pattern("Quiet Machinery",
        dict(s1=mix(SOFT, level=66), s2=dict(wave=0, pitch=34, depth=5, speed=56, type=SQR, decay=40, level=64), s3=mix(CLAVE, pitch=80, level=40, pan=40), s4=mix(CLAVE, pitch=76, level=40, pan=-40), n1=dict(wave=PINK, pitch=82, decay=33, level=44), ch=dict(wave=1, decay=16, level=50), oh=dict(wave=1, decay=34, level=44)),
        dict(s1="x... .... x... ....\nx... .... x..o ....", s2=".... x.x. .... x...  x2", s3=".x.. ?... .x?. ..x.  x2", s4="...x ..?. ...x ?...  x2", n1=".... x... .... x...  x2", ch="x?x? x?x? x?x? x?x?  x2", oh=".... .... .... ..?.  x2", ac="x... .... x... ....  x2"), ddep=40, dtime=60)
pattern("Bull In Bloom",
        dict(s1=mix(DEEP, depth=26, speed=58, boost=88), s2=mix(SNARE, pitch=41, boost=30), n1=mix(RATTLE, decay=20), s3=dict(wave=0, pitch=36, depth=44, speed=30, type=SAW, decay=56), ch=dict(decay=22), oh=dict(decay=36), cp=dict(wave=3), cr=dict(wave=3, decay=50, level=50)),
        dict(s1="X... .... X.X. ....\nX... ..X. .... ....", s2=".... .... X... ....\n.... .... X... ..4.", n1=".... .... x... ....  x2", s3=".... x... .... ..x.  x2", ch="x.2x x.x. x.3x x.x.\nx.x. x.4x x.x. x.6.", oh=".... .... .... ..x.\n.... .... .... ....", cp=".... .... x... ....  x2", cr="x... .... .... ....\n.... .... .... ....", ac="x... .... x... ....  x2"),
        moves=dict(s3=(dict(speed=ramp(20, 74, 32)), SMOOTH)))
pattern("Switchboard",
        dict(s3=CLUB, s2=dict(wave=0, pitch=40, depth=30, speed=66, type=HOLD, decay=36), s1=dict(wave=0, pitch=50, depth=26, speed=62, type=HOLD, decay=30, pan=-28), s4=dict(wave=1, pitch=50, depth=28, speed=70, type=SQR, decay=30, pan=28), ch=dict(wave=3, decay=18), cp=dict(wave=1), oh=dict(wave=0, decay=32)),
        dict(s3="x... x... x... x...  x4", s2="x.x. .xx. xx.x xxx.  x4", s1=".x.x ..x. .x.. x.x.  x4", s4="...x x... ..x. .x..  x4", ch="..x. ..x. ..x. ..2.  x4", cp=".... x... .... x...  x4", oh=".... .... .... ....\n.... .... .... ..x.\n.... .... .... ....\n.... .... .... ..x.", ac="x..x .... x.x. ....  x4"),
        cross=1, ddep=24, dtime=33)
pattern("Dust Devil Trot",
        dict(s1=WOOD, s2=mix(RIM, level=70), s3=mix(CONGA, pitch=38), s4=mix(CONGA, pitch=46, pan=26), n1=dict(wave=WHITE, pitch=68, decay=27, level=46), n2=SHAKE, cp=dict(wave=2, level=52)),
        dict(s1="x.xx .x", s2="...x ..x. ...x ..x.", s3="x.x. xx. x.xx .", s4=".x.x ..x .x.. x", n1="x... .... .... ....", n2="xox xox xox xox xox x", cp=".... x... .... x...", ac="x..x ..x. x..x ..x."), swing=56, ddep=20, dtime=20)
pattern("Undertow",
        dict(s1=mix(DEEP, pitch=11, decay=74, boost=70), s2=dict(wave=0, pitch=24, depth=22, speed=26, type=TRI, decay=70, boost=40, level=60), n1=dict(wave=PINK, pitch=58, decay=60, level=56), ch=dict(wave=1, decay=20, level=56), s4=mix(RIM, pan=-20, level=58), oh=dict(wave=1, decay=52, level=52)),
        dict(s1="x... .... .... ..x.\n.... ..x. .... ....", s2=".... .... x... ....  x2", n1=".... x... .... x...  x2", ch="..x. ..x. ..x. ..xo  x2", s4="...x .... .x.. ..x.  x2", oh=".... .... .... ....\n.... .... .... ..x.", ac="x... x... .... x...  x2"),
        delay=dict(ddep=wave(40, 92, 64), dtime=[84] * 48 + ramp(84, 60, 16)), ddep=50, dtime=66, swing=53)
pattern("Triplet Kitchen",
        dict(s1=CLUB, s2=SNARE, n1=RATTLE, s3=BELL, s4=mix(CONGA, pan=-30), ch=dict(decay=22), oh=dict(decay=36), cp=dict(level=54)),
        dict(s1="x.....x..x......\nx.....x.........", s2="...x.....x......  x2", n1="...x.....x......  x2", s3="x..xx..xx.xx....  x2", s4=".xx...x..xx.....  x2", ch="x.xx.xx.xx.x....  x2", oh="........x.......\n...........x....", cp="...x.....x......  x2", ac="x..x..x..x......  x2"), scale=2, ddep=14, dtime=33)
pattern("Night Shift Crew",
        dict(s1=mix(CLUB, pitch=15, decay=44), s2=mix(SNARE, decay=24), s3=mix(TOM, pitch=30, decay=34, pan=-22), s4=mix(CLAVE, pitch=69, pan=30, level=52), n1=mix(RATTLE, wave=PINK, pitch=80), ch=dict(wave=0, decay=20), oh=dict(wave=0, decay=34), cp=dict(wave=1, level=58)),
        dict(s1="x..x ..x. x... .x..\nx..x ..x. x.x. ....", s2=".... x... .... x...\n.... x... .-.. x..2", s3="..x. .... .x.. ..x.  x2", s4="x..x ..x. ..x. x...  x2", n1=".... x... .... x...  x2", ch="x.xo x.xo x.xo x.xo  x2", oh=".... ..x. .... ....  x2", cp=".... .... .... x...  x2", ac="x..x x... x... x...  x2"),
        swing=57, ddep=20, dtime=27)
pattern("Last Bus Out",
        dict(s1=mix(HARD, boost=84), s2=mix(BASS, depth=14, boost=84), s3=dict(wave=1, pitch=41, depth=36, speed=84, type=SAW, decay=30, level=66), n1=dict(wave=PINK, pitch=70, decay=13), n2=dict(wave=WHITE, pitch=64, decay=60, level=40), ch=dict(wave=3, decay=20), oh=dict(wave=1, decay=38), cp=dict(wave=0)),
        dict(s1="X... X... X... X...  x3\nX... X... X.X. X.XX", s2=".xxx .xxx .xxx .xxx  x4", s3=".... ..x. .... ..x.  x3\n.... ..x. ..x. .x.3", n1=".... x... .... x...  x4", n2=".... .... .... ....  x3\nx... .... .... ....", ch="xoxo xoxo xoxo xoxo  x4", oh="..x. ..x. ..x. ..x.  x4", cp=".... x... .... x...  x3\n.... x... .... x.44", ac="..x. ..x. ..x. ..x.  x4"),
        moves=dict(s2=(dict(depth=wave(66, 100, 64), decay=wave(46, 78, 64)), SMOOTH), n2=(dict(pitch=[None] * 48 + ramp(40, 118, 16)), SMOOTH)), ddep=12, dtime=20)


def write(level=True):
    trims = json.loads(LEVELS.read_text()) if level and LEVELS.exists() else {}
    c = json.dumps
    out = ["// Written by tools/bank.py: do not edit.", "#pragma once", "#include <cstdint>", "namespace td {",
           "struct FacSet { int sound; float value; }; struct FacStep { uint8_t part, at; uint32_t bits; }; struct FacMove { uint8_t lane, v[64]; };",
           "struct Factory { const char* name; const FacSet* set; int sets; const FacStep* step; int steps; const FacMove* move; int moves; };"]
    rows = []
    for i, p in enumerate(PATTERNS):
        s = dict(p["sound"])
        for k, t in trims.get(p["name"], {}).items():       # the Level knob is squared: 40 dB a decade
            s[k] = round(max(12.0, min(100.0, s.get(k, 75) * 10 ** (t / 40))), 1)
        out.append("inline constexpr FacSet kSet%d[] = {%s};" % (i, ", ".join("{%d, %.4gf}" % (panel.SOUND.index(panel.ID[k]), v) if v % 1 else
                                                                      "{%d, %d}" % (panel.SOUND.index(panel.ID[k]), v) for k, v in s.items())))
        out.append("inline constexpr FacStep kStep%d[] = {%s};" % (i, ", ".join("{%d, %d, 0x%x}" % q for q in p["steps"])))
        if p["moves"]:
            out.append("inline constexpr FacMove kMove%d[] = {%s};" % (i, ", ".join("{%d, {%s}}" % (m, ", ".join(map(str, v))) for m, v in p["moves"])))
        rows.append("    {%s, kSet%d, %d, kStep%d, %d, %s, %d}," % (c(p["name"]), i, len(s), i, len(p["steps"]), "kMove%d" % i if p["moves"] else "nullptr", len(p["moves"])))
    out += ["constexpr int kFactoryCount = %d;" % len(PATTERNS), "inline constexpr Factory kFactory[kFactoryCount] = {"] + rows + ["};", "}  // namespace td"]
    (root / "src/td_factory.h").write_text("\n".join(out) + "\n", encoding="utf-8")
    assert len({p["name"] for p in PATTERNS}) == len(PATTERNS) and max(len(p["name"]) for p in PATTERNS) <= 18
    print("bank: %d patterns, %d steps, %d motion lanes%s" % (len(PATTERNS), sum(len(p["steps"]) for p in PATTERNS), sum(len(p["moves"]) for p in PATTERNS),
                                                            ", levelled" if trims else ""))


if __name__ == "__main__":
    write("--no-level" not in sys.argv)
