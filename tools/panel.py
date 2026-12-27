"""The one contract of Tribal Drumz: the parameter list (order and ids are permanent once released), the pages with their Q-Links, and
src/td_params.h for the engine. tools/make_skin.py and tools/bank.py import it.

    python tools/panel.py        writes src/td_params.h and refreshes plugin.json
"""
import json
import pathlib

VERSION = "0.2.0"
UID = "TrDz"
DESCRIPTION = (
    "Eleven-part analog modeling drum synthesizer with a 64-step sequencer: four percussion synths with audio-rate pitch modulation, two noise parts, "
    "hats, crash and clap calculated on the spot, an accent part, two ring modulators, cross modulation and a stereo delay whose sides feed each "
    "other. Sixteen step keys, a grid of all parts, 64 patterns, motion sequences for every knob, level, pitch, roll and chance per step, step and "
    "realtime recording, and a song of patterns. The sequencer follows the MPC's transport or runs by itself."
)
root = pathlib.Path(__file__).resolve().parents[1]

params = []     # dicts in order


def add(pid, name, lo, hi, val, kind="float", unit="", dec=0, choices=None, group="global", auto=True):
    params.append(dict(id=pid, name=name, lo=lo, hi=hi, val=val, kind=kind, unit=unit, dec=dec, choices=choices, group=group, auto=auto))


def choice(pid, name, opts, index=0, **k):
    add(pid, name, 0, len(opts) - 1, index, "choice", choices=opts, **k)


def tap(pid, name):
    """A key that acts once: any change of its value is a press."""
    add(pid, name, 0, 1, 0, "bool")


SCALES = ["16 x 1/16", "16 x 1/32", "12 x Triplet"]
MODES = ["Pattern", "Song", "Global", "MIDI"]
NOTES = ["Pads", "Classic", "Chromatic", "Patterns", "Mutes"]
TYPES = ["Saw Down", "Square", "Triangle", "S & H", "Noise", "Envelope"]
MOTION = ["Off", "Smooth", "Trig Hold"]
DELAYS = ["Normal", "Motion Seq", "Tempo Delay"]
TIMES = ["1/4", "1/3", "1/2", "2/3", "3/4", "1", "1.33", "1.5", "2", "2.5", "3", "4", "5", "6", "7", "8"]
FADES = ["1/4", "1/2", "3/4", "1", "1.5", "2", "3", "4", "6", "8", "12", "16", "24", "32", "48", "64"]      # a noise part's Decay, in steps
ROLLS = ["1", "2", "3", "4", "6", "8"]
# the ten parts that sound: prefix, name on the panel, short name, the choices of its Wave key, and its own defaults
SYN = ["Sine", "Triangle"]
NOISE = ["White", "Pink", "Metal", "Crackle"]
PARTS = [
    ("s1", "Synth 1", "S1", SYN, dict(pitch=20, depth=10, speed=60, type=5, decay=40, boost=70)),
    ("s2", "Synth 2", "S2", SYN, dict(pitch=36, depth=45, speed=30, type=4, decay=28, boost=20)),
    ("s3", "Synth 3", "S3", SYN, dict(pitch=28, depth=12, speed=35, type=5, decay=50, boost=30)),
    ("s4", "Synth 4", "S4", SYN, dict(pitch=48, depth=20, speed=62, type=2, decay=36, boost=0)),
    ("n1", "Noise 1", "N1", NOISE, dict(pitch=72, decay=13)),
    ("n2", "Noise 2", "N2", NOISE, dict(pitch=50, decay=20)),
    ("ch", "Closed Hat", "CH", ["Steel", "Dust", "Tin", "Wire"], dict(pitch=50, decay=30)),
    ("oh", "Open Hat", "OH", ["Steel", "Dust", "Tin", "Wire"], dict(pitch=50, decay=45)),
    ("cr", "Crash", "CR", ["Bright", "Dark", "Trash", "Gong"], dict(pitch=50, decay=55)),
    ("cp", "Hand Clap", "CP", ["Room", "Tight", "Snap", "Crowd"], dict(pitch=50, decay=40)),
]
ALL = [q[1] for q in PARTS] + ["Accent"]
KNOBS = [("pitch", "Pitch", 0, 100, 50), ("depth", "Mod Depth", -100, 100, 0), ("speed", "Mod Speed", 0, 100, 40), ("type", "Mod Type", None, None, 5),
         ("decay", "Decay", 0, 100, 40), ("level", "Level", 0, 100, 75), ("pan", "Pan", -100, 100, 0), ("boost", "Low Boost", 0, 100, 0)]
STEP_LANES = ["Level", "Pitch", "Roll", "Chance"]
LANES = STEP_LANES + [k[1] for k in KNOBS] + ["Delay Depth", "Delay Time"]
SLANES = ["Pattern", "Repeats", "Tune Ofs"]

# ---- the whole machine ------------------------------------------------------------------------------------------------------
add("volume", "Volume", 0, 100, 80, unit="%")
add("pattern", "Pattern", 1, 64, 1, "int")
add("tempo", "Tempo", 19, 300, 19, "int")                                  # 19 = the MPC's tempo
add("swing", "Swing", 50, 75, 50, "int", "%", group="sound")
choice("scale", "Scale", SCALES, group="sound")
add("trans", "Tune All", -24, 24, 0, "int", "st", group="sound")
add("ddep", "Delay Depth", 0, 100, 0, unit="%", group="sound")
add("dtime", "Delay Time", 0, 100, 60, group="sound")
choice("dtype", "Delay Type", DELAYS, 2, group="sound")
add("acc", "Accent", 0, 100, 50, unit="%", group="sound")
add("acclen", "Accent Last Step", 1, 64, 16, "int", group="sound")
add("ring1", "Ring Mod 1", 0, 1, 0, "bool", group="sound")
add("cross", "Cross Mod", 0, 1, 0, "bool", group="sound")
add("ring2", "Ring Mod 2", 0, 1, 0, "bool", group="sound")
add("raw", "Raw", 0, 1, 0, "bool", group="sound")
add("dial", "Dial", 0, 1, 0)
choice("mode", "Mode", MODES)
add("row", "Row", 1, 5, 1, "int")
for k, n in (("play", "Play"), ("rec", "Record"), ("stop", "Stop"), ("tap", "Tap / Rest"), ("roll", "Roll"), ("up", "Row Up"),
             ("down", "Row Down"), ("write", "Write"), ("patset", "Pattern Set"), ("keyb", "Keyboard"), ("shift", "Shift"), ("left", "Select Left"),
             ("right", "Select Right")):
    tap(k, n)
choice("metro", "Metronome", ["Off", "Recording", "On"])
choice("start", "Start", ["With MPC", "By Hand"])
add("protect", "Protect", 0, 1, 0, "bool")
add("follow", "Follow", 0, 1, 0, "bool")
choice("notes", "MIDI Notes", NOTES)
add("chan", "MIDI Channel", 0, 16, 0, "int")                               # 0 = all
add("velo", "Velocity", 0, 100, 70, unit="%")
choice("knobs", "Knobs", ["Follow Pads", "Stay"])
add("base", "First Pad", 0, 96, 36, "int")
add("view", "Bar", 1, 4, 1, "int")
add("bank", "Pattern Bank", 1, 4, 1, "int")
add("octave", "Keyboard Octave", -2, 2, 0, "int")
add("song", "Song", 0, 1, 0, "bool")
add("songpos", "Song Position", 1, 64, 1, "int")
add("sview", "Song Page", 1, 4, 1, "int")
choice("slane", "Song Lane", SLANES)
for n in range(1, 17):
    add("sf%d" % n, "Song Fader %d" % n, 0, 1, 0)
for n in range(1, 17):
    tap("sk%d" % n, "Song Key %d" % n)

# ---- the chosen part: the panel's knobs stand for it, whichever it is ----------------------------------------------------------
choice("part", "Part", ALL)
add("solo", "Solo", 0, 1, 0, "bool")
add("mutek", "Mute Keys", 0, 1, 0, "bool")
for pid, name, lo, hi, val in KNOBS:
    if pid == "type":
        choice("e_type", "Part Mod Type", TYPES, val)
    else:
        add("e_" + pid, "Part " + name, lo, hi, val)
add("e_len", "Part Last Step", 1, 64, 16, "int")
add("e_mute", "Part Mute", 0, 1, 0, "bool")
choice("lane", "Lane", LANES)
for k, n in (("kw", "Wave Key"), ("km", "Motion Key"), ("kd", "Delay Type Key"), ("prev", "Part Before"), ("next", "Part After")):
    tap(k, n)
for n in range(1, 17):
    tap("st%d" % n, "Step %d" % n)
for n in range(1, 17):
    add("f%d" % n, "Fader %d" % n, 0, 1, 0)
for n in range(1, 17):
    tap("pk%d" % n, "Part Key %d" % n)

# ---- the ten parts ----------------------------------------------------------------------------------------------------------
for pre, long, short, waves, own in PARTS:
    for pid, name, lo, hi, val in KNOBS:
        v = own.get(pid, val)
        if pid == "type":
            choice(pre + "_type", short + " " + name, TYPES, v, group="sound")
        else:
            add(pre + "_" + pid, short + " " + name, lo, hi, v, group="sound")
    choice(pre + "_wave", short + " Wave", waves, group="sound")
    choice(pre + "_mot", short + " Motion Seq", MOTION, group="sound")
    add(pre + "_len", short + " Last Step", 1, 64, 16, "int", group="sound")
    add(pre + "_mute", short + " Mute", 0, 1, 0, "bool")
add("ac_mute", "Accent Mute", 0, 1, 0, "bool")
# the grid: a cell is on or off, and shows the bar that Select shows
SHORT = [q[2] for q in PARTS] + ["AC"]
for r, short in enumerate(SHORT):
    for n in range(1, 17):
        add("g%d_%d" % (r + 1, n), "%s Grid %d" % (short, n), 0, 1, 0, "bool")

# ---- lamps and read-outs: set by the engine, never by a hand ----------------------------------------------------------------
LAMP_FRAMES = 4                      # dark, lit, playing, soft (selected, or the playhead on an empty step)
SEG_CHARS = " 0123456789AbCdEFGHiJLnoPrStUuy-="
SEG_DOTS = "AbCdPSFG01"              # the ones that also come with a point: A.08, S.01, 1.5
SEG_FRAMES = len(SEG_CHARS) + len(SEG_DOTS)


def lamp(pid, name, hi):
    add(pid, name, 0, hi, 0, "int", group="live", auto=False)


for n in (1, 2, 3):
    lamp("d%d" % n, "Digit %d" % n, SEG_FRAMES - 1)
lamp("info", "Read-out", 999)
lamp("peak", "Peak", 1)
lamp("beat", "Beat", 1)
lamp("bars", "Bar Lamps", 24)        # (playing bar 0-4) * 5 + (shown bar 0-4)
lamp("wlamp", "Write Lamp", 1)
lamp("orig", "Original Value", 1)
lamp("wl", "Wave Lamps", 4 * len(PARTS))      # 0 = the part has no wave (Accent), else 1 + 4 * part + wave; its text is the wave's name
lamp("ml", "Motion Lamps", 2)
for n in range(1, 17):
    lamp("l%d" % n, "Lamp %d" % n, LAMP_FRAMES - 1)
for n in range(1, 17):
    lamp("pl%d" % n, "Part Lamp %d" % n, LAMP_FRAMES - 1)
for n in range(1, 17):
    lamp("sl%d" % n, "Song Lamp %d" % n, LAMP_FRAMES - 1)
for r, short in enumerate(SHORT):
    lamp("at%d" % (r + 1), short + " Playhead", 16)

# ---- the PADS page: appended after everything before it. "learn": 0 nothing, 1..10 waiting for a pad for that sound, 11 reset all.
# "pad..": only shows which note plays a sound; the map itself is in the plugin's state (and pads.dat beside the plugin).
PAD_SOUNDS = [q[1] for q in PARTS]
choice("learn", "Learn", ["Off"] + PAD_SOUNDS + ["Reset All"], group="pads", auto=False)
for _n, _name in enumerate(PAD_SOUNDS):
    add("pad%d" % _n, "Pad " + _name, 0, 128, 36 + _n, "int", group="pads", auto=False)

ID = {p["id"]: i for i, p in enumerate(params)}
SOUND = [i for i, p in enumerate(params) if p["group"] == "sound"]      # what a pattern keeps besides its steps
# (tab, function key, sub page): six function keys, one page each
TABS = [("PANEL", 0, 0), ("STEPS", 1, 0), ("GRID 1", 2, 0), ("GRID 2", 3, 0), ("SONG", 4, 0), ("MIX", 5, 0), ("PADS", 5, 1)]
PANEL_COLS = [["volume", "dial", "row", "mode"], ["e_pitch", "e_depth", "e_speed", "e_type"], ["e_decay", "e_level", "e_pan", "e_boost"],
              ["ddep", "dtime", "swing", "acc"]]
MIX_COLS = [["s1_level", "s2_level", "s3_level", "s4_level"], ["n1_level", "n2_level", "ch_level", "oh_level"], ["cr_level", "cp_level", "acc", "trans"],
            ["volume", "swing", "ddep", "dtime"]]
GRID_COLS = [["e_pitch", "e_depth"], ["e_speed", "e_type"], ["e_decay", "e_level"], ["e_pan", "e_boost"]]      # under the grid: the chosen part
QLINKS = {"PANEL": PANEL_COLS, "MIX": MIX_COLS, "GRID 1": GRID_COLS, "GRID 2": GRID_COLS}      # columns, each read from the top down
QROWS = {                             # rows of four faders, each read from the left
    "STEPS": [["f%d" % (4 * r + c) for c in range(1, 5)] for r in range(4)],
    "SONG": [["sf%d" % (4 * r + c) for c in range(1, 5)] for r in range(4)],
}
# the Part Select block, in the places of the MPC's pads: key 1 is bottom left
PART_KEYS = ["Synth 1", "Synth 2", "Synth 3", "Synth 4", "Noise 1", "Noise 2", "Closed", "Open", "Crash", "Clap", "Accent", "Solo", "Ring 1", "Cross", "Ring 2", "Mute"]


def generate():
    path = root / "plugin.json"
    p = json.loads(path.read_text(encoding="utf-8")) if path.exists() else {"format": "vst2"}
    p.update(name="Tribal Drumz", manufacturer="GreasyCratez", version=VERSION, author="GreasyCratez", kind="instrument", uid=UID, numInputs=0, numOutputs=2,
             category="Drum Synth", license="MIT", url="https://greasy.wtf/cratez", description=DESCRIPTION)
    path.write_text(json.dumps(p, indent=2) + "\n", encoding="utf-8")
    assert len(ID) == len(params) and len({q["name"] for q in params}) == len(params)
    c = lambda s: json.dumps(s)
    src = ["// Written by tools/panel.py: do not edit. The order and the ids are permanent.", "#pragma once",
           '#include "mpc_plugin.h"', "namespace td {", "enum Param {"]
    ids = ["p_" + q["id"] for q in params] + ["Count"]
    src += ["    " + ", ".join(ids[i:i + 12]) + "," for i in range(0, len(ids), 12)] + ["};"]
    src += ["constexpr int kSounds = %d, kParts = kSounds + 1, kAccent = kSounds;" % len(PARTS),
            "constexpr int kKnobs = %d, kStepLanes = %d, kPart = p_s2_pitch - p_s1_pitch;     // a part's parameter = Synth 1's twin + part * kPart" % (len(KNOBS), len(STEP_LANES)),
            "constexpr int kSoundCount = %d;" % len(SOUND), "constexpr int kSound[kSoundCount] = {" + ", ".join(map(str, SOUND)) + "};",
            "constexpr const char* kSegChars = %s;" % c(SEG_CHARS), "constexpr const char* kSegDots = %s;" % c(SEG_DOTS),
            "constexpr int kTimes = %d, kFades = %d, kRolls = %d, kLanes = %d;" % (len(TIMES), len(FADES), len(ROLLS), len(LANES))]
    for nm, a in (("kTimeText", TIMES), ("kFadeText", FADES), ("kRollText", ROLLS), ("kLaneText", LANES), ("kKnobText", [k[1] for k in KNOBS]), ("kPartText", ALL)):
        src.append("constexpr const char* %s[] = {%s};" % (nm, ", ".join(c(t) for t in a)))
    src.append("constexpr const char* kUnit[] = {%s};" % ", ".join(c(q["unit"]) for q in params))
    src.append("inline void declare(mpc::Plugin& p)\n{")
    for q in params:
        k = q["kind"]
        if k == "choice":
            a = "{%s}, %d" % (", ".join(c(t) for t in q["choices"]), q["val"])
        elif k == "bool":
            a = "true" if q["val"] else "false"
        elif k == "int":
            a = "%d, %d, %d" % (q["lo"], q["hi"], q["val"])
        else:
            a = "%s, %s, %s, \"\", %d" % (float(q["lo"]), float(q["hi"]), float(q["val"]), q["dec"])
        call = 'mpc::%sParam("%s", "%s", %s)' % (k, q["id"], q["name"], a)
        src.append("    p.addParam(%s);" % call if q["auto"] else "    { auto q = %s; q.automatable = false; p.addParam(q); }" % call)
    src += ["}", "}  // namespace td"]
    (root / "src").mkdir(exist_ok=True)
    (root / "src/td_params.h").write_text("\n".join(src) + "\n", encoding="utf-8")
    print("panel: %d parameters (%d in a pattern, %d lamps), %d pages" %
          (len(params), len(SOUND), sum(q["group"] == "live" for q in params), len(TABS)))


if __name__ == "__main__":
    generate()
