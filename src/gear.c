/* Other gear: USB HOST, Just Friends' settings (jf.c does the rest), crow's own four outputs, and MIDI out. These settings are the FM-1's own, not a drone's: kept with
 * the drones (save.c), but for HOST, which is off at every power-on so that a computer always finds the FM-1. Part of unari.c's unit, after jf.c.
 *
 * MIDI out: each string on a channel of its own, because a pure ratio needs pitch bend and a channel has one bend for all its notes. The nearest key, and the bend for
 * what is left, 14 bits over BEND semitones: a hundredth of a cent at 2, a quarter at 48. The synth's bend range has to be the same. It is told (RPN 0) when OUT goes on,
 * and the page says it for those that don't listen. A string that glides past the range gets a new key.
 * The strikes (SEQ) go out too, or alone: A and B on one channel of their own with no bend, each on a note you set, or on its OWN: a drum's in General MIDI, or the key
 * nearest to what rings on SA. As hard as it was struck, whatever LEVEL says: at 0 it is heard from the other gear only.
 * crow: an output has a string's pitch, a volt an octave from C3; its beat, a wave from 0 to 5 V that turns as its petals do and rests at 0 when it is in tune; or a
 * pulse each time it is plucked. Or the strikes, A's or B's: a pulse of 10 ms (S), or a gate as long as NOTE LENGTH (G), whatever LEVEL says. A moving output is sent about 34 times a second, and crow glides between. */
enum { GE_HOST, GE_JF, GE_JLEV, GE_JOCT, GE_JMODE, GE_C1, GE_C2, GE_C3, GE_C4, GE_MIDI, GE_CH, GE_BEND, GE_MMODE, GE_IN1, GE_IN2, GE_KCH, GE_KNA, GE_KNB, GE_KLEN, GE_STAY, GE_N };      /* FIXED: only add to the end */
enum { OUTS = 4, CR_KINDS = 23, CR_HIT = 19, CH_MOST = 11 };
#define W(...) (const char *const[]){__VA_ARGS__}
#define OUT_W W("OFF", "P-A", "P-B", "P-C", "P-D", "P-E", "P-F", "B-A", "B-B", "B-C", "B-D", "B-E", "B-F", "T-A", "T-B", "T-C", "T-D", "T-E", "T-F", "S-A", "S-B", "G-A", "G-B")      /* FIXED: only add to the end */
static const par_t GEP[GE_N] = {
    [GE_HOST] = {"USB HOST", "HOST", 1, 0, F_WORD, W("OFF", "ON")}, [GE_JF] = {"JUST FRIENDS", "JF", 1, 0, F_WORD, W("OFF", "ON")}, [GE_JLEV] = {"JF LEVEL", "LEVL", 20, 16, F_PCT, 0},
    [GE_JOCT] = {"JF OCTAVE", "OCT", 4, 2, F_WORD, W("-2", "-1", "0", "+1", "+2")}, [GE_JMODE] = {"JF MODE", "MODE", 1, 0, F_WORD, W("PLCK", "HOLD")},
    [GE_C1] = {"CROW OUT 1", "OUT1", CR_KINDS - 1, 0, F_WORD, OUT_W}, [GE_C2] = {"CROW OUT 2", "OUT2", CR_KINDS - 1, 0, F_WORD, OUT_W}, [GE_C3] = {"CROW OUT 3", "OUT3", CR_KINDS - 1, 0, F_WORD, OUT_W}, [GE_C4] = {"CROW OUT 4", "OUT4", CR_KINDS - 1, 0, F_WORD, OUT_W},
    [GE_MIDI] = {"MIDI OUT", "MIDI", 3, 0, F_WORD, W("OFF", "STRG", "STRK", "BOTH")}, [GE_CH] = {"FIRST CHANNEL", "CH", CH_MOST - 1, 0, F_WORD, W("1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11")},
    [GE_BEND] = {"BEND RANGE", "BEND", 3, 0, F_WORD, W("2", "12", "24", "48")}, [GE_MMODE] = {"MIDI MODE", "MODE", 1, 1, F_WORD, W("PLCK", "HOLD")},
    [GE_IN1] = {"CROW IN 1", "IN 1", 7, 0, F_WORD, W("OFF", "HIT-A", "HIT-B", "PLUCK", "BEATS", "CUTOFF", "TONE", "PITCH")}, [GE_IN2] = {"CROW IN 2", "IN 2", 7, 0, F_WORD, W("OFF", "HIT-A", "HIT-B", "PLUCK", "BEATS", "CUTOFF", "TONE", "PITCH")},
    [GE_KCH] = {"STRIKE CHANNEL", "CH", 15, 9, F_WORD, W("1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16")}, [GE_KNA] = {"NOTE A", "A", 85, 0, F_NOTE, 0}, [GE_KNB] = {"NOTE B", "B", 85, 0, F_NOTE, 0},
    [GE_KLEN] = {"NOTE LENGTH", "LEN", 7, 1, F_WORD, W(".03S", ".1S", ".25S", ".5S", "1S", "2S", "4S", "8S")}, [GE_STAY] = {"PAGE TIME", "PAGE", 5, 2, F_WORD, W("2.5S", "5S", "8S", "15S", "30S", "NEVER")}};
#undef OUT_W
#undef W
static const char *const H_GE[GE_N] = {
    [GE_HOST] = "THE USB PORT RUNS CROW AND MIDI GEAR. A COMPUTER CAN'T SEE THE FM-1 MEANWHILE. OFF AT EVERY POWER-ON.", [GE_JF] = "THE SIX STRINGS ON ITS SIX VOICES, THROUGH CROW. NEEDS USB HOST.", [GE_JLEV] = "HOW LOUD JUST FRIENDS IS.", [GE_JOCT] = "JUST FRIENDS UP OR DOWN AN OCTAVE OR TWO.",
    [GE_JMODE] = "PLCK: A VOICE SOUNDS AT EACH PLUCK. HOLD: FOR AS LONG AS ITS STRING IS THERE.",
    [GE_C1] = "STRINGS A TO F: P PITCH, B BEAT, T PLUCKS. STRIKES A AND B: S A TRIGGER, G A GATE.", [GE_C2] = "STRINGS A TO F: P PITCH, B BEAT, T PLUCKS. STRIKES A AND B: S A TRIGGER, G A GATE.",
    [GE_C3] = "STRINGS A TO F: P PITCH, B BEAT, T PLUCKS. STRIKES A AND B: S A TRIGGER, G A GATE.", [GE_C4] = "STRINGS A TO F: P PITCH, B BEAT, T PLUCKS. STRIKES A AND B: S A TRIGGER, G A GATE.",
    [GE_MIDI] = "STRG: EACH STRING ON A CHANNEL OF ITS OWN. STRK: THE STRIKES, SET ON MIDI 2. BY USB, OR TO THE GEAR ON THE PORT.", [GE_CH] = "STRING A'S CHANNEL. B TO F ARE THE FIVE AFTER IT.",
    [GE_BEND] = "HOW MANY SEMITONES THE SYNTH BENDS. SET THE SAME THERE, OR IT IS OUT OF TUNE.", [GE_KCH] = "BOTH STRIKES' CHANNEL. DRUMS ARE MOSTLY ON 10. KEEP IT CLEAR OF THE STRINGS' SIX.", [GE_KNA] = "STRIKE A'S NOTE. OWN: THE DRUM'S, OR WHAT RINGS ON SA. LEVEL A AT 0: ONLY MIDI HEARS IT.", [GE_KNB] = "STRIKE B'S NOTE. OWN: THE DRUM'S, OR WHAT RINGS ON SA. LEVEL B AT 0: ONLY MIDI HEARS IT.", [GE_KLEN] = "HOW LONG EACH STRIKE'S NOTE IS HELD, AND ITS GATE FROM CROW.",
    [GE_STAY] = "HOW LONG BEFORE A PAGE GOES BACK TO HOME BY ITSELF. NEVER: IT WAITS FOR YOU.",
    [GE_MMODE] = "PLCK: A NOTE AT EACH PLUCK. HOLD: FOR AS LONG AS THE STRING IS THERE.",
    [GE_IN1] = "A PULSE STRIKES A OR B, OR PLUCKS THE NEXT STRING. A VOLTAGE MOVES BEATS, CUTOFF, TONE OR PITCH.", [GE_IN2] = "A PULSE STRIKES A OR B, OR PLUCKS THE NEXT STRING. A VOLTAGE MOVES BEATS, CUTOFF, TONE OR PITCH."};
static i16 gr_[GE_N];
static u8 usb_n, usb_why; static char usb_name[4][12];        /* what the host found: how many, why nothing (1 a hub, 2 no MIDI, 3 slow, 4 it failed), their names */
static void gear_put(void) { host_on_ = (u8)gr_[GE_HOST]; jf_.on = (u8)gr_[GE_JF]; jf_.level = (u8)gr_[GE_JLEV]; jf_.oct = (signed char)(gr_[GE_JOCT] - 2); jf_.hold = (u8)gr_[GE_JMODE]; }
/* PAGE TIME. It was 8 seconds, for good or 2.5, kept as 0, 1, 2 beside the look: read from there when the gear's part is too old to have it, and written there still, for an older build */
static const float STAY_[6] = {2.5f, 5.0f, 8.0f, 15.0f, 30.0f, 1e9f};
static int stay_old(void) { return gr_[GE_STAY] == 5 ? 1 : gr_[GE_STAY] == 0 ? 2 : 0; }
static void stay_from(int v) { gr_[GE_STAY] = v == 1 ? 5 : v == 2 ? 0 : 2; }
static void gear_init(void) { for (int k = 0; k < GE_N; k++) gr_[k] = GEP[k].def; gear_put(); }

/* ---- crow's outputs ---- */
static const float LEN_[8] = {0.03f, 0.1f, 0.25f, 0.5f, 1.0f, 2.0f, 4.0f, 8.0f};      /* NOTE LENGTH */
static struct { u8 told, seen, len; u32 hit; int last; } cr_[OUTS];         /* each output: what crow has it as, the pluck or the strike it last heard, its gate's length, what was sent, in ten thousandths of a volt */
static u8 cr_t, cr_i;
enum { CR_EVERY = 10 };                                       /* blocks from one output's turn to the next one's: 7 ms, so 29 ms for each */
static char *cr_out(char *b, int o) { b[0] = 0; cat(b, "output["); cati(b, o + 1); return cat(b, "]"); }
static int cr_volts(int kind, int i)                          /* what a pitch or a beat should be now */
{
    float v; const run_t *r = &ru[i];
    if (kind) { if (!sounds_(i)) return 0; v = 2.5f - 2.5f * co_(TWO_PI * (r->turn - (float)(int)r->turn)); return 100 * (int)(v * 100.0f + 0.5f); }
    v = fm_log2f(r->f * (1.0f / 130.8128f)); return lim((int)(v * 10000.0f + (v < 0 ? -0.5f : 0.5f)), -50000, 100000);
}
static void cr_tick(void)
{
    char b[64]; int o;
    if (!crow_here) { for (o = 0; o < OUTS; o++) cr_[o].told = 0; return; }
    for (o = 0; o < OUTS; o++) {
        const int to = host_on_ ? gr_[GE_C1 + o] : 0, hit = to >= CR_HIT, gate = to >= CR_HIT + LANES, kind = hit ? 2 : (to - 1) / STRINGS, i = (to - 1) % STRINGS;
        if (to != cr_[o].told || (gate && cr_[o].len != gr_[GE_KLEN])) {
            if (!crow_up_ && !(crow_up_ = (u8)crow_line("crow.reset()"))) return;
            cr_out(b, o); if (!to) cat(b, ".volts=0"); else if (kind == 2) { cat(b, ".action=pulse("); decimals(b, gate ? (int)(100.0f * LEN_[gr_[GE_KLEN]] + 0.5f) : 1, 100); cat(b, ",5)"); } else cat(b, kind ? ".slew=0.03" : ".slew=0.01");
            if (!crow_line(b)) return;
            cr_[o].told = (u8)to; cr_[o].seen = strk_[i < 0 ? 0 : i]; cr_[o].last = 1 << 30; cr_[o].hit = shown_n; cr_[o].len = (u8)gr_[GE_KLEN];
        }
        if (hit) { int any = 0; for (u32 z = shown_n - cr_[o].hit > SHOWN ? shown_n - SHOWN : cr_[o].hit; z != shown_n; z++) any |= shown_[z % SHOWN].lane == (to - CR_HIT) % LANES; if (!any || (cat(cr_out(b, o), "()"), crow_line(b))) cr_[o].hit = shown_n; continue; }
        if (to && kind == 2 && cr_[o].seen != strk_[i] && (!sounds_(i) || (cat(cr_out(b, o), "()"), crow_line(b)))) cr_[o].seen = strk_[i];
    }
    if (++cr_t < CR_EVERY) return;
    cr_t = 0; o = cr_i; cr_i = (u8)((o + 1) % OUTS);
    { const int to = cr_[o].told, i = (to - 1) % STRINGS; if (!to || to > 2 * STRINGS || (to <= STRINGS && !(ru[i].live && ru[i].f > 0))) return;      /* (a string that has gone leaves its pitch) */
        const int v = cr_volts(to > STRINGS, i); if (v == cr_[o].last) return;
        cat(cr_out(b, o), ".volts="); decimals(b, v, 10000); if (crow_line(b)) cr_[o].last = v; }
}
/* ---- crow's inputs ----
 * An input that strikes or plucks tells of each rise past a volt; one that moves something tells its voltage 50 times a second. crow says it in lines, ^^change(1,1) and
 * ^^stream(2,-0.53), which come in on the USB's interrupt (crow_heard_). A volt is an octave of CUTOFF and of PITCH, a fifth of BEATS' way and a tenth of TONE's, on top of where the knob is */
enum { I_OFF, I_HITA, I_HITB, I_PLUCK, I_BEATS, I_CUT, I_TONE, I_PITCH };
static struct { volatile float v; volatile u8 rose; u8 told, seen; float now, seen_t; } ci_[2]; static char ci_l[32]; static u8 ci_n; static int ci_pl;
static int ci_word(const char *w) { int i = 0; while (w[i]) { if (ci_l[i] != w[i]) return 0; i++; } return i; }
static void crow_heard_(const u8 *b, u32 n)
{
    for (; n--; b++) {
        if (*b != '\n' && *b != '\r') { if (ci_n < sizeof ci_l - 1) ci_l[ci_n++] = (char)*b; else ci_n = sizeof ci_l; continue; }
        if (ci_n && ci_n < sizeof ci_l) { int k, i, neg, dot = 0, any = 0; float v = 0, u = 1; ci_l[ci_n] = 0; k = ci_word("^^stream("); if (!k) k = ci_word("^^change("); i = k ? ci_l[k] - '1' : -1;
            if (i >= 0 && i < 2 && ci_l[k + 1] == ',') { const char *p = ci_l + k + 2; neg = *p == '-'; p += neg; for (; (*p >= '0' && *p <= '9') || *p == '.'; p++) { if (*p == '.') { dot++; continue; } any = 1; if (dot) v += (float)(*p - '0') * (u *= 0.1f); else v = v * 10.0f + (float)(*p - '0'); }
                if (*p == 'e') { v = 0; while (*p && *p != ')') p++; }      /* (a tiny one: 1.2e-05) */
                if (any && dot < 2 && *p == ')') { if (ci_l[2] == 's') ci_[i].v = v > 10.0f ? (neg ? -10.0f : 10.0f) : neg ? -v : v; else if (v > 0) ci_[i].rose++; } } }
        ci_n = 0; }
}
static void ci_tick(void)
{
    char b[48];
    for (int i = 0; i < 2; i++) {
        const int to = host_on_ ? gr_[GE_IN1 + i] : 0, cv = ci_[i].told >= I_BEATS; float want;
        if (!crow_here) { ci_[i].told = 0; ci_[i].v = 0; ci_[i].seen = ci_[i].rose; }
        else if (to != ci_[i].told && (crow_up_ || (crow_up_ = (u8)crow_line("crow.reset()")))) {
            b[0] = 0; cat(b, "input["); cati(b, i + 1); cat(b, "].mode("); cat(b, !to ? "'none')" : to < I_BEATS ? "'change',1,0.1,'rising')" : "'stream',0.02)");
            if (crow_line(b)) { ci_[i].told = (u8)to; ci_[i].v = 0; ci_[i].seen = ci_[i].rose; } }
        want = cv ? ci_[i].v : 0; ci_[i].now += (want - ci_[i].now) * 0.06f; if (fm_fabsf(want - ci_[i].now) < 0.0005f) ci_[i].now = want;      /* 12 ms: from one line to the next without a step */
        if (ci_[i].seen_t < 9) ci_[i].seen_t += (float)BLOCK / SR;
        if (ci_[i].seen == ci_[i].rose) continue;
        ci_[i].seen_t = 0; ci_[i].seen = ci_[i].rose; if (to == I_HITA || to == I_HITB) strike(to - I_HITA, 0.9f, 1.0f);
        if (to == I_PLUCK) for (int k = 0; k < STRINGS; k++) { ci_pl = (ci_pl + 1) % STRINGS; if (st.on[ci_pl] && !ru[ci_pl].temp) { pluck(ci_pl, 0.85f); break; } }
    }
}
static void ci_push(void)                                     /* onto the settings as they sound (panel.c's pushed) */
{
    static const u8 G_[8] = {[I_BEATS] = G_BEATS, [I_CUT] = G_CUT, [I_TONE] = G_TONE, [I_PITCH] = G_PITCH}, A_[8] = {[I_BEATS] = 4, [I_CUT] = 6, [I_TONE] = 2, [I_PITCH] = 24};
    for (int i = 0; i < 2; i++) { const int to = ci_[i].told; if (to < I_BEATS || ci_[i].now == 0) continue; float *g = &ge[G_[to]]; *g += ci_[i].now * (float)A_[to]; if (to == I_PITCH) { *g = clampf(*g, -96.0f, 144.0f); continue; } if (*g < 0) *g = 0; if (*g > (float)GP[G_[to]].max) *g = GP[G_[to]].max; }
}
/* ---- MIDI out ---- */
#ifndef UN_DEVICE
static u8 heard_b[64];
EXPORT(crow_say_buf) void *crow_say_buf(void) { return heard_b; }
EXPORT(crow_say) void crow_say(int n) { crow_heard_(heard_b, (u32)lim(n, 0, 64)); }
static u32 wire_[256]; static u32 wired_;                     /* what went out, for whoever asks: status, a, b, from the lowest byte */
#define UN_SEND(st, a, b) (wire_[wired_++ & 255u] = (u32)(st) | (u32)(a) << 8 | (u32)(b) << 16)
EXPORT(wire) u32 *wire(void) { return wire_; }
EXPORT(wired) u32 wired(void) { return wired_; }
#endif
static struct { u8 on, note, seen; int bend; } md_[STRINGS];
static u8 md_up, md_ch, md_rng, md_host, md_t, md_i; static int md_wait;      /* md_up: how many channels have been told their range; the three as they were told; md_wait: blocks */
enum { MD_EVERY = 5 };                                        /* blocks from one string's turn to the next one's: 22 ms for each */
static const u8 BEND_[4] = {2, 12, 24, 48};
static void md_off(int i) { if (md_[i].on) UN_SEND(0x80 | (md_ch + i), md_[i].note, 0); md_[i].on = 0; }
static void md_bend(int i, int v) { if (v == md_[i].bend) return; UN_SEND(0xE0 | (md_ch + i), v & 127, v >> 7); md_[i].bend = v; }
static float md_pitch(int i) { return 69.0f + 12.0f * fm_log2f(ru[i].f * (1.0f / 440.0f)); }
static int md_bent(float p, int note) { return lim((int)(8192.5f + (p - (float)note) * 8192.0f / (float)md_rng), 0, 16383); }
static void md_strike(int i)
{
    const float p = md_pitch(i); const int n = lim((int)(p + 0.5f), 0, 127), v = 1 + (int)(126.0f * fm_sqrtf(k20((float)st.s[i][S_LEVEL])) * (gr_[GE_MMODE] ? 0.85f : 0.25f + 0.75f * ru[i].hit));
    md_off(i); md_bend(i, md_bent(p, n)); UN_SEND(0x90 | (md_ch + i), n, lim(v, 1, 127)); md_[i].on = 1; md_[i].note = (u8)n;      /* (the bend first, or the note starts out of tune) */
}
static void md_tick(void)
{
    const int on = gr_[GE_MIDI] & 1, ch0 = gr_[GE_CH], rng = BEND_[gr_[GE_BEND]]; int i;
    if (md_wait) md_wait--;
    if (md_up && (!on || ch0 != md_ch || rng != md_rng || host_on_ != md_host)) {
        for (i = 0; i < STRINGS; i++) { md_off(i); if (i < md_up) md_bend(i, 8192); }
        md_wait = host_on_ != md_host ? 1100 : 12; md_up = 0;         /* (USB HOST turning: 0.8 s) */
    }
    if (!on || md_wait) return;
    if (md_up < STRINGS) {                                    /* a channel at a time: its bend range, by RPN 0, and the bend in the middle */
        i = md_up++; md_ch = (u8)ch0; md_rng = (u8)rng; md_host = host_on_; md_[i].bend = -1; md_[i].seen = strk_[i];
        UN_SEND(0xB0 | (ch0 + i), 101, 0); UN_SEND(0xB0 | (ch0 + i), 100, 0); UN_SEND(0xB0 | (ch0 + i), 6, rng); UN_SEND(0xB0 | (ch0 + i), 38, 0); UN_SEND(0xB0 | (ch0 + i), 101, 127); UN_SEND(0xB0 | (ch0 + i), 100, 127);
        md_bend(i, 8192); md_wait = 8; return; }
    for (i = 0; i < STRINGS; i++) {
        const int hit = md_[i].seen != strk_[i]; md_[i].seen = strk_[i];
        if (!sounds_(i)) md_off(i); else if (gr_[GE_MMODE] ? !md_[i].on || (hit && ru[i].temp) : hit) md_strike(i);
    }
    if (++md_t < MD_EVERY) return;
    md_t = 0; i = md_i; md_i = (u8)((i + 1) % STRINGS); if (!md_[i].on) return;
    { const float p = md_pitch(i), d = p - (float)md_[i].note; if (fm_fabsf(d) > (float)rng) md_strike(i); else md_bend(i, md_bent(p, md_[i].note)); }      /* (past the range: a new key) */
}
/* the strikes' notes: each is let go on the channel it began on, when its time is up */
enum { KNOTES = 12 };
static struct { u8 on, ch, note; int left; } kn_[KNOTES]; static u32 kn_seen; static u8 kn_host, kn_ch; static int kn_wait;
static void kn_off(int q) { if (kn_[q].on) UN_SEND(0x80 | kn_[q].ch, kn_[q].note, 0); kn_[q].on = 0; }
static void kn_all(void) { for (int q = 0; q < KNOTES; q++) kn_off(q); }
static int kn_any(void) { for (int q = 0; q < KNOTES; q++) if (kn_[q].on) return 1; return 0; }
static void kn_tick(void)
{
    const int on = gr_[GE_MIDI] >> 1 & 1;
    if (kn_wait) kn_wait--;
    if (host_on_ != kn_host) { kn_all(); kn_host = host_on_; kn_wait = 1100; }      /* (the port turning, as above) */
    if (!on || gr_[GE_KCH] != kn_ch) kn_all();
    kn_ch = (u8)gr_[GE_KCH];
    for (int q = 0; q < KNOTES; q++) if (kn_[q].on && --kn_[q].left <= 0) kn_off(q);
    if (!on || kn_wait) { kn_seen = shown_n; return; }
    for (; kn_seen != shown_n; kn_seen++) {
        const u32 z = kn_seen % SHOWN; const int set = gr_[GE_KNA + shown_[z].lane], n = set ? 23 + set : shown_[z].key, ch = gr_[GE_KCH]; int best = 0;
        for (int q = 0; q < KNOTES; q++) if (kn_[q].on && kn_[q].note == n && kn_[q].ch == ch) kn_off(q);      /* struck again */
        for (int q = 0; q < KNOTES; q++) { if (!kn_[q].on) { best = q; break; } if (kn_[q].left < kn_[best].left) best = q; }
        kn_off(best); UN_SEND(0x90 | ch, n, lim((int)(127.0f * shown_[z].v + 0.5f), 1, 127)); kn_[best].on = 1; kn_[best].ch = (u8)ch; kn_[best].note = (u8)n; kn_[best].left = (int)(LEN_[gr_[GE_KLEN]] * SR / (float)BLOCK);
    }
}
/* for the app: has the gear on the host still to be told something? Then HOST stays on a moment longer, so nothing is left sounding */
static __attribute__((unused)) int gear_busy(void) { if ((md_up && md_host != host_on_) || (kn_host != host_on_ && kn_any())) return 1; if (!crow_here) return 0; for (int o = 0; o < OUTS; o++) if (cr_[o].told) return 1; if (ci_[0].told || ci_[1].told) return 1; return jf_mode_ || crow_wants_(); }
static void gear_tick(void) { jf_tick(); cr_tick(); ci_tick(); md_tick(); kn_tick(); }
/* for the tests: a setting by its number */
EXPORT(gear_set) void gear_set(int k, int v) { if (k >= 0 && k < GE_N) gr_[k] = (i16)lim(v, 0, GEP[k].max); gear_put(); }
EXPORT(gear_get) int gear_get(int k) { return k >= 0 && k < GE_N ? gr_[k] : -1; }

/* ---- their pages, rows 52 to 107 ---- */
static int crow_word(int y, int c) { const int w = !host_on_ ? 0 : !crow_here ? 1 : 2; cent(y, w == 0 ? "USB HOST IS OFF" : w == 1 ? "NO CROW FOUND" : "CROW IS THERE", w == 2 ? c + 8 : 7); return w == 2; }
static void key_word(char *o, int n) { static const char *const M[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"}; o[0] = 0; cat(o, M[n % 12]); cati(o, n / 12 - 1); }
static void note_word(char *o, float hz) { key_word(o, lim((int)(69.5f + 12.0f * fm_log2f(hz * (1.0f / 440.0f))), 0, 127)); }
static void six(int y, int k)                                 /* the strings in their inks: full where the gear has it sounding, and the note. k: 0 Just Friends, 1 MIDI */
{
    for (int i = 0; i < STRINGS; i++) { const int x = 8 + 20 * i, on = k ? md_[i].on : jv_[i].snd; const char l[2] = {(char)('A' + i), 0}; char o[8]; if (on) tag(x, y, l, i + 1); else text(x, y, l, st.on[i] ? i + 1 : i + 9);
        if (on && ru[i].f > 0) { note_word(o, ru[i].f); text(x + 3 - 3 * slen(o), y + 11, o, i + 1); } }
}
static void gear_page(int k)                                  /* 0 JF, 1 CROW, 2 MIDI, 3 USB, 9 CROW IN, 10 MIDI 2, 11 SETTINGS */
{
    const int c = sel_ + 1; char o[24]; o[0] = 0;
    if (k == 0) { six(58, 0); cent(82, gr_[GE_JF] ? jf_.hold ? "SWITCH: SUSTAIN" : play_ ? "SWITCH: TRANSIENT" : "TRANSIENT. THEN PLAY" : "JF IS OFF", c); (void)crow_word(96, c); }
    if (k == 1) { for (int j = 0; j < OUTS; j++) { const int x = 15 + 30 * j, to = gr_[GE_C1 + j], i = (to - 1) % STRINGS, live = cr_[j].told == to && to; box(x - 5, 88, 11, 1, c + 8); if (!to) continue;
            if (to >= CR_HIT) { const float len = to >= CR_HIT + LANES ? LEN_[gr_[GE_KLEN]] : 0.15f; int lit = 0; for (u32 n = 0; n < SHOWN && n < shown_n; n++) { const u32 z = (shown_n - 1 - n) % SHOWN; if (shown_[z].lane == (to - CR_HIT) % LANES) { lit = (float)(tick_ - shown_[z].at) * (float)BLOCK / SR < (len < 0.15f ? 0.15f : len); break; } }
                if (live && lit) box(x - 5, 58, 11, 30, 7); else for (int y = 58; y < 88; y += 29) box(x - 5, y, 11, 1, c + 8);
                continue; }
            if (to > 2 * STRINGS) { if (live && ru[i].t < 0.15f && sounds_(i)) box(x - 5, 58, 11, 30, i + 1); else for (int y = 58; y < 88; y += 29) box(x - 5, y, 11, 1, i + 9); }
            else { const int v = to > STRINGS ? cr_volts(1, i) * 3 / 5000 : ru[i].f > 0 ? 15 + cr_volts(0, i) * 4 / 10000 : 0; box(x - 5, 88 - lim(v, 1, 32), 11, lim(v, 1, 32), i + 1 + (live ? 0 : 8)); } }
        (void)crow_word(97, c); }
    if (k == 11) { const int v = gr_[GE_STAY]; cent(58, v == 5 ? "A PAGE STAYS" : "A PAGE GOES HOME", c); if (v < 5) { cat(o, "AFTER "); if (v) cati(o, (int)STAY_[v]); else cat(o, "2.5"); cat(o, " SECONDS"); } else cat(o, "UNTIL YOU LEAVE IT"); cent(69, o, c); cent(88, "GLO'S PAGES AND", c + 8); cent(98, "PRESETS ALWAYS STAY", c + 8); }
    if (k == 9) { for (int j = 0; j < 2; j++) { const int x = 5 + 30 * j, to = gr_[GE_IN1 + j], live = to && ci_[j].told == to; for (int y = 56; y < 90; y += 2) { cell(x, y, c + 8); cell(x + 20, y, c + 8); } if (to >= I_BEATS || !to) { for (int q = x; q < x + 21; q += 2) cell(q, 73, c + 8); if (live) { const int v = (int)(ci_[j].now * 3.2f + 32.5f) - 32; box(x + 2, lim(73 - v, 56, 89) - 1, 17, 3, c); } } else if (live && ci_[j].seen_t < 0.15f) box(x + 2, 57, 17, 32, 7); }
        (void)crow_word(97, c); }
    if (k == 10) { const int to = gr_[GE_MIDI], ch = gr_[GE_KCH] + 1, ch0 = gr_[GE_CH] + 1;
        for (int l = 0; l < LANES; l++) { const int x = 30 + 60 * l, set = gr_[GE_KNA + l]; int lit = 0, n = set ? 23 + set : 0; for (u32 j = 0; j < 8 && j < shown_n; j++) { const u32 z = (shown_n - 1 - j) % SHOWN; if (shown_[z].lane != l) continue; if (!n) n = shown_[z].key; lit = to & 2 && (float)(tick_ - shown_[z].at) * (float)BLOCK / SR < 0.15f; break; }
            const char q[2] = {(char)('A' + l), 0}; if (lit) tag(x - 2, 58, q, 7); else text(x - 2, 58, q, to & 2 ? c : c + 8); o[0] = 0; if (n) key_word(o, n); else cat(o, "-"); text(x + 1 - 3 * slen(o), 69, o, to & 2 ? c : c + 8); }
        cent(85, to & 2 ? "PLAY SENDS STRIKES" : "MIDI: STRK OR BOTH", to & 2 ? c : 7); o[0] = 0; if (to == 3 && ch >= ch0 && ch < ch0 + STRINGS) { const char q[2] = {(char)('A' + ch - ch0), 0}; cat(o, "CH "); cati(o, ch); cat(o, " IS STRING "); cat(o, q); cent(97, o, 7); } }
    if (k == 2 && gr_[GE_MIDI] == 2) { six(56, 1); cent(85, "STRIKES ONLY:", c); cent(97, "SEE MIDI 2", c); }
    else if (k == 2) { six(56, 1); cent(80, "ON THE SYNTH, SET", c); cat(o, "BEND RANGE TO "); cati(o, BEND_[gr_[GE_BEND]]); cent(90, o, 7); o[0] = 0; cat(o, "ON CH "); cati(o, gr_[GE_CH] + 1); cat(o, " TO "); cati(o, gr_[GE_CH] + 6); cent(100, o, c); }
    if (k == 3) {
        static const char *const Y_[5] = {"NOTHING THERE YET", "A HUB, NOTHING ON IT", "NOT A MIDI DEVICE", "TOO SLOW A DEVICE", "IT DID NOT ANSWER"};
        if (!host_on_) { cent(58, "THE PORT IS FOR", c); cent(69, "A COMPUTER.", c); cent(85, "ON: FOR CROW", c + 8); cent(96, "AND MIDI GEAR.", c + 8); return; }
        int y = 57; for (int i = 0; i < 4 && i < usb_n; i++, y += 11) cent(y, usb_name[i][0] ? usb_name[i] : "MIDI", c);
        if (crow_here) cent(y, "CROW", 7); else if (!usb_n) cent(70, Y_[usb_why % 5], 7);
    }
}
