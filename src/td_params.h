// Written by tools/panel.py: do not edit. The order and the ids are permanent.
#pragma once
#include "mpc_plugin.h"
namespace td {
enum Param {
    p_volume, p_pattern, p_tempo, p_swing, p_scale, p_trans, p_ddep, p_dtime, p_dtype, p_acc, p_acclen, p_ring1,
    p_cross, p_ring2, p_raw, p_dial, p_mode, p_row, p_play, p_rec, p_stop, p_tap, p_roll, p_up,
    p_down, p_write, p_patset, p_keyb, p_shift, p_left, p_right, p_metro, p_start, p_protect, p_follow, p_notes,
    p_chan, p_velo, p_knobs, p_base, p_view, p_bank, p_octave, p_song, p_songpos, p_sview, p_slane, p_sf1,
    p_sf2, p_sf3, p_sf4, p_sf5, p_sf6, p_sf7, p_sf8, p_sf9, p_sf10, p_sf11, p_sf12, p_sf13,
    p_sf14, p_sf15, p_sf16, p_sk1, p_sk2, p_sk3, p_sk4, p_sk5, p_sk6, p_sk7, p_sk8, p_sk9,
    p_sk10, p_sk11, p_sk12, p_sk13, p_sk14, p_sk15, p_sk16, p_part, p_solo, p_mutek, p_e_pitch, p_e_depth,
    p_e_speed, p_e_type, p_e_decay, p_e_level, p_e_pan, p_e_boost, p_e_len, p_e_mute, p_lane, p_kw, p_km, p_kd,
    p_prev, p_next, p_st1, p_st2, p_st3, p_st4, p_st5, p_st6, p_st7, p_st8, p_st9, p_st10,
    p_st11, p_st12, p_st13, p_st14, p_st15, p_st16, p_f1, p_f2, p_f3, p_f4, p_f5, p_f6,
    p_f7, p_f8, p_f9, p_f10, p_f11, p_f12, p_f13, p_f14, p_f15, p_f16, p_pk1, p_pk2,
    p_pk3, p_pk4, p_pk5, p_pk6, p_pk7, p_pk8, p_pk9, p_pk10, p_pk11, p_pk12, p_pk13, p_pk14,
    p_pk15, p_pk16, p_s1_pitch, p_s1_depth, p_s1_speed, p_s1_type, p_s1_decay, p_s1_level, p_s1_pan, p_s1_boost, p_s1_wave, p_s1_mot,
    p_s1_len, p_s1_mute, p_s2_pitch, p_s2_depth, p_s2_speed, p_s2_type, p_s2_decay, p_s2_level, p_s2_pan, p_s2_boost, p_s2_wave, p_s2_mot,
    p_s2_len, p_s2_mute, p_s3_pitch, p_s3_depth, p_s3_speed, p_s3_type, p_s3_decay, p_s3_level, p_s3_pan, p_s3_boost, p_s3_wave, p_s3_mot,
    p_s3_len, p_s3_mute, p_s4_pitch, p_s4_depth, p_s4_speed, p_s4_type, p_s4_decay, p_s4_level, p_s4_pan, p_s4_boost, p_s4_wave, p_s4_mot,
    p_s4_len, p_s4_mute, p_n1_pitch, p_n1_depth, p_n1_speed, p_n1_type, p_n1_decay, p_n1_level, p_n1_pan, p_n1_boost, p_n1_wave, p_n1_mot,
    p_n1_len, p_n1_mute, p_n2_pitch, p_n2_depth, p_n2_speed, p_n2_type, p_n2_decay, p_n2_level, p_n2_pan, p_n2_boost, p_n2_wave, p_n2_mot,
    p_n2_len, p_n2_mute, p_ch_pitch, p_ch_depth, p_ch_speed, p_ch_type, p_ch_decay, p_ch_level, p_ch_pan, p_ch_boost, p_ch_wave, p_ch_mot,
    p_ch_len, p_ch_mute, p_oh_pitch, p_oh_depth, p_oh_speed, p_oh_type, p_oh_decay, p_oh_level, p_oh_pan, p_oh_boost, p_oh_wave, p_oh_mot,
    p_oh_len, p_oh_mute, p_cr_pitch, p_cr_depth, p_cr_speed, p_cr_type, p_cr_decay, p_cr_level, p_cr_pan, p_cr_boost, p_cr_wave, p_cr_mot,
    p_cr_len, p_cr_mute, p_cp_pitch, p_cp_depth, p_cp_speed, p_cp_type, p_cp_decay, p_cp_level, p_cp_pan, p_cp_boost, p_cp_wave, p_cp_mot,
    p_cp_len, p_cp_mute, p_ac_mute, p_g1_1, p_g1_2, p_g1_3, p_g1_4, p_g1_5, p_g1_6, p_g1_7, p_g1_8, p_g1_9,
    p_g1_10, p_g1_11, p_g1_12, p_g1_13, p_g1_14, p_g1_15, p_g1_16, p_g2_1, p_g2_2, p_g2_3, p_g2_4, p_g2_5,
    p_g2_6, p_g2_7, p_g2_8, p_g2_9, p_g2_10, p_g2_11, p_g2_12, p_g2_13, p_g2_14, p_g2_15, p_g2_16, p_g3_1,
    p_g3_2, p_g3_3, p_g3_4, p_g3_5, p_g3_6, p_g3_7, p_g3_8, p_g3_9, p_g3_10, p_g3_11, p_g3_12, p_g3_13,
    p_g3_14, p_g3_15, p_g3_16, p_g4_1, p_g4_2, p_g4_3, p_g4_4, p_g4_5, p_g4_6, p_g4_7, p_g4_8, p_g4_9,
    p_g4_10, p_g4_11, p_g4_12, p_g4_13, p_g4_14, p_g4_15, p_g4_16, p_g5_1, p_g5_2, p_g5_3, p_g5_4, p_g5_5,
    p_g5_6, p_g5_7, p_g5_8, p_g5_9, p_g5_10, p_g5_11, p_g5_12, p_g5_13, p_g5_14, p_g5_15, p_g5_16, p_g6_1,
    p_g6_2, p_g6_3, p_g6_4, p_g6_5, p_g6_6, p_g6_7, p_g6_8, p_g6_9, p_g6_10, p_g6_11, p_g6_12, p_g6_13,
    p_g6_14, p_g6_15, p_g6_16, p_g7_1, p_g7_2, p_g7_3, p_g7_4, p_g7_5, p_g7_6, p_g7_7, p_g7_8, p_g7_9,
    p_g7_10, p_g7_11, p_g7_12, p_g7_13, p_g7_14, p_g7_15, p_g7_16, p_g8_1, p_g8_2, p_g8_3, p_g8_4, p_g8_5,
    p_g8_6, p_g8_7, p_g8_8, p_g8_9, p_g8_10, p_g8_11, p_g8_12, p_g8_13, p_g8_14, p_g8_15, p_g8_16, p_g9_1,
    p_g9_2, p_g9_3, p_g9_4, p_g9_5, p_g9_6, p_g9_7, p_g9_8, p_g9_9, p_g9_10, p_g9_11, p_g9_12, p_g9_13,
    p_g9_14, p_g9_15, p_g9_16, p_g10_1, p_g10_2, p_g10_3, p_g10_4, p_g10_5, p_g10_6, p_g10_7, p_g10_8, p_g10_9,
    p_g10_10, p_g10_11, p_g10_12, p_g10_13, p_g10_14, p_g10_15, p_g10_16, p_g11_1, p_g11_2, p_g11_3, p_g11_4, p_g11_5,
    p_g11_6, p_g11_7, p_g11_8, p_g11_9, p_g11_10, p_g11_11, p_g11_12, p_g11_13, p_g11_14, p_g11_15, p_g11_16, p_d1,
    p_d2, p_d3, p_info, p_peak, p_beat, p_bars, p_wlamp, p_orig, p_wl, p_ml, p_l1, p_l2,
    p_l3, p_l4, p_l5, p_l6, p_l7, p_l8, p_l9, p_l10, p_l11, p_l12, p_l13, p_l14,
    p_l15, p_l16, p_pl1, p_pl2, p_pl3, p_pl4, p_pl5, p_pl6, p_pl7, p_pl8, p_pl9, p_pl10,
    p_pl11, p_pl12, p_pl13, p_pl14, p_pl15, p_pl16, p_sl1, p_sl2, p_sl3, p_sl4, p_sl5, p_sl6,
    p_sl7, p_sl8, p_sl9, p_sl10, p_sl11, p_sl12, p_sl13, p_sl14, p_sl15, p_sl16, p_at1, p_at2,
    p_at3, p_at4, p_at5, p_at6, p_at7, p_at8, p_at9, p_at10, p_at11, p_learn, p_pad0, p_pad1,
    p_pad2, p_pad3, p_pad4, p_pad5, p_pad6, p_pad7, p_pad8, p_pad9, Count,
};
constexpr int kSounds = 10, kParts = kSounds + 1, kAccent = kSounds;
constexpr int kKnobs = 8, kStepLanes = 4, kPart = p_s2_pitch - p_s1_pitch;     // a part's parameter = Synth 1's twin + part * kPart
constexpr int kSoundCount = 122;
constexpr int kSound[kSoundCount] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 254, 255, 256, 257, 258, 259, 260, 261, 262, 263, 264};
constexpr const char* kSegChars = " 0123456789AbCdEFGHiJLnoPrStUuy-=";
constexpr const char* kSegDots = "AbCdPSFG01";
constexpr int kTimes = 16, kFades = 16, kRolls = 6, kLanes = 14;
constexpr const char* kTimeText[] = {"1/4", "1/3", "1/2", "2/3", "3/4", "1", "1.33", "1.5", "2", "2.5", "3", "4", "5", "6", "7", "8"};
constexpr const char* kFadeText[] = {"1/4", "1/2", "3/4", "1", "1.5", "2", "3", "4", "6", "8", "12", "16", "24", "32", "48", "64"};
constexpr const char* kRollText[] = {"1", "2", "3", "4", "6", "8"};
constexpr const char* kLaneText[] = {"Level", "Pitch", "Roll", "Chance", "Pitch", "Mod Depth", "Mod Speed", "Mod Type", "Decay", "Level", "Pan", "Low Boost", "Delay Depth", "Delay Time"};
constexpr const char* kKnobText[] = {"Pitch", "Mod Depth", "Mod Speed", "Mod Type", "Decay", "Level", "Pan", "Low Boost"};
constexpr const char* kPartText[] = {"Synth 1", "Synth 2", "Synth 3", "Synth 4", "Noise 1", "Noise 2", "Closed Hat", "Open Hat", "Crash", "Hand Clap", "Accent"};
constexpr const char* kUnit[] = {"%", "", "", "%", "", "st", "%", "", "", "%", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "%", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", ""};
inline void declare(mpc::Plugin& p)
{
    p.addParam(mpc::floatParam("volume", "Volume", 0.0, 100.0, 80.0, "", 0));
    p.addParam(mpc::intParam("pattern", "Pattern", 1, 64, 1));
    p.addParam(mpc::intParam("tempo", "Tempo", 19, 300, 19));
    p.addParam(mpc::intParam("swing", "Swing", 50, 75, 50));
    p.addParam(mpc::choiceParam("scale", "Scale", {"16 x 1/16", "16 x 1/32", "12 x Triplet"}, 0));
    p.addParam(mpc::intParam("trans", "Tune All", -24, 24, 0));
    p.addParam(mpc::floatParam("ddep", "Delay Depth", 0.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("dtime", "Delay Time", 0.0, 100.0, 60.0, "", 0));
    p.addParam(mpc::choiceParam("dtype", "Delay Type", {"Normal", "Motion Seq", "Tempo Delay"}, 2));
    p.addParam(mpc::floatParam("acc", "Accent", 0.0, 100.0, 50.0, "", 0));
    p.addParam(mpc::intParam("acclen", "Accent Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("ring1", "Ring Mod 1", false));
    p.addParam(mpc::boolParam("cross", "Cross Mod", false));
    p.addParam(mpc::boolParam("ring2", "Ring Mod 2", false));
    p.addParam(mpc::boolParam("raw", "Raw", false));
    p.addParam(mpc::floatParam("dial", "Dial", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::choiceParam("mode", "Mode", {"Pattern", "Song", "Global", "MIDI"}, 0));
    p.addParam(mpc::intParam("row", "Row", 1, 5, 1));
    p.addParam(mpc::boolParam("play", "Play", false));
    p.addParam(mpc::boolParam("rec", "Record", false));
    p.addParam(mpc::boolParam("stop", "Stop", false));
    p.addParam(mpc::boolParam("tap", "Tap / Rest", false));
    p.addParam(mpc::boolParam("roll", "Roll", false));
    p.addParam(mpc::boolParam("up", "Row Up", false));
    p.addParam(mpc::boolParam("down", "Row Down", false));
    p.addParam(mpc::boolParam("write", "Write", false));
    p.addParam(mpc::boolParam("patset", "Pattern Set", false));
    p.addParam(mpc::boolParam("keyb", "Keyboard", false));
    p.addParam(mpc::boolParam("shift", "Shift", false));
    p.addParam(mpc::boolParam("left", "Select Left", false));
    p.addParam(mpc::boolParam("right", "Select Right", false));
    p.addParam(mpc::choiceParam("metro", "Metronome", {"Off", "Recording", "On"}, 0));
    p.addParam(mpc::choiceParam("start", "Start", {"With MPC", "By Hand"}, 0));
    p.addParam(mpc::boolParam("protect", "Protect", false));
    p.addParam(mpc::boolParam("follow", "Follow", false));
    p.addParam(mpc::choiceParam("notes", "MIDI Notes", {"Pads", "Classic", "Chromatic", "Patterns", "Mutes"}, 0));
    p.addParam(mpc::intParam("chan", "MIDI Channel", 0, 16, 0));
    p.addParam(mpc::floatParam("velo", "Velocity", 0.0, 100.0, 70.0, "", 0));
    p.addParam(mpc::choiceParam("knobs", "Knobs", {"Follow Pads", "Stay"}, 0));
    p.addParam(mpc::intParam("base", "First Pad", 0, 96, 36));
    p.addParam(mpc::intParam("view", "Bar", 1, 4, 1));
    p.addParam(mpc::intParam("bank", "Pattern Bank", 1, 4, 1));
    p.addParam(mpc::intParam("octave", "Keyboard Octave", -2, 2, 0));
    p.addParam(mpc::boolParam("song", "Song", false));
    p.addParam(mpc::intParam("songpos", "Song Position", 1, 64, 1));
    p.addParam(mpc::intParam("sview", "Song Page", 1, 4, 1));
    p.addParam(mpc::choiceParam("slane", "Song Lane", {"Pattern", "Repeats", "Tune Ofs"}, 0));
    p.addParam(mpc::floatParam("sf1", "Song Fader 1", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf2", "Song Fader 2", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf3", "Song Fader 3", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf4", "Song Fader 4", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf5", "Song Fader 5", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf6", "Song Fader 6", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf7", "Song Fader 7", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf8", "Song Fader 8", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf9", "Song Fader 9", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf10", "Song Fader 10", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf11", "Song Fader 11", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf12", "Song Fader 12", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf13", "Song Fader 13", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf14", "Song Fader 14", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf15", "Song Fader 15", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("sf16", "Song Fader 16", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::boolParam("sk1", "Song Key 1", false));
    p.addParam(mpc::boolParam("sk2", "Song Key 2", false));
    p.addParam(mpc::boolParam("sk3", "Song Key 3", false));
    p.addParam(mpc::boolParam("sk4", "Song Key 4", false));
    p.addParam(mpc::boolParam("sk5", "Song Key 5", false));
    p.addParam(mpc::boolParam("sk6", "Song Key 6", false));
    p.addParam(mpc::boolParam("sk7", "Song Key 7", false));
    p.addParam(mpc::boolParam("sk8", "Song Key 8", false));
    p.addParam(mpc::boolParam("sk9", "Song Key 9", false));
    p.addParam(mpc::boolParam("sk10", "Song Key 10", false));
    p.addParam(mpc::boolParam("sk11", "Song Key 11", false));
    p.addParam(mpc::boolParam("sk12", "Song Key 12", false));
    p.addParam(mpc::boolParam("sk13", "Song Key 13", false));
    p.addParam(mpc::boolParam("sk14", "Song Key 14", false));
    p.addParam(mpc::boolParam("sk15", "Song Key 15", false));
    p.addParam(mpc::boolParam("sk16", "Song Key 16", false));
    p.addParam(mpc::choiceParam("part", "Part", {"Synth 1", "Synth 2", "Synth 3", "Synth 4", "Noise 1", "Noise 2", "Closed Hat", "Open Hat", "Crash", "Hand Clap", "Accent"}, 0));
    p.addParam(mpc::boolParam("solo", "Solo", false));
    p.addParam(mpc::boolParam("mutek", "Mute Keys", false));
    p.addParam(mpc::floatParam("e_pitch", "Part Pitch", 0.0, 100.0, 50.0, "", 0));
    p.addParam(mpc::floatParam("e_depth", "Part Mod Depth", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("e_speed", "Part Mod Speed", 0.0, 100.0, 40.0, "", 0));
    p.addParam(mpc::choiceParam("e_type", "Part Mod Type", {"Saw Down", "Square", "Triangle", "S & H", "Noise", "Envelope"}, 5));
    p.addParam(mpc::floatParam("e_decay", "Part Decay", 0.0, 100.0, 40.0, "", 0));
    p.addParam(mpc::floatParam("e_level", "Part Level", 0.0, 100.0, 75.0, "", 0));
    p.addParam(mpc::floatParam("e_pan", "Part Pan", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("e_boost", "Part Low Boost", 0.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::intParam("e_len", "Part Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("e_mute", "Part Mute", false));
    p.addParam(mpc::choiceParam("lane", "Lane", {"Level", "Pitch", "Roll", "Chance", "Pitch", "Mod Depth", "Mod Speed", "Mod Type", "Decay", "Level", "Pan", "Low Boost", "Delay Depth", "Delay Time"}, 0));
    p.addParam(mpc::boolParam("kw", "Wave Key", false));
    p.addParam(mpc::boolParam("km", "Motion Key", false));
    p.addParam(mpc::boolParam("kd", "Delay Type Key", false));
    p.addParam(mpc::boolParam("prev", "Part Before", false));
    p.addParam(mpc::boolParam("next", "Part After", false));
    p.addParam(mpc::boolParam("st1", "Step 1", false));
    p.addParam(mpc::boolParam("st2", "Step 2", false));
    p.addParam(mpc::boolParam("st3", "Step 3", false));
    p.addParam(mpc::boolParam("st4", "Step 4", false));
    p.addParam(mpc::boolParam("st5", "Step 5", false));
    p.addParam(mpc::boolParam("st6", "Step 6", false));
    p.addParam(mpc::boolParam("st7", "Step 7", false));
    p.addParam(mpc::boolParam("st8", "Step 8", false));
    p.addParam(mpc::boolParam("st9", "Step 9", false));
    p.addParam(mpc::boolParam("st10", "Step 10", false));
    p.addParam(mpc::boolParam("st11", "Step 11", false));
    p.addParam(mpc::boolParam("st12", "Step 12", false));
    p.addParam(mpc::boolParam("st13", "Step 13", false));
    p.addParam(mpc::boolParam("st14", "Step 14", false));
    p.addParam(mpc::boolParam("st15", "Step 15", false));
    p.addParam(mpc::boolParam("st16", "Step 16", false));
    p.addParam(mpc::floatParam("f1", "Fader 1", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f2", "Fader 2", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f3", "Fader 3", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f4", "Fader 4", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f5", "Fader 5", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f6", "Fader 6", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f7", "Fader 7", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f8", "Fader 8", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f9", "Fader 9", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f10", "Fader 10", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f11", "Fader 11", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f12", "Fader 12", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f13", "Fader 13", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f14", "Fader 14", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f15", "Fader 15", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("f16", "Fader 16", 0.0, 1.0, 0.0, "", 0));
    p.addParam(mpc::boolParam("pk1", "Part Key 1", false));
    p.addParam(mpc::boolParam("pk2", "Part Key 2", false));
    p.addParam(mpc::boolParam("pk3", "Part Key 3", false));
    p.addParam(mpc::boolParam("pk4", "Part Key 4", false));
    p.addParam(mpc::boolParam("pk5", "Part Key 5", false));
    p.addParam(mpc::boolParam("pk6", "Part Key 6", false));
    p.addParam(mpc::boolParam("pk7", "Part Key 7", false));
    p.addParam(mpc::boolParam("pk8", "Part Key 8", false));
    p.addParam(mpc::boolParam("pk9", "Part Key 9", false));
    p.addParam(mpc::boolParam("pk10", "Part Key 10", false));
    p.addParam(mpc::boolParam("pk11", "Part Key 11", false));
    p.addParam(mpc::boolParam("pk12", "Part Key 12", false));
    p.addParam(mpc::boolParam("pk13", "Part Key 13", false));
    p.addParam(mpc::boolParam("pk14", "Part Key 14", false));
    p.addParam(mpc::boolParam("pk15", "Part Key 15", false));
    p.addParam(mpc::boolParam("pk16", "Part Key 16", false));
    p.addParam(mpc::floatParam("s1_pitch", "S1 Pitch", 0.0, 100.0, 20.0, "", 0));
    p.addParam(mpc::floatParam("s1_depth", "S1 Mod Depth", -100.0, 100.0, 10.0, "", 0));
    p.addParam(mpc::floatParam("s1_speed", "S1 Mod Speed", 0.0, 100.0, 60.0, "", 0));
    p.addParam(mpc::choiceParam("s1_type", "S1 Mod Type", {"Saw Down", "Square", "Triangle", "S & H", "Noise", "Envelope"}, 5));
    p.addParam(mpc::floatParam("s1_decay", "S1 Decay", 0.0, 100.0, 40.0, "", 0));
    p.addParam(mpc::floatParam("s1_level", "S1 Level", 0.0, 100.0, 75.0, "", 0));
    p.addParam(mpc::floatParam("s1_pan", "S1 Pan", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("s1_boost", "S1 Low Boost", 0.0, 100.0, 70.0, "", 0));
    p.addParam(mpc::choiceParam("s1_wave", "S1 Wave", {"Sine", "Triangle"}, 0));
    p.addParam(mpc::choiceParam("s1_mot", "S1 Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("s1_len", "S1 Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("s1_mute", "S1 Mute", false));
    p.addParam(mpc::floatParam("s2_pitch", "S2 Pitch", 0.0, 100.0, 36.0, "", 0));
    p.addParam(mpc::floatParam("s2_depth", "S2 Mod Depth", -100.0, 100.0, 45.0, "", 0));
    p.addParam(mpc::floatParam("s2_speed", "S2 Mod Speed", 0.0, 100.0, 30.0, "", 0));
    p.addParam(mpc::choiceParam("s2_type", "S2 Mod Type", {"Saw Down", "Square", "Triangle", "S & H", "Noise", "Envelope"}, 4));
    p.addParam(mpc::floatParam("s2_decay", "S2 Decay", 0.0, 100.0, 28.0, "", 0));
    p.addParam(mpc::floatParam("s2_level", "S2 Level", 0.0, 100.0, 75.0, "", 0));
    p.addParam(mpc::floatParam("s2_pan", "S2 Pan", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("s2_boost", "S2 Low Boost", 0.0, 100.0, 20.0, "", 0));
    p.addParam(mpc::choiceParam("s2_wave", "S2 Wave", {"Sine", "Triangle"}, 0));
    p.addParam(mpc::choiceParam("s2_mot", "S2 Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("s2_len", "S2 Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("s2_mute", "S2 Mute", false));
    p.addParam(mpc::floatParam("s3_pitch", "S3 Pitch", 0.0, 100.0, 28.0, "", 0));
    p.addParam(mpc::floatParam("s3_depth", "S3 Mod Depth", -100.0, 100.0, 12.0, "", 0));
    p.addParam(mpc::floatParam("s3_speed", "S3 Mod Speed", 0.0, 100.0, 35.0, "", 0));
    p.addParam(mpc::choiceParam("s3_type", "S3 Mod Type", {"Saw Down", "Square", "Triangle", "S & H", "Noise", "Envelope"}, 5));
    p.addParam(mpc::floatParam("s3_decay", "S3 Decay", 0.0, 100.0, 50.0, "", 0));
    p.addParam(mpc::floatParam("s3_level", "S3 Level", 0.0, 100.0, 75.0, "", 0));
    p.addParam(mpc::floatParam("s3_pan", "S3 Pan", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("s3_boost", "S3 Low Boost", 0.0, 100.0, 30.0, "", 0));
    p.addParam(mpc::choiceParam("s3_wave", "S3 Wave", {"Sine", "Triangle"}, 0));
    p.addParam(mpc::choiceParam("s3_mot", "S3 Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("s3_len", "S3 Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("s3_mute", "S3 Mute", false));
    p.addParam(mpc::floatParam("s4_pitch", "S4 Pitch", 0.0, 100.0, 48.0, "", 0));
    p.addParam(mpc::floatParam("s4_depth", "S4 Mod Depth", -100.0, 100.0, 20.0, "", 0));
    p.addParam(mpc::floatParam("s4_speed", "S4 Mod Speed", 0.0, 100.0, 62.0, "", 0));
    p.addParam(mpc::choiceParam("s4_type", "S4 Mod Type", {"Saw Down", "Square", "Triangle", "S & H", "Noise", "Envelope"}, 2));
    p.addParam(mpc::floatParam("s4_decay", "S4 Decay", 0.0, 100.0, 36.0, "", 0));
    p.addParam(mpc::floatParam("s4_level", "S4 Level", 0.0, 100.0, 75.0, "", 0));
    p.addParam(mpc::floatParam("s4_pan", "S4 Pan", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("s4_boost", "S4 Low Boost", 0.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::choiceParam("s4_wave", "S4 Wave", {"Sine", "Triangle"}, 0));
    p.addParam(mpc::choiceParam("s4_mot", "S4 Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("s4_len", "S4 Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("s4_mute", "S4 Mute", false));
    p.addParam(mpc::floatParam("n1_pitch", "N1 Pitch", 0.0, 100.0, 72.0, "", 0));
    p.addParam(mpc::floatParam("n1_depth", "N1 Mod Depth", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("n1_speed", "N1 Mod Speed", 0.0, 100.0, 40.0, "", 0));
    p.addParam(mpc::choiceParam("n1_type", "N1 Mod Type", {"Saw Down", "Square", "Triangle", "S & H", "Noise", "Envelope"}, 5));
    p.addParam(mpc::floatParam("n1_decay", "N1 Decay", 0.0, 100.0, 13.0, "", 0));
    p.addParam(mpc::floatParam("n1_level", "N1 Level", 0.0, 100.0, 75.0, "", 0));
    p.addParam(mpc::floatParam("n1_pan", "N1 Pan", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("n1_boost", "N1 Low Boost", 0.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::choiceParam("n1_wave", "N1 Wave", {"White", "Pink", "Metal", "Crackle"}, 0));
    p.addParam(mpc::choiceParam("n1_mot", "N1 Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("n1_len", "N1 Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("n1_mute", "N1 Mute", false));
    p.addParam(mpc::floatParam("n2_pitch", "N2 Pitch", 0.0, 100.0, 50.0, "", 0));
    p.addParam(mpc::floatParam("n2_depth", "N2 Mod Depth", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("n2_speed", "N2 Mod Speed", 0.0, 100.0, 40.0, "", 0));
    p.addParam(mpc::choiceParam("n2_type", "N2 Mod Type", {"Saw Down", "Square", "Triangle", "S & H", "Noise", "Envelope"}, 5));
    p.addParam(mpc::floatParam("n2_decay", "N2 Decay", 0.0, 100.0, 20.0, "", 0));
    p.addParam(mpc::floatParam("n2_level", "N2 Level", 0.0, 100.0, 75.0, "", 0));
    p.addParam(mpc::floatParam("n2_pan", "N2 Pan", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("n2_boost", "N2 Low Boost", 0.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::choiceParam("n2_wave", "N2 Wave", {"White", "Pink", "Metal", "Crackle"}, 0));
    p.addParam(mpc::choiceParam("n2_mot", "N2 Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("n2_len", "N2 Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("n2_mute", "N2 Mute", false));
    p.addParam(mpc::floatParam("ch_pitch", "CH Pitch", 0.0, 100.0, 50.0, "", 0));
    p.addParam(mpc::floatParam("ch_depth", "CH Mod Depth", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("ch_speed", "CH Mod Speed", 0.0, 100.0, 40.0, "", 0));
    p.addParam(mpc::choiceParam("ch_type", "CH Mod Type", {"Saw Down", "Square", "Triangle", "S & H", "Noise", "Envelope"}, 5));
    p.addParam(mpc::floatParam("ch_decay", "CH Decay", 0.0, 100.0, 30.0, "", 0));
    p.addParam(mpc::floatParam("ch_level", "CH Level", 0.0, 100.0, 75.0, "", 0));
    p.addParam(mpc::floatParam("ch_pan", "CH Pan", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("ch_boost", "CH Low Boost", 0.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::choiceParam("ch_wave", "CH Wave", {"Steel", "Dust", "Tin", "Wire"}, 0));
    p.addParam(mpc::choiceParam("ch_mot", "CH Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("ch_len", "CH Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("ch_mute", "CH Mute", false));
    p.addParam(mpc::floatParam("oh_pitch", "OH Pitch", 0.0, 100.0, 50.0, "", 0));
    p.addParam(mpc::floatParam("oh_depth", "OH Mod Depth", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("oh_speed", "OH Mod Speed", 0.0, 100.0, 40.0, "", 0));
    p.addParam(mpc::choiceParam("oh_type", "OH Mod Type", {"Saw Down", "Square", "Triangle", "S & H", "Noise", "Envelope"}, 5));
    p.addParam(mpc::floatParam("oh_decay", "OH Decay", 0.0, 100.0, 45.0, "", 0));
    p.addParam(mpc::floatParam("oh_level", "OH Level", 0.0, 100.0, 75.0, "", 0));
    p.addParam(mpc::floatParam("oh_pan", "OH Pan", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("oh_boost", "OH Low Boost", 0.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::choiceParam("oh_wave", "OH Wave", {"Steel", "Dust", "Tin", "Wire"}, 0));
    p.addParam(mpc::choiceParam("oh_mot", "OH Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("oh_len", "OH Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("oh_mute", "OH Mute", false));
    p.addParam(mpc::floatParam("cr_pitch", "CR Pitch", 0.0, 100.0, 50.0, "", 0));
    p.addParam(mpc::floatParam("cr_depth", "CR Mod Depth", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("cr_speed", "CR Mod Speed", 0.0, 100.0, 40.0, "", 0));
    p.addParam(mpc::choiceParam("cr_type", "CR Mod Type", {"Saw Down", "Square", "Triangle", "S & H", "Noise", "Envelope"}, 5));
    p.addParam(mpc::floatParam("cr_decay", "CR Decay", 0.0, 100.0, 55.0, "", 0));
    p.addParam(mpc::floatParam("cr_level", "CR Level", 0.0, 100.0, 75.0, "", 0));
    p.addParam(mpc::floatParam("cr_pan", "CR Pan", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("cr_boost", "CR Low Boost", 0.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::choiceParam("cr_wave", "CR Wave", {"Bright", "Dark", "Trash", "Gong"}, 0));
    p.addParam(mpc::choiceParam("cr_mot", "CR Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("cr_len", "CR Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("cr_mute", "CR Mute", false));
    p.addParam(mpc::floatParam("cp_pitch", "CP Pitch", 0.0, 100.0, 50.0, "", 0));
    p.addParam(mpc::floatParam("cp_depth", "CP Mod Depth", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("cp_speed", "CP Mod Speed", 0.0, 100.0, 40.0, "", 0));
    p.addParam(mpc::choiceParam("cp_type", "CP Mod Type", {"Saw Down", "Square", "Triangle", "S & H", "Noise", "Envelope"}, 5));
    p.addParam(mpc::floatParam("cp_decay", "CP Decay", 0.0, 100.0, 40.0, "", 0));
    p.addParam(mpc::floatParam("cp_level", "CP Level", 0.0, 100.0, 75.0, "", 0));
    p.addParam(mpc::floatParam("cp_pan", "CP Pan", -100.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::floatParam("cp_boost", "CP Low Boost", 0.0, 100.0, 0.0, "", 0));
    p.addParam(mpc::choiceParam("cp_wave", "CP Wave", {"Room", "Tight", "Snap", "Crowd"}, 0));
    p.addParam(mpc::choiceParam("cp_mot", "CP Motion Seq", {"Off", "Smooth", "Trig Hold"}, 0));
    p.addParam(mpc::intParam("cp_len", "CP Last Step", 1, 64, 16));
    p.addParam(mpc::boolParam("cp_mute", "CP Mute", false));
    p.addParam(mpc::boolParam("ac_mute", "Accent Mute", false));
    p.addParam(mpc::boolParam("g1_1", "S1 Grid 1", false));
    p.addParam(mpc::boolParam("g1_2", "S1 Grid 2", false));
    p.addParam(mpc::boolParam("g1_3", "S1 Grid 3", false));
    p.addParam(mpc::boolParam("g1_4", "S1 Grid 4", false));
    p.addParam(mpc::boolParam("g1_5", "S1 Grid 5", false));
    p.addParam(mpc::boolParam("g1_6", "S1 Grid 6", false));
    p.addParam(mpc::boolParam("g1_7", "S1 Grid 7", false));
    p.addParam(mpc::boolParam("g1_8", "S1 Grid 8", false));
    p.addParam(mpc::boolParam("g1_9", "S1 Grid 9", false));
    p.addParam(mpc::boolParam("g1_10", "S1 Grid 10", false));
    p.addParam(mpc::boolParam("g1_11", "S1 Grid 11", false));
    p.addParam(mpc::boolParam("g1_12", "S1 Grid 12", false));
    p.addParam(mpc::boolParam("g1_13", "S1 Grid 13", false));
    p.addParam(mpc::boolParam("g1_14", "S1 Grid 14", false));
    p.addParam(mpc::boolParam("g1_15", "S1 Grid 15", false));
    p.addParam(mpc::boolParam("g1_16", "S1 Grid 16", false));
    p.addParam(mpc::boolParam("g2_1", "S2 Grid 1", false));
    p.addParam(mpc::boolParam("g2_2", "S2 Grid 2", false));
    p.addParam(mpc::boolParam("g2_3", "S2 Grid 3", false));
    p.addParam(mpc::boolParam("g2_4", "S2 Grid 4", false));
    p.addParam(mpc::boolParam("g2_5", "S2 Grid 5", false));
    p.addParam(mpc::boolParam("g2_6", "S2 Grid 6", false));
    p.addParam(mpc::boolParam("g2_7", "S2 Grid 7", false));
    p.addParam(mpc::boolParam("g2_8", "S2 Grid 8", false));
    p.addParam(mpc::boolParam("g2_9", "S2 Grid 9", false));
    p.addParam(mpc::boolParam("g2_10", "S2 Grid 10", false));
    p.addParam(mpc::boolParam("g2_11", "S2 Grid 11", false));
    p.addParam(mpc::boolParam("g2_12", "S2 Grid 12", false));
    p.addParam(mpc::boolParam("g2_13", "S2 Grid 13", false));
    p.addParam(mpc::boolParam("g2_14", "S2 Grid 14", false));
    p.addParam(mpc::boolParam("g2_15", "S2 Grid 15", false));
    p.addParam(mpc::boolParam("g2_16", "S2 Grid 16", false));
    p.addParam(mpc::boolParam("g3_1", "S3 Grid 1", false));
    p.addParam(mpc::boolParam("g3_2", "S3 Grid 2", false));
    p.addParam(mpc::boolParam("g3_3", "S3 Grid 3", false));
    p.addParam(mpc::boolParam("g3_4", "S3 Grid 4", false));
    p.addParam(mpc::boolParam("g3_5", "S3 Grid 5", false));
    p.addParam(mpc::boolParam("g3_6", "S3 Grid 6", false));
    p.addParam(mpc::boolParam("g3_7", "S3 Grid 7", false));
    p.addParam(mpc::boolParam("g3_8", "S3 Grid 8", false));
    p.addParam(mpc::boolParam("g3_9", "S3 Grid 9", false));
    p.addParam(mpc::boolParam("g3_10", "S3 Grid 10", false));
    p.addParam(mpc::boolParam("g3_11", "S3 Grid 11", false));
    p.addParam(mpc::boolParam("g3_12", "S3 Grid 12", false));
    p.addParam(mpc::boolParam("g3_13", "S3 Grid 13", false));
    p.addParam(mpc::boolParam("g3_14", "S3 Grid 14", false));
    p.addParam(mpc::boolParam("g3_15", "S3 Grid 15", false));
    p.addParam(mpc::boolParam("g3_16", "S3 Grid 16", false));
    p.addParam(mpc::boolParam("g4_1", "S4 Grid 1", false));
    p.addParam(mpc::boolParam("g4_2", "S4 Grid 2", false));
    p.addParam(mpc::boolParam("g4_3", "S4 Grid 3", false));
    p.addParam(mpc::boolParam("g4_4", "S4 Grid 4", false));
    p.addParam(mpc::boolParam("g4_5", "S4 Grid 5", false));
    p.addParam(mpc::boolParam("g4_6", "S4 Grid 6", false));
    p.addParam(mpc::boolParam("g4_7", "S4 Grid 7", false));
    p.addParam(mpc::boolParam("g4_8", "S4 Grid 8", false));
    p.addParam(mpc::boolParam("g4_9", "S4 Grid 9", false));
    p.addParam(mpc::boolParam("g4_10", "S4 Grid 10", false));
    p.addParam(mpc::boolParam("g4_11", "S4 Grid 11", false));
    p.addParam(mpc::boolParam("g4_12", "S4 Grid 12", false));
    p.addParam(mpc::boolParam("g4_13", "S4 Grid 13", false));
    p.addParam(mpc::boolParam("g4_14", "S4 Grid 14", false));
    p.addParam(mpc::boolParam("g4_15", "S4 Grid 15", false));
    p.addParam(mpc::boolParam("g4_16", "S4 Grid 16", false));
    p.addParam(mpc::boolParam("g5_1", "N1 Grid 1", false));
    p.addParam(mpc::boolParam("g5_2", "N1 Grid 2", false));
    p.addParam(mpc::boolParam("g5_3", "N1 Grid 3", false));
    p.addParam(mpc::boolParam("g5_4", "N1 Grid 4", false));
    p.addParam(mpc::boolParam("g5_5", "N1 Grid 5", false));
    p.addParam(mpc::boolParam("g5_6", "N1 Grid 6", false));
    p.addParam(mpc::boolParam("g5_7", "N1 Grid 7", false));
    p.addParam(mpc::boolParam("g5_8", "N1 Grid 8", false));
    p.addParam(mpc::boolParam("g5_9", "N1 Grid 9", false));
    p.addParam(mpc::boolParam("g5_10", "N1 Grid 10", false));
    p.addParam(mpc::boolParam("g5_11", "N1 Grid 11", false));
    p.addParam(mpc::boolParam("g5_12", "N1 Grid 12", false));
    p.addParam(mpc::boolParam("g5_13", "N1 Grid 13", false));
    p.addParam(mpc::boolParam("g5_14", "N1 Grid 14", false));
    p.addParam(mpc::boolParam("g5_15", "N1 Grid 15", false));
    p.addParam(mpc::boolParam("g5_16", "N1 Grid 16", false));
    p.addParam(mpc::boolParam("g6_1", "N2 Grid 1", false));
    p.addParam(mpc::boolParam("g6_2", "N2 Grid 2", false));
    p.addParam(mpc::boolParam("g6_3", "N2 Grid 3", false));
    p.addParam(mpc::boolParam("g6_4", "N2 Grid 4", false));
    p.addParam(mpc::boolParam("g6_5", "N2 Grid 5", false));
    p.addParam(mpc::boolParam("g6_6", "N2 Grid 6", false));
    p.addParam(mpc::boolParam("g6_7", "N2 Grid 7", false));
    p.addParam(mpc::boolParam("g6_8", "N2 Grid 8", false));
    p.addParam(mpc::boolParam("g6_9", "N2 Grid 9", false));
    p.addParam(mpc::boolParam("g6_10", "N2 Grid 10", false));
    p.addParam(mpc::boolParam("g6_11", "N2 Grid 11", false));
    p.addParam(mpc::boolParam("g6_12", "N2 Grid 12", false));
    p.addParam(mpc::boolParam("g6_13", "N2 Grid 13", false));
    p.addParam(mpc::boolParam("g6_14", "N2 Grid 14", false));
    p.addParam(mpc::boolParam("g6_15", "N2 Grid 15", false));
    p.addParam(mpc::boolParam("g6_16", "N2 Grid 16", false));
    p.addParam(mpc::boolParam("g7_1", "CH Grid 1", false));
    p.addParam(mpc::boolParam("g7_2", "CH Grid 2", false));
    p.addParam(mpc::boolParam("g7_3", "CH Grid 3", false));
    p.addParam(mpc::boolParam("g7_4", "CH Grid 4", false));
    p.addParam(mpc::boolParam("g7_5", "CH Grid 5", false));
    p.addParam(mpc::boolParam("g7_6", "CH Grid 6", false));
    p.addParam(mpc::boolParam("g7_7", "CH Grid 7", false));
    p.addParam(mpc::boolParam("g7_8", "CH Grid 8", false));
    p.addParam(mpc::boolParam("g7_9", "CH Grid 9", false));
    p.addParam(mpc::boolParam("g7_10", "CH Grid 10", false));
    p.addParam(mpc::boolParam("g7_11", "CH Grid 11", false));
    p.addParam(mpc::boolParam("g7_12", "CH Grid 12", false));
    p.addParam(mpc::boolParam("g7_13", "CH Grid 13", false));
    p.addParam(mpc::boolParam("g7_14", "CH Grid 14", false));
    p.addParam(mpc::boolParam("g7_15", "CH Grid 15", false));
    p.addParam(mpc::boolParam("g7_16", "CH Grid 16", false));
    p.addParam(mpc::boolParam("g8_1", "OH Grid 1", false));
    p.addParam(mpc::boolParam("g8_2", "OH Grid 2", false));
    p.addParam(mpc::boolParam("g8_3", "OH Grid 3", false));
    p.addParam(mpc::boolParam("g8_4", "OH Grid 4", false));
    p.addParam(mpc::boolParam("g8_5", "OH Grid 5", false));
    p.addParam(mpc::boolParam("g8_6", "OH Grid 6", false));
    p.addParam(mpc::boolParam("g8_7", "OH Grid 7", false));
    p.addParam(mpc::boolParam("g8_8", "OH Grid 8", false));
    p.addParam(mpc::boolParam("g8_9", "OH Grid 9", false));
    p.addParam(mpc::boolParam("g8_10", "OH Grid 10", false));
    p.addParam(mpc::boolParam("g8_11", "OH Grid 11", false));
    p.addParam(mpc::boolParam("g8_12", "OH Grid 12", false));
    p.addParam(mpc::boolParam("g8_13", "OH Grid 13", false));
    p.addParam(mpc::boolParam("g8_14", "OH Grid 14", false));
    p.addParam(mpc::boolParam("g8_15", "OH Grid 15", false));
    p.addParam(mpc::boolParam("g8_16", "OH Grid 16", false));
    p.addParam(mpc::boolParam("g9_1", "CR Grid 1", false));
    p.addParam(mpc::boolParam("g9_2", "CR Grid 2", false));
    p.addParam(mpc::boolParam("g9_3", "CR Grid 3", false));
    p.addParam(mpc::boolParam("g9_4", "CR Grid 4", false));
    p.addParam(mpc::boolParam("g9_5", "CR Grid 5", false));
    p.addParam(mpc::boolParam("g9_6", "CR Grid 6", false));
    p.addParam(mpc::boolParam("g9_7", "CR Grid 7", false));
    p.addParam(mpc::boolParam("g9_8", "CR Grid 8", false));
    p.addParam(mpc::boolParam("g9_9", "CR Grid 9", false));
    p.addParam(mpc::boolParam("g9_10", "CR Grid 10", false));
    p.addParam(mpc::boolParam("g9_11", "CR Grid 11", false));
    p.addParam(mpc::boolParam("g9_12", "CR Grid 12", false));
    p.addParam(mpc::boolParam("g9_13", "CR Grid 13", false));
    p.addParam(mpc::boolParam("g9_14", "CR Grid 14", false));
    p.addParam(mpc::boolParam("g9_15", "CR Grid 15", false));
    p.addParam(mpc::boolParam("g9_16", "CR Grid 16", false));
    p.addParam(mpc::boolParam("g10_1", "CP Grid 1", false));
    p.addParam(mpc::boolParam("g10_2", "CP Grid 2", false));
    p.addParam(mpc::boolParam("g10_3", "CP Grid 3", false));
    p.addParam(mpc::boolParam("g10_4", "CP Grid 4", false));
    p.addParam(mpc::boolParam("g10_5", "CP Grid 5", false));
    p.addParam(mpc::boolParam("g10_6", "CP Grid 6", false));
    p.addParam(mpc::boolParam("g10_7", "CP Grid 7", false));
    p.addParam(mpc::boolParam("g10_8", "CP Grid 8", false));
    p.addParam(mpc::boolParam("g10_9", "CP Grid 9", false));
    p.addParam(mpc::boolParam("g10_10", "CP Grid 10", false));
    p.addParam(mpc::boolParam("g10_11", "CP Grid 11", false));
    p.addParam(mpc::boolParam("g10_12", "CP Grid 12", false));
    p.addParam(mpc::boolParam("g10_13", "CP Grid 13", false));
    p.addParam(mpc::boolParam("g10_14", "CP Grid 14", false));
    p.addParam(mpc::boolParam("g10_15", "CP Grid 15", false));
    p.addParam(mpc::boolParam("g10_16", "CP Grid 16", false));
    p.addParam(mpc::boolParam("g11_1", "AC Grid 1", false));
    p.addParam(mpc::boolParam("g11_2", "AC Grid 2", false));
    p.addParam(mpc::boolParam("g11_3", "AC Grid 3", false));
    p.addParam(mpc::boolParam("g11_4", "AC Grid 4", false));
    p.addParam(mpc::boolParam("g11_5", "AC Grid 5", false));
    p.addParam(mpc::boolParam("g11_6", "AC Grid 6", false));
    p.addParam(mpc::boolParam("g11_7", "AC Grid 7", false));
    p.addParam(mpc::boolParam("g11_8", "AC Grid 8", false));
    p.addParam(mpc::boolParam("g11_9", "AC Grid 9", false));
    p.addParam(mpc::boolParam("g11_10", "AC Grid 10", false));
    p.addParam(mpc::boolParam("g11_11", "AC Grid 11", false));
    p.addParam(mpc::boolParam("g11_12", "AC Grid 12", false));
    p.addParam(mpc::boolParam("g11_13", "AC Grid 13", false));
    p.addParam(mpc::boolParam("g11_14", "AC Grid 14", false));
    p.addParam(mpc::boolParam("g11_15", "AC Grid 15", false));
    p.addParam(mpc::boolParam("g11_16", "AC Grid 16", false));
    { auto q = mpc::intParam("d1", "Digit 1", 0, 42, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("d2", "Digit 2", 0, 42, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("d3", "Digit 3", 0, 42, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("info", "Read-out", 0, 999, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("peak", "Peak", 0, 1, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("beat", "Beat", 0, 1, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("bars", "Bar Lamps", 0, 24, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("wlamp", "Write Lamp", 0, 1, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("orig", "Original Value", 0, 1, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("wl", "Wave Lamps", 0, 40, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("ml", "Motion Lamps", 0, 2, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l1", "Lamp 1", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l2", "Lamp 2", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l3", "Lamp 3", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l4", "Lamp 4", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l5", "Lamp 5", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l6", "Lamp 6", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l7", "Lamp 7", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l8", "Lamp 8", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l9", "Lamp 9", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l10", "Lamp 10", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l11", "Lamp 11", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l12", "Lamp 12", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l13", "Lamp 13", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l14", "Lamp 14", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l15", "Lamp 15", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("l16", "Lamp 16", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl1", "Part Lamp 1", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl2", "Part Lamp 2", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl3", "Part Lamp 3", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl4", "Part Lamp 4", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl5", "Part Lamp 5", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl6", "Part Lamp 6", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl7", "Part Lamp 7", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl8", "Part Lamp 8", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl9", "Part Lamp 9", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl10", "Part Lamp 10", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl11", "Part Lamp 11", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl12", "Part Lamp 12", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl13", "Part Lamp 13", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl14", "Part Lamp 14", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl15", "Part Lamp 15", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pl16", "Part Lamp 16", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl1", "Song Lamp 1", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl2", "Song Lamp 2", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl3", "Song Lamp 3", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl4", "Song Lamp 4", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl5", "Song Lamp 5", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl6", "Song Lamp 6", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl7", "Song Lamp 7", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl8", "Song Lamp 8", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl9", "Song Lamp 9", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl10", "Song Lamp 10", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl11", "Song Lamp 11", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl12", "Song Lamp 12", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl13", "Song Lamp 13", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl14", "Song Lamp 14", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl15", "Song Lamp 15", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("sl16", "Song Lamp 16", 0, 3, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at1", "S1 Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at2", "S2 Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at3", "S3 Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at4", "S4 Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at5", "N1 Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at6", "N2 Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at7", "CH Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at8", "OH Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at9", "CR Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at10", "CP Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("at11", "AC Playhead", 0, 16, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::choiceParam("learn", "Learn", {"Off", "Synth 1", "Synth 2", "Synth 3", "Synth 4", "Noise 1", "Noise 2", "Closed Hat", "Open Hat", "Crash", "Hand Clap", "Reset All"}, 0); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad0", "Pad Synth 1", 0, 128, 36); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad1", "Pad Synth 2", 0, 128, 37); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad2", "Pad Synth 3", 0, 128, 38); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad3", "Pad Synth 4", 0, 128, 39); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad4", "Pad Noise 1", 0, 128, 40); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad5", "Pad Noise 2", 0, 128, 41); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad6", "Pad Closed Hat", 0, 128, 42); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad7", "Pad Open Hat", 0, 128, 43); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad8", "Pad Crash", 0, 128, 44); q.automatable = false; p.addParam(q); }
    { auto q = mpc::intParam("pad9", "Pad Hand Clap", 0, 128, 45); q.automatable = false; p.addParam(q); }
}
}  // namespace td
