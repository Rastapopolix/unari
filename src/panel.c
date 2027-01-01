/* The hands: pages, knobs, buttons, keys, undo, the macros, and what the screen shows. The rules are Reel's, button for button. Part of unari.c's unit.
 * The host calls btn(b, down), key_(k, down), enc(role, steps), panel(seconds), lights(), mix(frames).
 * Buttons: FX SEL ENV LFO EDIT GLO HOME SAVE ARP SEQ PLAY REC OCT- OCT+. Roles: SELECT ALGORITHM PRESETS KNOB 1 .. 4. Key 0 is F3 */
enum { B_FX, B_SEL, B_ENV, B_LFO, B_EDIT, B_GLO, B_HOME, B_SAVE, B_ARP, B_SEQ, B_PLAY, B_REC, B_DN, B_UP };
enum { P_DRONE, P_MIX, P_MIXAD, P_MIXEF, P_STRING, P_STRING2, P_VOICE, P_HARM, P_BUZZ, P_MORPH, P_SWAY, P_SHIM, P_ECHO, P_SPACE, P_TAPE, P_GRIND, P_PLUCK, P_AUTO, P_KEYS, P_RAGA, P_KEYS2, P_LAND, P_JF, P_CROW, P_MIDI, P_USB, P_ABOUT, P_BOOK, P_WHO, P_PRESETS, P_FILTER, P_KA, P_KA2, P_KB, P_KB2, P_ANS, P_TIDE, P_JRNY, P_ALAP, P_CRIN, P_MIDI2, P_SET, P_FILT2, PAGES };      /* (in any order: a button's own come in this one) */
enum { X_LEVEL = 200, X_SLOT = 210, X_LOAD, X_SAVE, X_KIND, X_GROUP, X_GEAR = 300, NONE = -1 };      /* X_GEAR: gear.c's, by their numbers from there */
#define S(k) (100 + (k))
#define E(k) (X_GEAR + (k))
static const struct { const char *name; u8 b; i16 k[4]; } PAGE[PAGES] = {
    [P_DRONE] = {"DRONE", B_HOME, {G_BEATS, G_TONE, G_ECHO, G_REVERB}}, [P_MIX] = {"MIX", B_HOME, {G_STR, G_AIR, G_KEYS, NONE}}, [P_MIXAD] = {"MIX A-D", B_HOME, {X_LEVEL, X_LEVEL + 1, X_LEVEL + 2, X_LEVEL + 3}}, [P_MIXEF] = {"MIX E-F", B_HOME, {X_LEVEL + 4, X_LEVEL + 5, NONE, NONE}},
    [P_STRING] = {"STRING", B_ARP, {S(S_RATIO), S(S_BEAT), S(S_OCT), S(S_LEVEL)}}, [P_STRING2] = {"STRING 2", B_ARP, {S(S_PAN), S(S_ECHO), S(S_REV), S(S_GLIDE)}},
    [P_VOICE] = {"VOICE", B_EDIT, {S(S_SOUND), S(S_TONE), S(S_ATT), S(S_REL)}}, [P_HARM] = {"HARMONICS", B_EDIT, {S(S_LOW), S(S_HIGH), S(S_ODD), S(S_STR)}}, [P_BUZZ] = {"BUZZ", B_EDIT, {S(S_BUZZ), S(S_HGT), S(S_FALL), S(S_AIR)}},
    [P_MORPH] = {"MORPH", B_ENV, {S(S_TO), S(S_AMT), S(S_TIME), G_BREATH}}, [P_SWAY] = {"SWAY", B_LFO, {G_SRATE, G_SDEP, G_SDEST, G_SSPR}}, [P_SHIM] = {"SHIMMER", B_LFO, {G_SHR, G_SHD, NONE, NONE}},
    [P_ECHO] = {"ECHO", B_FX, {G_ETIME, G_EFB, G_ETONE, G_EWOB}}, [P_SPACE] = {"SPACE", B_FX, {G_RDEC, G_RSIZE, G_RDAMP, G_CHO}}, [P_TAPE] = {"TAPE", B_FX, {G_WARP, G_JIT, G_HISS, G_SAT}}, [P_GRIND] = {"GRIND", B_FX, {G_DRIVE, G_GFB, G_MOT, G_MRATE}},
    [P_PLUCK] = {"PLUCK", B_SEQ, {G_CYC, G_ORD, G_LOOSE, G_FORCE}}, [P_AUTO] = {"AUTO", B_SEQ, {G_AUTO, G_EVERY, G_RANGE, G_TIMER}}, [P_KEYS] = {"KEYS", B_SEL, {G_KMODE, G_LIMIT, G_SA, G_FINE}}, [P_RAGA] = {"SCALE", B_SEL, {X_GROUP, G_RAGA, G_TUNING, G_NAMES}}, [P_KEYS2] = {"KEYS 2", B_SEL, {G_LEAD, G_MEEND, G_FLOOR, G_LOCK}},
    [P_LAND] = {"LANDSCAPE", B_GLO, {G_BEATS, G_TONE, G_ECHO, G_REVERB}}, [P_JF] = {"JF", B_GLO, {E(GE_JF), E(GE_JLEV), E(GE_JOCT), E(GE_JMODE)}}, [P_CROW] = {"CROW", B_GLO, {E(GE_C1), E(GE_C2), E(GE_C3), E(GE_C4)}}, [P_MIDI] = {"MIDI", B_GLO, {E(GE_MIDI), E(GE_CH), E(GE_BEND), E(GE_MMODE)}}, [P_USB] = {"USB", B_GLO, {E(GE_HOST), NONE, NONE, NONE}},
    [P_ABOUT] = {"ABOUT", B_GLO, {NONE, NONE, NONE, NONE}}, [P_WHO] = {"THE MARK", B_GLO, {NONE, NONE, NONE, NONE}}, [P_BOOK] = {"MANUAL", B_GLO, {NONE, NONE, NONE, NONE}}, [P_PRESETS] = {"PRESETS", B_SAVE, {X_SLOT, X_LOAD, X_SAVE, X_KIND}}, [P_FILTER] = {"FILTER", B_FX, {G_CUT, G_RES, G_LRATE, G_LDEP}},
    [P_KA] = {"STRIKE A", B_SEQ, {G_KPAT, G_KSND, G_KSPD, G_KLEV}}, [P_KA2] = {"STRIKE A2", B_SEQ, {G_KSTP, G_KHIT, G_KLOO, G_KTONE}}, [P_KB] = {"STRIKE B", B_SEQ, {G_KB, G_KB + 1, G_KB + 2, G_KB + 3}}, [P_KB2] = {"STRIKE B2", B_SEQ, {G_KB + 4, G_KB + 5, G_KB + 6, G_KB + 7}}, [P_ANS] = {"ANSWER", B_SEQ, {G_ANS, G_KECHO, G_KREV, G_KWID}},
    [P_TIDE] = {"TIDE", B_LFO, {G_TIDE, G_TTIME, G_TAT, NONE}}, [P_JRNY] = {"JOURNEY", B_ENV, {G_JRNY, G_JTIME, G_JREST, G_JORD}}, [P_ALAP] = {"ALAP", B_SEL, {G_ALAP, G_APACE, G_ARNGE, G_AREST}}, [P_CRIN] = {"CROW IN", B_GLO, {E(GE_IN1), E(GE_IN2), NONE, NONE}}, [P_MIDI2] = {"MIDI 2", B_GLO, {E(GE_KCH), E(GE_KNA), E(GE_KNB), E(GE_KLEN)}}, [P_SET] = {"SETTINGS", B_GLO, {E(GE_STAY), NONE, NONE, NONE}}, [P_FILT2] = {"FILTER 2", B_FX, {G_SWR, G_SWD, G_SWS, NONE}}};
#undef S
#undef E
static u8 page_, back_ = P_DRONE, last_[14] = {P_ECHO, P_KEYS, P_MORPH, P_SWAY, P_VOICE, P_LAND, P_DRONE, P_PRESETS, P_STRING, P_PLUCK}, down_[14], used_[14], keyd_[27], rec_;
static signed char oct_; static float t_, t_knob = -99, t_page = -99, t_word = -99, t_alone = -99, t_down[14], t_save = -99, t_card = -99, t_init = -99; static int mark_, slot_ = SLOTS; static char word_[12];
static drone_t old_; static u8 has_old, slot_used[SLOTS], due_, dip_; static drone_t slots_[SLOTS]; static int un_key = -9; static float t_un = -99;
static void due(int how) { if (due_ < how) due_ = (u8)how; }      /* something to keep: 1 when it suits, 2 now (save.c) */
static const char *h_t, *h_s;                                 /* the help card, while OCT+ is held */
static float mac[5][4]; static signed char mac_on = -1; static u8 mac_kept;
static const struct { u8 g; signed char d; } MAC[5][4] = {{{G_BEATS, 20}, {G_SDEP, 20}, {G_SHD, 20}, {G_EWOB, 20}}, {{G_DRIVE, 20}, {G_GFB, 20}, {G_MOT, 20}, {G_AIR, 20}}, {{G_REVERB, 20}, {G_RDEC, 12}, {G_ECHO, 20}, {G_EFB, 12}}, {{G_PITCH, -24}, {G_PITCH, 24}, {G_WARP, 20}, {G_JIT, 20}}, {{G_TONE, -14}, {G_ETONE, -14}, {G_REVERB, 12}, {G_HISS, 14}}};
static float t_sclick = -99;
static void say(const char *s) { word_[0] = 0; cat(word_, s); t_word = t_; }
static void no_keys(drone_t *d) { for (int i = 0; i < STRINGS; i++) if (ru[i].temp) d->on[i] = 0; }      /* what a key or ALAP holds for now is no part of the drone */
static void keep_old(int key) { if (key >= 0 && key == un_key && t_ - t_un < 1.2f) { t_un = t_; return; } old_ = st; no_keys(&old_); has_old = 1; un_key = key; t_un = t_; }      /* one step back: a knob's turn is one step */
static int black(int k) { return 0x54A >> ((k + 5) % 12) & 1; }
static int nth(int k) { int n = 0; for (int i = 0; i < k; i++) n += black(i) == black(k); return n; }
static int pages_of(int b, u8 *o) { int n = 0; for (int i = 0; i < PAGES; i++) if (PAGE[i].b == b && i != P_CRIN && i != P_MIDI2 && i != P_SET) { o[n++] = (u8)i; if (i == P_CROW) o[n++] = P_CRIN; if (i == P_MIDI) o[n++] = P_MIDI2; if (i == P_USB) o[n++] = P_SET; } return n; }      /* (CROW IN after CROW, MIDI 2 after MIDI, SETTINGS after USB) */
static void go(int p) { page_ = (u8)p; if (p != P_PRESETS) last_[PAGE[p].b] = (u8)p; t_page = t_; mark_ = 0; }
static int home(void) { return PAGE[page_].b == B_HOME; }
static void touched(void);
static float page_time(void) { return STAY_[gr_[GE_STAY]]; }
static i16 *place(int code) { return code >= X_GEAR ? &gr_[code - X_GEAR] : code >= X_LEVEL && code < X_SLOT ? &st.s[code - X_LEVEL][S_LEVEL] : code >= 100 ? &st.s[sel_][code - 100] : &st.g[code]; }
static const par_t *par(int code) { return code >= X_GEAR ? &GEP[code - X_GEAR] : code >= X_LEVEL && code < X_SLOT ? &SP[S_LEVEL] : code >= 100 ? &SP[code - 100] : &GP[code]; }
static float jr_; static int jfrom_, jto_, jback_ = 1; static u8 jgone_;      /* how long it has rested; the places it goes between; which way BACK goes; it has left the drone it began from */
static int al_s = -1; static float al_t;                      /* ALAP's string, and how long until it does something */
static void load(const drone_t *d) { al_s = -1; al_t = 1.5f; if (jx_ < 1.0f) gone_(); jx_ = jq_ = 1.0f; jr_ = 0; jgone_ = 0; for (int i = 0; i < STRINGS; i++) { ru[i].temp = 0; if (d->on[i] && !st.on[i]) ru[i].t = 99; } st = *d; tm_left = 60.0f * TIMER_[st.g[G_TIMER]]; if (!st.on[sel_]) for (int i = 0; i < STRINGS; i++) if (st.on[i]) { sel_ = (u8)i; break; } }      /* a string that sounds glides to its new pitch: nothing is cut */
static void tuned(int k) { const u8 F[6] = {0, R_PA, R_MA, R_NI, R_SA, st.g[G_RAGA] ? RAGA[st.g[G_RAGA] - 1].first : R_PA}; static const u8 O[4] = {1, 1, 2, 2}; if (!k) return; for (int i = 0; i < 4; i++) { st.s[i][S_RATIO] = i == 1 ? F[k] : R_SA; st.s[i][S_OCT] = O[i]; st.s[i][S_BEAT] = (i16)(i == 3 ? 85 : 80); st.on[i] = 1; } }
static void turn(int code, int d)
{
    const par_t *p = par(code); i16 *v = place(code); int n; keep_old(code + (code >= 100 ? 300 * sel_ : 0));
    if (code == 100 + S_RATIO) { n = *v; for (int i = 0; i < iabs(d); i++) { int m = n; do m += d < 0 ? -1 : 1; while (m >= 0 && m < 19 && !allowed(m)); if (m < 0) { if (st.s[sel_][S_OCT] > 0) { st.s[sel_][S_OCT]--; m = 18; while (!allowed(m)) m--; } else m = n; } if (m > 18) { if (st.s[sel_][S_OCT] < 4) { st.s[sel_][S_OCT]++; m = 0; } else m = n; } n = m; } *v = (i16)n; return; }
    if (code == 100 + S_BEAT) { d *= down_[B_DN] ? 1 : 5; n = lim(*v + d, 0, p->max); if (!down_[B_DN]) { if ((*v < 80 && n > 80) || (*v > 80 && n < 80)) n = 80; } *v = (i16)n; st.twin[sel_] = (u8)(n != 80 && st.s[sel_][S_RATIO] == 0 ? 1 : st.twin[sel_]); return; }
    n = lim(*v + d, 0, p->max); if (n == *v) return;
    if (code == 100 + S_SOUND) { sound_set(&st, sel_, n); pluck(sel_, 0.8f); return; }
    if (code == G_RAGA) {                                     /* a raga's own tanpura: when strings A to D are one, as they come, they follow it */
        int t = 1; for (int i = 0; i < 4; i++) t &= st.on[i] && st.s[i][S_SOUND] == TANPURA && (i == 1 || st.s[i][S_RATIO] == R_SA);
        if (!*v && n) { if (n <= INDIAN) st.g[G_NAMES] = 1; if (t && st.g[G_TUNING] < 5) st.g[G_TUNING] = 5; }
        *v = (i16)n; if (st.g[G_TUNING] == 5) tuned(5); return; }
    *v = (i16)n; if (code == G_TUNING) tuned(n); if (code == G_TIMER) tm_left = 60.0f * TIMER_[n]; if (code == G_PITCH) un_key = -9;
}
static int slots_all(void) { return SLOTS + MADES; }
/* the kinds: INDIA, AMBIENT, INDUSTRIAL, TIBET, JAPAN. SAVE held with SELECT goes from one to the next, to the drone last played of it; with ALGORITHM, through its drones */
static u8 kind_, kind_last[KINDS];
static int kind_of(int m) { int k = KINDS - 1; while (k && m < KIND_AT[k]) k--; return k; }
static void made_load(int m) { drone_t n = st; keep_old(900); drone_made(&n, m); load(&n); slot_ = SLOTS + m; kind_ = (u8)kind_of(m); kind_last[kind_] = (u8)(m - KIND_AT[kind_]); }
static void kind_go(int d) { kind_ = (u8)lim(kind_ + d, 0, KINDS - 1); made_load(KIND_AT[kind_] + kind_last[kind_]); say(KIND_[kind_]); }
static void kind_next(int d) { const int a = KIND_AT[kind_], n = KIND_AT[kind_ + 1] - a, m = a + (kind_last[kind_] + d + n) % n; made_load(m); say(MADE[m].name); }
/* JOURNEY, while PLAY runs: rest, then go on to the next. The places it may go to, by PRESETS' numbers; how many */
static int journey_places(int *l) { int n = 0; if (st.g[G_JRNY] == 1) { for (int i = 0; i < SLOTS; i++) if (slot_used[i]) l[n++] = i; } else if (st.g[G_JRNY] == 2) for (int i = KIND_AT[kind_]; i < KIND_AT[kind_ + 1]; i++) l[n++] = SLOTS + i; return n; }
static void journey(float dt)
{
    static drone_t n; static int l[SLOTS + MADES]; int c, at = -1, to;
    if (!st.g[G_JRNY] || !play_ || braking) { jr_ = 0; return; }
    if (jx_ < 1.0f) return;
    if ((jr_ += dt) < secs_stay(ge[G_JREST])) return;
    jr_ = 0; c = journey_places(l); if (c < 2) return;
    for (int i = 0; i < c; i++) if (l[i] == slot_) at = i;
    if (at < 0) to = 0; else if (st.g[G_JORD] == 2) { to = pick_(c - 1); if (to >= at) to++; } else if (st.g[G_JORD] == 1) { if (at + jback_ < 0 || at + jback_ >= c) jback_ = -jback_; to = at + jback_; } else to = (at + 1) % c;
    n = st; if (l[to] >= SLOTS) drone_made(&n, l[to] - SLOTS); else n = slots_[l[to]];
    for (int k = G_JRNY; k <= G_JORD; k++) n.g[k] = st.g[k]; n.g[G_TIMER] = st.g[G_TIMER]; n.g[G_KMODE] = st.g[G_KMODE];
    if (!jgone_) { keep_old(-1); jgone_ = 1; }                /* UNDO: back to the drone it set out from */
    for (int i = 0; i < STRINGS; i++) { if (ru[i].temp) { st.on[i] = 0; ru[i].temp = 0; ru[i].held = 0; } jf0_[i] = st.on[i] && ru[i].live ? ru[i].f : 0; if (!st.on[i] && !ru[i].live && n.on[i]) ru[i].t = 99; }
    al_s = -1; al_t = 1.5f; jo_ = st; jfrom_ = slot_; jto_ = l[to]; slot_ = l[to]; jx_ = jq_ = 0; st = n;
    if (!st.on[sel_]) for (int i = 0; i < STRINGS; i++) if (st.on[i]) { sel_ = (u8)i; break; }
}
/* SCALE's groups: none, the ten thaats, the ragas, Japan's. Where each begins among G_RAGA's; one added at the end of those goes in the last, or gets a group */
enum { RGROUPS = 4 }; static const char *const RG_[RGROUPS] = {"NONE", "THAATS", "RAGAS", "JAPAN"}; static const u8 RG_AT[RGROUPS + 1] = {0, 1, 11, INDIAN + 1, RAGAS + 1};
static int rgroup(void) { int k = 0; while (st.g[G_RAGA] >= RG_AT[k + 1]) k++; return k; }
static void knob(int j, int d)
{
    const int code = PAGE[page_].k[j];
    if (mac_on >= 0) { mac[mac_on][j] = (float)lim((int)(mac[mac_on][j] * 20.0f) + d, 0, 20) / 20.0f; mark_ = j + 1; t_knob = t_; return; }
    if (code == NONE) return;
    if (!home() || page_ == P_MIXAD) { t_page = t_; }
    if (code >= X_GEAR) { i16 *v = place(code); const int n = lim(*v + d, 0, par(code)->max); if (n != *v) { *v = (i16)n; gear_put(); if (code != X_GEAR + GE_HOST) due(1); } mark_ = j + 1; t_knob = t_; return; }
    if (code == X_SLOT) { slot_ = lim(slot_ + d, 0, slots_all() - 1); t_save = -99; }
    else if (code == X_KIND) { const int k = slot_ < SLOTS ? (d > 0 ? 0 : -1) : lim(kind_of(slot_ - SLOTS) + (d > 0 ? 1 : -1), -1, KINDS - 1); slot_ = k < 0 ? 0 : SLOTS + KIND_AT[k]; t_save = -99; }
    else if (code == X_GROUP) turn(G_RAGA, RG_AT[lim(rgroup() + (d > 0 ? 1 : -1), 0, RGROUPS - 1)] - st.g[G_RAGA]);
    else if (code == X_LOAD) { if (d > 0) { drone_t n = st; if (slot_ >= SLOTS) { made_load(slot_ - SLOTS); say("LOADED"); return; } else if (slot_used[slot_]) n = slots_[slot_]; else { say("EMPTY"); return; } keep_old(901 + slot_); load(&n); say("LOADED"); } }
    else if (code == X_SAVE) { if (d > 0) { if (kp_ask > 0) { if (t_ - t_sclick > 0.25f) due(2); } else if (slot_ >= SLOTS) say("LOCKED"); else if (t_ - t_save < 1.5f) { if (t_ - t_sclick > 0.25f) { slots_[slot_] = st; no_keys(&slots_[slot_]); slot_used[slot_] = 1; due(2); t_save = -99; say("SAVED"); } } else { t_save = t_; say("SURE?"); } t_sclick = t_; } }
    else turn(code, d);
    mark_ = j + 1; t_knob = t_;
}
static void lock(int i) { const float b = beat_now(i); if (st.s[i][S_BEAT] == 80 && st.g[G_BEATS] == 0) return; lock_[i] = b > 9 ? 9 : b < -9 ? -9 : b; st.s[i][S_BEAT] = 80; }
static int free_string(void) { for (int i = 0; i < STRINGS; i++) if (!st.on[i]) return i; return -1; }
static void put_string(int i, const i16 *like) { if (!st.on[i]) { for (int k = 0; k < S_N; k++) st.s[i][k] = like[k]; st.s[i][S_BEAT] = 80; } st.on[i] = 1; if (!ru[i].live) string_on(i); }
static u8 temp_[27];                                          /* the string a key holds, + 1 */
static void white(int k, int d)
{
    const u8 *nt; const int nn = notes_(&nt), w = nth(k), r = nt[w % nn], o = lim(w / nn - 1 + oct_ + 2, 0, 4); int i;
    if (!d) { if (temp_[k]) { const int s = temp_[k]; temp_[k] = 0; for (i = 0; i < 27 && temp_[i] != s; i++) {} if (i == 27) ru[s - 1].held = 0; else if (ru[s - 1].temp) { st.s[s - 1][S_RATIO] = nt[nth(i) % nn]; st.s[s - 1][S_OCT] = (i16)lim(nth(i) / nn - 1 + oct_ + 2, 0, 4); } } return; }      /* let go with another still down: back to that one */
    if (al_s >= 0) { ru[al_s].held = 0; al_s = -1; } al_t = 8.0f;      /* you play: ALAP listens for a while */
    if (rec_) { keep_old(-1); i16 *s = st.s[sel_]; s[S_RATIO] = (i16)r; s[S_OCT] = (i16)o; s[S_BEAT] = 80; st.on[sel_] = 1; string_on(sel_); pluck(sel_, 0.8f); ru[sel_].held = 1; temp_[k] = (u8)(sel_ + 1); say("RETUNED"); return; }
    if (st.g[G_KMODE] == 0) for (i = 0; i < STRINGS; i++) if (st.on[i] && !ru[i].temp && st.s[i][S_RATIO] == r && st.s[i][S_OCT] == o && !st.twin[i]) {
        if (st.g[G_FLOOR] < 20) { sel_ = (u8)i; ru[i].held = 1; temp_[k] = (u8)(i + 1); pluck(i, 0.8f); return; }      /* FLOOR down: the keys lift strings, and ERASE takes them off */
        keep_old(-1); st.on[i] = 0; sel_ = (u8)i; return; }
    if (st.g[G_KMODE] == 1) { int was = -1; for (i = 0; i < STRINGS; i++) if (st.on[i] && ru[i].temp) was = i;      /* one voice that slides (MEEND), or the oldest gives way */
        if (was >= 0 && (st.g[G_MEEND] || free_string() < 0)) { const int legato = ru[was].held && st.g[G_MEEND]; st.s[was][S_RATIO] = (i16)r; st.s[was][S_OCT] = (i16)o; if (!legato) { ru[was].f = 0; ru[was].bp = 0; pluck(was, 0.85f); } ru[was].held = 1; temp_[k] = (u8)(was + 1); return; } }
    i = free_string(); if (i < 0) { say("NO STRING"); return; }
    if (st.g[G_KMODE] == 0) keep_old(-1);
    { i16 like[S_N]; for (int q = 0; q < S_N; q++) like[q] = st.s[sel_][q]; if (ru[i].live) { ru[i].f = 0; } put_string(i, like); }
    st.s[i][S_RATIO] = (i16)r; st.s[i][S_OCT] = (i16)o; st.twin[i] = 0; ru[i].f = 0; ru[i].bp = 0; pluck(i, 0.8f); ru[i].held = 1; ru[i].temp = st.g[G_KMODE] == 1; if (ru[i].temp) { if (st.g[G_LEAD]) sound_set(&st, i, st.g[G_LEAD] - 1); st.s[i][S_GLIDE] = st.g[G_MEEND]; st.s[i][S_PAN] = 10; if (plucky(st.s[i][S_SOUND])) st.s[i][S_ATT] = 0; else if (st.s[i][S_ATT] > 4) st.s[i][S_ATT] = 4; } temp_[k] = (u8)(i + 1); if (!ru[i].temp) sel_ = (u8)i;
}
/* ALAP: a slow lead that finds its way in the scale while PLAY runs, as the opening of a raga does it: phrases of a few notes that set out from SA, reach a little higher each time
 * until RANGE, and come home to SA, or to PA on the way; one string that slides (MEEND), then a rest. It plays with KEYS SOUND at KEYS LEVEL and needs a string that is off. A white key
 * pressed: it stops, and waits */
static int al_i, al_left, al_to, al_reach = 2, al_up = 1, al_kan; static u8 al_was;
static int al_ratio(int i, int nn, const u8 *nt, int *o) { int k = 0; while (i < 0) { i += nn; k--; } *o = lim(st.g[G_ALAP] + k + i / nn, 0, 4); return nt[i % nn]; }
static void al_note(int i, float v)
{
    const u8 *nt; const int nn = notes_(&nt); int o; const int r = al_ratio(i, nn, nt, &o);
    if (al_s < 0) {                                           /* a new breath: a string that is off */
        const int s = free_string(); if (s < 0 || ru[s].live) return;
        { i16 like[S_N]; for (int q = 0; q < S_N; q++) like[q] = st.s[sel_][q]; put_string(s, like); } if (st.g[G_LEAD]) sound_set(&st, s, st.g[G_LEAD] - 1);
        st.s[s][S_GLIDE] = st.g[G_MEEND] ? st.g[G_MEEND] : 3; st.s[s][S_PAN] = 10; st.s[s][S_LEVEL] = 14; if (plucky(st.s[s][S_SOUND])) st.s[s][S_ATT] = 0; else st.s[s][S_ATT] = 6; if (st.s[s][S_REL] < 8) st.s[s][S_REL] = 8; st.twin[s] = 0; ru[s].temp = 1; ru[s].f = 0; ru[s].bp = 0; al_s = s; }
    st.s[al_s][S_RATIO] = (i16)r; st.s[al_s][S_OCT] = (i16)o; ru[al_s].held = 1; if (ru[al_s].f <= 0 || plucky(st.s[al_s][S_SOUND])) pluck(al_s, v);
}
static void alap(float dt)
{
    const u8 *nt; const int nn = notes_(&nt), on = st.g[G_ALAP] && play_ && !braking && !(mute_ & 1);
    if (!on) { if (al_was) { if (al_s >= 0) ru[al_s].held = 0; al_s = -1; } al_was = 0; return; }
    if (!al_was) { al_was = 1; al_t = 1.5f; al_left = 0; al_i = 0; al_reach = 2; al_up = 1; al_kan = 0; }
    if (al_s >= 0 && !(st.on[al_s] && ru[al_s].temp)) al_s = -1;      /* (it was taken away) */
    if ((al_t -= dt) > 0) return;
    { const float d = 3.2f * fm_exp2f(-0.16f * ge[G_APACE]); const int most = 1 + (int)(0.05f * ge[G_ARNGE] * (float)(2 * nn - 1) + 0.5f); int pa = 0; for (int i = 0; i < nn; i++) if (nt[i] == R_PA || (!pa && nt[i] == R_MA)) pa = i;
        if (al_left < 0) { if (al_s >= 0) ru[al_s].held = 0; al_s = -1; al_left = 0; al_t = secs_hush(ge[G_AREST]) * (0.7f + 0.8f * rnd01()); return; }      /* the phrase is over: a rest */
        if (al_left == 0) {                                   /* a new one: where to */
            al_reach += al_up; if (al_reach >= most) { al_reach = most; al_up = -1; } if (al_reach <= 2) { al_reach = 2; al_up = 1; }
            al_left = 3 + pick_(5); al_to = rnd01() < 0.25f ? -1 - pick_(nn / 2) : al_reach - pick_(1 + al_reach / 3); if (al_i > al_reach) al_i = al_reach; al_note(al_i, 0.8f); al_t = d * (1.0f + rnd01()); al_kan = 0; if (al_s < 0) { al_t = 2.0f; al_left = 0; } return; }
        if (al_kan) { al_kan = 0; al_note(al_i, 0.6f); al_t = d * (0.8f + 1.2f * rnd01()); return; }
        if (al_left == 1) { const int home = al_i > nn - 2 ? nn : 0, rest = al_i > pa / 2 && al_i <= pa + 1 && rnd01() < 0.5f ? pa : home; al_i += al_i < rest ? 1 : al_i > rest ? -1 : 0; al_note(al_i, 0.7f); if (al_i == rest) { al_left = -1; al_t = d * (2.5f + 1.5f * rnd01()); } else al_t = d * (0.35f + 0.5f * rnd01()); return; }      /* the last ones: step by step home */
        al_left--;
        if (rnd01() < 0.22f) { al_note(al_i + 1, 0.5f); al_kan = 1; al_t = 0.12f + 0.08f * d; return; }      /* a touch of the note above */
        { const int way = al_to > al_i ? 1 : al_to < al_i ? -1 : rnd01() < 0.5f ? 1 : -1; const float q = rnd01(); al_i += q < 0.7f ? way : q < 0.84f ? 2 * way : -way; al_i = lim(al_i, -nn, most); if (al_i == al_to) al_to = pick_(al_reach + 1); al_note(al_i, 0.65f + 0.2f * rnd01()); al_t = d * (0.5f + 1.5f * rnd01() * rnd01()); }
    }
}
static void help_for(const char *t, const char *s) { h_t = t; h_s = s; t_card = t_; used_[B_UP] = 1; }
static void black_key(int n, int d)
{
    const int sv = down_[B_SAVE]; if (d && sv) used_[B_SAVE] = 1;
    if (n >= 4 && n < 9) { if (d) { mac_on = (signed char)(n - 4); mac_kept = 0; for (int j = 0; j < 4; j++) mac[n - 4][j] = 0; mark_ = 0; } else if (mac_on == n - 4) { mac_on = -1; if (mac_kept) { keep_old(-1); for (int j = 0; j < 4; j++) { const int g = MAC[n - 4][j].g; st.g[g] = (i16)lim(st.g[g] + (int)(mac[n - 4][j] * (float)MAC[n - 4][j].d + (MAC[n - 4][j].d < 0 ? -0.5f : 0.5f)), 0, GP[g].max); mac[n - 4][j] = 0; } } } return; }
    if (!d) return;
    switch (n) {
    case 0: if (sv) { for (int i = 0; i < STRINGS; i++) if (st.on[i]) pluck(i, 0.9f); } else if (st.on[sel_]) pluck(sel_, 1.0f); break;
    case 1: if (mac_on >= 0) { mac_kept = 1; say("KEPT"); break; } keep_old(-1); if (sv) { for (int i = 0; i < STRINGS; i++) lock(i); st.g[G_BEATS] = 0; } else lock(sel_); say("LOCK"); break;
    case 2: { const int i = free_string(); if (i < 0) { say("NO STRING"); break; } if (!st.on[sel_]) break; keep_old(-1); { i16 like[S_N]; for (int q = 0; q < S_N; q++) like[q] = st.s[sel_][q]; ru[i].f = 0; ru[i].temp = 0; put_string(i, like); } st.s[i][S_BEAT] = (i16)lim(st.s[sel_][S_BEAT] + (sv ? -5 : 5), 0, 160); st.s[i][S_PAN] = (i16)(20 - st.s[sel_][S_PAN]); if (st.s[i][S_PAN] == 10) st.s[i][S_PAN] = sv ? 5 : 15; st.twin[i] = 1; pluck(i, 0.7f); sel_ = (u8)i; { char o[8] = "TWIN "; char c[2] = {(char)('A' + i), 0}; cat(o, c); say(o); } break; }
    case 3: if (sv) { keep_old(-1); if (t_ - t_init < 2.0f) { drone_t n2; drone_clear(&n2); n2.g[G_SA] = st.g[G_SA]; n2.g[G_FINE] = st.g[G_FINE]; load(&n2); say("EMPTY"); } else { for (int k = 0; k < G_N; k++) if (k != G_SA && k != G_FINE) st.g[k] = GP[k].def; say("INIT"); t_init = t_; } } else if (st.on[sel_]) { keep_old(-1); st.on[sel_] = 0; say("ERASED"); } break;
    case 9: mute_ ^= 1; break; default: mute_ ^= 2; }
}
EXPORT(key_) void key_(int k, int d)
{
    if (d) touched();
    if (k < 0 || k > 26) return; if (d && down_[B_UP] && !down_[B_SAVE]) { const card_t *c = black(k) ? &H_KEY[nth(k)] : &H_WHITE; help_for(c->t, c->s); return; }
    if (d == keyd_[k]) return; if (!d && !keyd_[k]) return; keyd_[k] = (u8)d; if (black(k)) black_key(nth(k), d); else white(k, d);
}
EXPORT(btn) void btn(int b, int d)
{
    if (d) touched();
    if (b < 0 || b > 13) return; const int was = down_[b]; down_[b] = (u8)(d != 0); if (d) { used_[b] = 0; t_down[b] = t_; }
    if (d && b != B_UP && down_[B_UP] && !down_[B_SAVE]) { help_for(H_BTN[b].t, H_BTN[b].s); used_[b] = 1; down_[b] = 0; return; }
    if (d && b != B_SAVE && down_[B_SAVE]) {                  /* SAVE held, and then */
        used_[B_SAVE] = used_[b] = 1;
        switch (b) { case B_DN: if (has_old) { drone_t n = st; load(&old_); old_ = n; un_key = -9; say("UNDO"); } else say("NO UNDO"); break; case B_GLO: day_ ^= 1; say(day_ ? "DAY" : "NIGHT"); due(1); break; case B_UP: look_ = (u8)((look_ + 1) % LOOKS); say(LOOK[look_].name); due(1); break;
        case B_ARP: st.g[G_AUTO] ^= 1; say(st.g[G_AUTO] ? "AUTO ON" : "AUTO OFF"); au_at = 4; break; case B_PLAY: if (!braking) { braking = 1; say("BRAKE"); } break; case B_SEL: gr_[GE_STAY] = (i16)((gr_[GE_STAY] + 1) % 6); due(1); { char o[20] = "PAGE TIME "; cat(o, GEP[GE_STAY].w[gr_[GE_STAY]]); say(o); } break; default: break; }
        return;
    }
    if (d) switch (b) {
        case B_PLAY: if (braking) { braking = 0; break; } play_ ^= 1; pl_at = 0; pl_i = 0; au_at = 6; break;
        case B_REC: rec_ ^= 1; say(rec_ ? "REC" : "REC OFF"); break;
        case B_SAVE: case B_DN: case B_UP: break;
        default: if (PAGE[page_].b != b) { go(last_[b]); used_[b] = 1; } else if (!home() && b != B_GLO && t_ - t_page > page_time()) { t_page = t_; used_[b] = 1; } }
    else if (was) {
        if (b == B_SAVE) { if (!used_[b] && t_ - t_down[b] < 0.5f) { if (page_ == P_PRESETS) go(back_); else { back_ = page_; go(P_PRESETS); } } }
        else if (b == B_DN || b == B_UP) { if (!used_[b] && t_ - t_down[b] < 0.4f) { oct_ = (signed char)lim(oct_ + (b == B_UP ? 1 : -1), -2, 2); { char o[8] = "OCT "; if (oct_ > 0) cat(o, "+"); cati(o, oct_); say(o); } } h_t = 0; }
        else if (b != B_PLAY && b != B_REC && !used_[b]) { u8 l[12]; const int n = pages_of(b, l); for (int i = 0; i < n; i++) if (l[i] == page_) { go(l[(i + 1) % n]); break; } }
        else if (b != B_PLAY && b != B_REC) t_page = t_;
    }
}
static int menu_on(void) { for (int b = 0; b < 10; b++) if (b != B_SAVE && down_[b] && t_ - t_down[b] > 0.4f) return b; return -1; }
EXPORT(enc) void enc(int r, int d)
{
    if (d) touched();
    if (!d) return;
    if (down_[B_UP] && !down_[B_SAVE]) { if (r < 3) help_for(H_LEFT[r].t, H_LEFT[r].s); else { const int c = PAGE[page_].k[r - 3]; if (c == NONE) help_for("NOTHING HERE", "THIS KNOB DOES NOTHING ON THIS PAGE."); else if (c == X_SLOT) help_for("PRESET", "SEVEN OF YOUR OWN, THEN THE BUILT-IN ONES."); else if (c == X_GROUP) help_for("GROUP", "NO SCALE, THE THAATS, THE RAGAS, OR JAPAN'S. EACH FROM ITS FIRST."); else if (c == X_KIND) help_for("KIND", "INDIA, AMBIENT, INDUSTRIAL, TIBET, JAPAN. ANYWHERE: SAVE HELD AND SELECT."); else if (c == X_LOAD) help_for("LOAD", "RIGHT: THE DRONE TURNS INTO THIS ONE."); else if (c == X_SAVE) help_for("SAVE", "RIGHT TWICE: KEEPS THE DRONE HERE."); else help_for(par(c)->name, c >= X_GEAR ? H_GE[c - X_GEAR] : c >= X_LEVEL ? H_S[S_LEVEL] : c >= 100 ? H_S[c - 100] : H_G[c]); } return; }
    for (int b = 0; b < 10; b++) if (b != B_SAVE && down_[b]) { u8 l[12]; const int n = pages_of(b, l); used_[b] = 1; t_down[b] = t_ - 1.0f; for (int i = 0; i < n; i++) if (l[i] == page_) { go(l[lim(i + (d > 0 ? 1 : -1), 0, n - 1)]); break; } return; }
    if (down_[B_DN]) used_[B_DN] = 1;
    if (down_[B_SAVE] && r < 2) { used_[B_SAVE] = 1; if (r) kind_next(d > 0 ? 1 : -1); else kind_go(d > 0 ? 1 : -1); return; }
    if (r == 0) { u8 l[12]; const int n = pages_of(PAGE[page_].b, l); for (int i = 0; i < n; i++) if (l[i] == page_) { go(l[lim(i + (d > 0 ? 1 : -1), 0, n - 1)]); break; } }
    else if (r == 1) { sel_ = (u8)((sel_ + (d > 0 ? 1 : STRINGS - 1)) % STRINGS); t_alone = t_; if (!home()) t_page = t_; }
    else if (r == 2) { keep_old(100 + S_SOUND + 300 * sel_); sound_set(&st, sel_, lim(st.s[sel_][S_SOUND] + (d > 0 ? 1 : -1), 0, SOUNDS - 1)); pluck(sel_, 0.8f); t_alone = t_; if (!home()) t_page = t_; }
    else if (page_ == P_ABOUT || page_ == P_WHO || page_ == P_BOOK) { if (r == 3) go(lim(page_ + (d > 0 ? 1 : -1), P_ABOUT, P_WHO)); }
    else knob(r - 3, d);
}
/* ---- the screen ---- */
static float dial_of(int code) { if (code == X_SLOT) return (float)slot_ / (float)(slots_all() - 1); if (code >= X_SLOT && code < X_GEAR) return 0; return (float)*place(code) / (float)par(code)->max; }
static const char *lab_of(int code) { static const char *const L[6] = {"A", "B", "C", "D", "E", "F"}; return code == NONE ? "" : code == X_SLOT ? "SLOT" : code == X_LOAD ? "LOAD" : code == X_SAVE ? "SAVE" : code == X_KIND ? "KIND" : code == X_GROUP ? "GROUP" : code >= X_LEVEL && code < X_SLOT ? L[code - X_LEVEL] : par(code)->lab; }
static void val_of(char *o, int code) { o[0] = 0; if (code >= X_GEAR) { const par_t *p = par(code); if (p->f == F_WORD) cat(o, p->w[*place(code)]); else if (p->f == F_NOTE) { if (*place(code)) key_word(o, 23 + *place(code)); else cat(o, "OWN"); } else { cati(o, *place(code) * 5); cat(o, "%"); } } else if (code == X_SLOT) { if (slot_ < SLOTS) cati(o, slot_ + 1); else { o[0] = (char)('A' + slot_ - SLOTS); o[1] = 0; } } else if (code == X_KIND) { static const char *const K_[KINDS] = {"INDI", "AMBI", "INDU", "TIBT", "JAPN"}; cat(o, slot_ < SLOTS ? "OWN" : K_[kind_of(slot_ - SLOTS)]); } else if (code == X_GROUP) cat(o, RG_[rgroup()]); else if (code >= X_SLOT) cat(o, code == X_SAVE && t_ - t_save < 1.5f ? "SURE" : "TURN"); else value_text(o, code >= X_LEVEL ? 100 + S_LEVEL : code, *place(code)); }
static int is_list(int code) { return code != NONE && (code >= X_GEAR ? par(code)->f == F_WORD : code >= X_SLOT || (code < X_LEVEL && (par(code)->f == F_WORD || par(code)->f == F_RATIO || par(code)->f == F_NOTE || par(code)->f == F_MIN || par(code)->f == F_RAGA))); }
static void shorten(char *o) { static const char *const W_[][2] = {{"TANPURA", "TANP"}, {"VOICE", "VOIC"}, {"METAL", "METL"}, {"LEVEL", "LEVL"}, {"BEATS", "BEAT"}, {"ROUND", "RND"}, {"SITAR", "SITR"}, {"SAROD", "SARD"}, {"VEENA", "VEEN"}, {"SANTOOR", "SANT"}, {"SARANGI", "SRNG"}, {"BANSURI", "BANS"}, {"SHEHNAI", "SHEH"}, {"STRUM", "STRM"}, {"AS IS", "ASIS"}, {"CHANT", "CHNT"}, {"SHOMYO", "SHMY"}, {"SCALE", "SCL"}, {"EVERY", "EVRY"}, {"EUCLID", "EUCL"}, {"DRIFT", "DRFT"}, {"MOTOR", "MOTR"}, {"UNDER", "UNDR"}, {"PLUCK", "PLCK"}, {"HIT-A", "HITA"}, {"HIT-B", "HITB"}, {"CUTOFF", "CUT"}, {"PITCH", "PTCH"}, {"SLOTS", "SLOT"}, {"CLAVE", "CLAV"}, {"SHAKER", "SHKR"}, {"BONSHO", "BNSH"}, {"KEISU", "KEIS"}, {"CHIME", "CHIM"}, {"ANVIL", "ANVL"}, {"16/15", "16/15"}, {"45/32", "45/32"}}; for (u32 i = 0; i < sizeof W_ / sizeof *W_; i++) { const char *a = W_[i][0]; int k = 0; while (a[k] && a[k] == o[k]) k++; if (!a[k] && !o[k]) { o[0] = 0; cat(o, W_[i][1]); return; } } }
static void head_line(void)
{
    const int c = sel_ + 1; const char l[2] = {(char)('A' + sel_), 0}, *s = SOUND_[st.s[sel_][S_SOUND]]; char sh[14]; sh[0] = 0; cat(sh, s); const int tw = 6 * slen(PAGE[page_].name); if (tw + 24 >= 112 - 6 * slen(s)) { shorten(sh); s = sh; } const int sw = 6 * slen(s); u8 p[12]; const int n = pages_of(PAGE[page_].b, p); int at = 0; for (int i = 0; i < n; i++) if (p[i] == page_) at = i;
    text(1, 1, PAGE[page_].name, c); tag(112 - sw, 1, l, c); text(120 - sw, 1, s, c); char q[12]; q[0] = 0; cati(q, at + 1); cat(q, "/"); cati(q, n); const int qw = 6 * slen(q); if (n > 1 && tw + 6 + qw < 112 - sw) { int x = 54; if (x < tw + 4) x = tw + 4; if (x > 110 - qw - sw) x = 110 - qw - sw; text(x, 1, q, c + 8); }
    box(0, 9, N, 1, c);
}
static void head(void)
{
    const int c = sel_ + 1; head_line(); for (int x = 0; x < N; x += 2) cell(x, 50, c + 8);
    char v[4][14]; int x[4], w[4], tx[4], list[4];
    for (int k = 0; k < 4; k++) { const int code = PAGE[page_].k[k]; v[k][0] = 0; list[k] = is_list(code); if (code == NONE) { w[k] = tx[k] = 0; x[k] = 15 + 30 * k; continue; } val_of(v[k], code); shorten(v[k]); tx[k] = 6 * slen(v[k]) - 1; w[k] = list[k] ? (tx[k] + 4 < 27 ? 27 : tx[k] + 4) : tx[k]; x[k] = 15 + 30 * k - w[k] / 2; if (x[k] < 0) x[k] = 0; if (x[k] + w[k] > N - !list[k]) x[k] = N - !list[k] - w[k]; }
    for (int p2 = 0; p2 < 4; p2++) for (int k = 0; k < 3; k++) { if (!v[k][0] || !v[k + 1][0]) continue; int gap; while ((gap = x[k + 1] - x[k] - w[k]) < 2) { if (list[k] && w[k] - tx[k] >= 6) { x[k]++; w[k] -= 2; } else if (list[k + 1] && w[k + 1] - tx[k + 1] >= 6) { x[k + 1]++; w[k + 1] -= 2; } else if (gap < 1 && x[k] > 0 && (!k || x[k] - x[k - 1] - w[k - 1] > 1)) x[k]--; else if (gap < 1 && x[k + 1] + w[k + 1] < N) x[k + 1]++; else break; } }
    for (int k = 0; k < 4; k++) { const int code = PAGE[page_].k[k], cx = 15 + 30 * k, on = mark_ == k + 1 && t_ - t_knob < 2.5f, kc = on ? 7 : c; if (code == NONE) continue; const char *lb = lab_of(code); text(cx - 3 * slen(lb) + 1, 12, lb, on ? 7 : c + 8);
        if (list[k]) { box(x[k], 21, w[k], 15, kc); if (!on) box(x[k] + 1, 22, w[k] - 2, 13, 0); text(x[k] + (w[k] - tx[k]) / 2, 25, v[k], on ? 0 : c); } else { dial(cx, 28, dial_of(code), kc); if (on) tag(x[k], 39, v[k], 7); else text(x[k], 39, v[k], c); } }
}
static void foot(void)
{
    const int c = sel_ + 1; box(0, 109, N, 1, c);
    if (t_ - t_word < 1.4f && t_word >= t_knob) { cent(112, word_, 7); return; }
    if (mark_ && t_ - t_knob < 2.5f && PAGE[page_].k[mark_ - 1] != NONE && (PAGE[page_].k[mark_ - 1] < X_LEVEL || PAGE[page_].k[mark_ - 1] >= X_GEAR)) { cent(112, par(PAGE[page_].k[mark_ - 1])->name, 7); return; }
    u8 p[12]; const int n = pages_of(PAGE[page_].b, p); int w = 0, at = 0, a = 0; for (int i = 0; i < n; i++) { w += 6 * slen(PAGE[p[i]].name) + 4; if (p[i] == page_) at = i; }
    const int cut = w > 121; if (cut) { a = at - 2; if (a > n - 4) a = n - 4; if (a < 0) a = 0; } int x = cut ? 6 : 2;
    for (int i = a; i < n && (!cut || i < a + 4); i++) { char t[14]; int j; const char *s = PAGE[p[i]].name; for (j = 0; s[j] && j < (cut ? 4 : 13); j++) t[j] = s[j]; t[j] = 0; if (cut && j == 4 && s[4] == ' ') { if (s[slen(s) - 2] != ' ') t[2] = s[slen(s) - 2]; t[3] = s[slen(s) - 1]; } if (cut && slen(s) >= 8 && s[6] == ' ') { if (s[8]) t[2] = s[7]; t[3] = s[slen(s) - 1]; } if (i == at) tag(x, 112, t, c); else text(x, 112, t, c + 8); x += 6 * j + 4; }
    if (cut) for (int k = 0; k < 3; k++) { if (a > 0) box(2 - k, 113 + k, 1, 5 - 2 * k, c + 8); if (a + 4 < n) box(117 + k, 113 + k, 1, 5 - 2 * k, c + 8); }
}
static void ruler(int c)                                      /* two octaves of SA and more, every note there is a tick */
{
    for (int o = 0; o < 5; o++) for (int r = 0; r < 19; r++) { const float q = (float)RAT[r].n / (float)RAT[r].d; const int x = 4 + (int)(22.4f * (fm_log2f(q) + (float)o)); if (x > 117 || !allowed(r)) continue; box(x, r == 0 ? 98 : r == R_PA || r == R_MA ? 101 : 103, 1, r == 0 ? 10 : r == R_PA || r == R_MA ? 7 : 5, c + 8); }
    box(0, 107, N, 1, c + 8);
}
/* FILTER: the strings' harmonics from 40 Hz to 16 kHz, each in its string's ink, and the filter's curve over them where the LFO has it now */
static void filter2_pic(void)                                 /* how fast FILTER's LFO goes now: on a rule from eight times slower to eight times faster, and in seconds */
{
    const int c = sel_ + 1, x = 60 + (int)(18.0f * fm_log2f(fl_rate) + 60.5f) - 60; char o[24]; if (ge[G_LDEP] <= 0) { cent(60, "FILTER'S LFO IS OFF", 7); cent(72, "TURN ITS DEPTH UP", c); return; }
    for (int i = -3; i <= 3; i++) box(60 + 18 * i, i ? 66 : 62, 1, i ? 5 : 13, c + 8); for (int i = 6; i < 115; i += 2) cell(i, 68, c + 8);
    box(lim(x, 3, 117) - 2, 60, 5, 17, c); text(2, 80, "SLOWER", c + 8); text(84, 80, "FASTER", c + 8);
    { float s = secs_lfo(ge[G_LRATE]) / fl_rate; if (s < 0.0833f) s = fl_rate > 1.0f && secs_lfo(ge[G_LRATE]) >= 0.0833f ? 0.0833f : s; const int t = (int)(s * (s < 10 ? 10.0f : 1.0f) + 0.5f); o[0] = 0; cat(o, "A SWEEP: "); if (s < 9.95f) { cati(o, t / 10); cat(o, "."); cati(o, t % 10); } else cati(o, (int)(s + 0.5f)); cat(o, " S"); cent(95, o, c); }
}
static void filter_pic(void)
{
    const int c = sel_ + 1, on = filt_on(); const float cut = hz_cut(on ? fl_now : 48.0f), k = 1.4f - 1.3f * fl_res * (2.0f - fl_res); int was = -1; float top = 0.02f;
    for (int i = 0; i < STRINGS; i++) if (ru[i].live) for (int h = 0; h < HARM; h++) { const float a = ru[i].o[h].a * ru[i].gain; if (a > top) top = a; }
    for (int i = 0; i < STRINGS; i++) if (ru[i].live) for (int h = 0; h < HARM; h++) { const float a = ru[i].o[h].a * ru[i].gain / top; if (a < 0.002f) continue; const int x = (int)(13.9f * fm_log2f(ru[i].f * (float)(h + 1) * 0.025f)), y = (int)(34.0f * fm_sqrtf(a)); if (x >= 0 && x < N) for (int j = 0; j < y; j += 2) cell(x, 106 - j, i + 9); }
    for (int x = 0; x < N; x += 2) cell(x, 107, c + 8);
    for (int x = 0; x < N; x++) { const float f = 40.0f * fm_exp2f((float)x / 13.9f) / cut, q = 1.0f - f * f, m = on ? 1.0f / ((q * q + 1.96f * f * f) * (q * q + k * k * f * f)) : 1.0f, db = 3.01f * fm_log2f(m); int y = 74 - (int)(db < -60.0f ? -60.0f : db); if (y < 53) y = 53; if (y > 106) y = 106;
        if (was >= 0) for (int s = y > was ? 1 : -1, j = was; j != y; j += s) cell(x, j, c); cell(x, y, c); was = y; }
}
/* JOURNEY: from where, how far, to where */
static void place_name(char *o, int k) { o[0] = 0; if (k >= SLOTS) cat(o, MADE[k - SLOTS].name); else { cat(o, "SLOT "); cati(o, k + 1); } }
static void journey_pic(void)
{
    const int c = sel_ + 1, go = jx_ < 1.0f; char o[14]; int l[SLOTS + MADES]; const int n = journey_places(l);
    if (!go && st.g[G_JRNY] && n < 2) { cent(66, st.g[G_JRNY] == 1 ? "KEEP TWO DRONES" : "ONLY ONE THERE", 7); cent(78, st.g[G_JRNY] == 1 ? "OF YOUR OWN FIRST" : "", 7); return; }
    place_name(o, go ? jfrom_ : slot_); text(4, 58, o, go ? c + 8 : c); for (int x = 4; x < 116; x += 3) cell(x, 74, c + 8);
    if (go) { const int x = 4 + (int)(108.0f * jq_); box(4, 74, x - 4, 1, c); box(x - 1, 71, 5, 7, 7); place_name(o, jto_); right(116, 84, o, c); }
    else cent(84, !st.g[G_JRNY] ? "IT STAYS" : !play_ ? "PLAY: IT SETS OUT" : "RESTING", c + 8);
}
/* TIDE: where each string goes, out of tune and home, over the whole of it, and where they are now */
static void tide_pic(void)
{
    const float was = td_; const int c = sel_ + 1, at = 4 + (int)(112.0f * was); const float top = 0.0125f * ge[G_TIDE] * ge[G_TIDE];
    for (int x = 0; x < N; x += 2) cell(x, 79, c + 8);
    for (int i = 1; i < STRINGS; i++) if (st.on[i] && !ru[i].temp) { int w = 79; for (int x = 4; x <= 116; x++) { td_ = (float)(x - 4) / 112.0f; const int y = 79 - (top > 0 ? (int)(24.0f * tide(i) / top) : 0); if (x > 4 && iabs(y - w) > 1) for (int s = y > w ? 1 : -1, j = w; j != y; j += s) cell(x, j, i + (i == sel_ ? 1 : 9)); cell(x, y, i + (i == sel_ ? 1 : 9)); w = y; } }
    td_ = was; if (top > 0) for (int i = 1; i < STRINGS; i++) if (st.on[i] && !ru[i].temp) box(at - 1, 78 - (int)(24.0f * tide(i) / top), 3, 3, i + 1);
    if (top > 0) for (int y = 53; y < 107; y += 3) cell(at, y, 7);
}
/* STRIKE: A over B, each strike of the last eight seconds, as tall as it was hard, going left. EUCLID and MOTOR: the steps over it, the next one lit */
static void strike_pic(void)
{
    const int c = sel_ + 1; const u32 n = shown_n;
    for (int l = 0; l < LANES; l++) { const int here = page_ == P_ANS || (page_ >= P_KB) == l, y = 78 + 27 * l, p = st.g[LG(l, G_KPAT)], k = here ? c : c + 8; const char q[2] = {(char)('A' + l), 0}; text(1, y - 8, q, k); box(9, y, 110, 1, c + 8);
        if (p == K_EUCLID || p == K_MOTOR) { const int s = st.g[LG(l, G_KSTP)] + 1; for (int i = 0; i < s; i++) { const int x = 9 + 7 * i, on = euclid(i, st.g[LG(l, G_KHIT)], s), now = play_ && i == (ln_[l].step + s - 1) % s; if (on) box(x, y - 25, 5, 4, now ? 7 : k); else box(x, y - 22, 5, 1, now ? 7 : c + 8); } }
        else text(9, y - 25, PAT_[p], k); }
    for (u32 i = 0; i < n && i < SHOWN; i++) { const u32 q = (n - 1 - i) % SHOWN; const float a = (float)(tick_ - shown_[q].at) * (float)BLOCK / SR; const int x = 118 - (int)(a * 13.6f), h = 2 + (int)(15.0f * shown_[q].v), y = 78 + 27 * shown_[q].lane; if (x < 9) break; box(x, y - h, a < 0.12f ? 2 : 1, h, a < 0.12f ? 7 : page_ == P_ANS || (page_ >= P_KB) == shown_[q].lane ? c : c + 8); }
}
/* the knob pages' pictures, rows 52 to 107. A string's sound: its 32 harmonics as they are now. Its tuning: two octaves of SA, every ratio a tick, the strings on it.
 * The whole drone's: the six strings unrolled, their waves running as the petals turn */
static void picture(void)
{
    const int c = sel_ + 1, b = PAGE[page_].b;
    if (page_ == P_JRNY) { journey_pic(); return; }
    if (b == B_EDIT || b == B_ENV) { float top = 0.05f; for (int h = 0; h < HARM; h++) if (ru[sel_].o[h].a > top) top = ru[sel_].o[h].a;
        for (int h = 0; h < HARM; h++) { const float a = ru[sel_].live ? ru[sel_].o[h].a / top : 0; const int y = (int)(50.0f * fm_sqrtf(a < 0 ? 0 : a)); box(12 + 3 * h, 106 - y, 2, y, c); cell(12 + 3 * h, 107, c + 8); cell(13 + 3 * h, 107, c + 8); } return; }
    if (page_ == P_FILTER) { filter_pic(); return; }
    if (page_ == P_FILT2) { filter2_pic(); return; }
    if (page_ == P_TIDE) { tide_pic(); return; }
    if (page_ >= P_KA && page_ <= P_ANS) { strike_pic(); return; }
    if (b == B_GLO) { gear_page(page_ == P_CRIN ? 9 : page_ == P_MIDI2 ? 10 : page_ == P_SET ? 11 : page_ - P_JF); return; }
    if (b == B_ARP || b == B_SEL) {
        ruler(c); int row[STRINGS], xs[STRINGS]; for (int i = 0; i < STRINGS; i++) { row[i] = -1; if (!st.on[i]) continue; xs[i] = 4 + (int)(22.4f * fm_log2f(4.0f * (ru[i].live ? ru[i].f : pure_hz(st.s[i])) / sa_hz())); row[i] = 0; for (int j = 0; j < i; j++) if (row[j] == row[i] && iabs(xs[i] - xs[j]) < 8) { row[i]++; j = -1; } }
        for (int i = 0; i < STRINGS; i++) if (row[i] >= 0) { const char l[2] = {(char)('A' + i), 0}; const int y = 88 - 10 * row[i], x = lim(xs[i], 3, 116); for (int j = y + 8; j < 98; j += 2) cell(x, j, i + 9); if (i == sel_) tag(x - 2, y, l, i + 1); else text(x - 2, y, l, i + 1); } return; }
    for (int i = 0; i < STRINGS; i++) { const int y = 57 + 9 * i; const char l[2] = {(char)('A' + i), 0}; if (i == sel_) tag(3, y - 3, l, i + 1); else text(3, y - 3, l, st.on[i] ? i + 1 : i + 9); if (!st.on[i] && !ru[i].live) { for (int x = 14; x < 118; x += 8) cell(x, y, i + 9); continue; }
        const int n = petals(i); const float A = 4.0f * level_seen(i); int was = y; for (int x = 12; x < 119; x++) { const int q = y - (int)(A * (n ? sin1((float)(x - 12) / 107.0f * (float)n - vt_[i] + 0.25f) : 0) + 0.5f); if (x > 12 && iabs(q - was) > 1) { const int s = q > was ? 1 : -1; for (int j = was + s; j != q; j += s) cell(x, j, i + 1); } cell(x, q, i + 1); if (i == sel_) cell(x, q + 1, i + 1); was = q; } }
}
/* SCALE, after Tessera's list: the groups, and under them what KNOB 3 and 4 set; the scales of this group; then its notes, and where they lie over two octaves with the
 * strings in their own inks. The line between is solid beside the part of a long group that shows */
static void scales(void)
{
    const int c = sel_ + 1, gr = rgroup(), v = st.g[G_RAGA], f = RG_AT[gr], n = RG_AT[gr + 1] - f, top = n > 8 ? lim(v - f - 3, 0, n - 8) : 0;
    for (int i = 0; i < RGROUPS; i++) if (i == gr) tag(2, 13 + 9 * i, RG_[i], c); else text(2, 13 + 9 * i, RG_[i], c + 8);
    for (int i = 0; i < 2; i++) { const int g = i ? G_NAMES : G_TUNING, y = 50 + 18 * i; char o[14]; o[0] = 0; value_text(o, g, st.g[g]); text(2, y, GP[g].name, c + 8); if (mark_ == 3 + i && t_ - t_knob < 2.5f) tag(2, y + 9, o, 7); else text(2, y + 9, o, c); }
    for (int y = 11; y < 85; y += 2) cell(46, y, c + 8);
    if (n > 8) box(46, 11 + top * 74 / n, 1, 8 * 74 / n, c);
    for (int i = 0; i < 8 && i < n; i++) { const int k = f + top + i; const char *s = !k ? "ALL RATIOS" : slen(RAGA[k - 1].name) > 12 ? "KALYAN" : RAGA[k - 1].name; if (k == v) box(48, 12 + 9 * i, N - 48, 9, c); text(49, 13 + 9 * i, s, k == v ? 0 : c); }
    for (int x = 0; x < N; x += 2) cell(x, 86, c + 8);
    cent(89, v ? RAGA[v - 1].say : "AS LIMIT HAS THEM", c); ruler(c);
    for (int i = 0; i < STRINGS; i++) if (st.on[i]) box(lim(4 + (int)(22.4f * fm_log2f(4.0f * (ru[i].live ? ru[i].f : pure_hz(st.s[i])) / sa_hz())), 0, N - 2), 98, 2, 9, i + 1);
}
static void presets(void) { /* ten at a time: the selector goes down both columns, then the whole page turns */ const int c = sel_ + 1, first = slot_ - slot_ % 10; for (int i = 0; i < 10 && first + i < slots_all(); i++) { const int k = first + i, x = i < 5 ? 2 : 62, y = 54 + 9 * (i % 5); char t[14] = ""; int off = 0; if (k >= SLOTS) { t[0] = (char)('A' + k - SLOTS); t[1] = ' '; t[2] = 0; cat(t, MADE[k - SLOTS].name); } else { off = !slot_used[k]; cati(t, k + 1); cat(t, off ? " EMPTY" : " USED"); } if (k == slot_) tag(x, y, t, c); else text(x, y, t, off ? c + 8 : c); } }
static void deck(int alone)
{
    const int c = sel_ + 1; char o[14]; const int kn = t_ - t_knob < 2.5f; figure(alone);
    { const char l = (char)('A' + sel_); const u8 *g = FONT[l - 32]; for (int y = 0; y < 7; y++) for (int x = 0; x < 5; x++) if (g[y] & (16 >> x)) box(55 + 2 * x, 44 + 2 * y, 2, 2, c); }
    if (t_ - t_word < 1.4f || (mute_ & 3) || rec_) { const char *w = t_ - t_word < 1.4f ? word_ : rec_ ? "REC" : mute_ & 1 ? "MUTED" : "NO TWINS"; const int n = slen(w); box(CX - 3 * n - 2, 59, 6 * n + 5, 11, 0); tag(CX + 1 - 3 * n, 61, w, c); } else { const char *s = SOUND_[st.s[sel_][S_SOUND]]; text(61 - 3 * slen(s), 61, s, c); }
    o[0] = 0; if (!st.on[sel_]) cat(o, "OFF"); else if (ru[sel_].still || !ru[sel_].live) ratio_text(o, st.s[sel_][S_RATIO]); else beat_text(o, beat_now(sel_)); text(61 - 3 * slen(o), 71, o, c + 8);
    for (int k = 0; k < 4; k++) { const int code = mac_on >= 0 ? MAC[mac_on][k].g : PAGE[page_].k[k], rt = k & 1, low = k > 1, on = kn && mark_ == k + 1, cx = rt ? 112 : 7, cy = low ? 104 : 17; if (code == NONE) continue; const char *lb = lab_of(code);
        if (on) { char v[14]; v[0] = 0; if (mac_on >= 0) { cati(v, (int)(mac[mac_on][k] * 100.0f + 0.5f)); cat(v, "%"); } else val_of(v, code); shorten(v); const int vw = 6 * slen(v), vx = rt ? cx - 9 - vw : cx + 11; box(vx - 2, cy - 5, vw + 3, 11, 0); tag(vx, cy - 3, v, 7); }
        text(rt ? 121 - 6 * slen(lb) : 0, low ? 113 : 1, lb, on ? 7 : c); dial(cx, cy, mac_on >= 0 ? mac[mac_on][k] : dial_of(code), on ? 7 : c); }
}
static void menu(int b)
{
    const int c = sel_ + 1; u8 l[12]; const int n = pages_of(b, l); text(1, 1, "PAGES", c); right(119, 1, "SELECT", c + 8); box(0, 10, N, 1, c);
    const int by = n > 9 ? 9 : n > 7 ? 10 : 14; for (int i = 0; i < n; i++) if (l[i] == page_) tag(2, 15 + by * i, PAGE[l[i]].name, c); else text(2, 15 + by * i, PAGE[l[i]].name, c);
    for (int i = 13; i < 107; i += 2) cell(58, i, c + 8);
    for (int i = 0; i < 4; i++) { const int code = PAGE[page_].k[i]; if (code == NONE) continue; char v[14]; val_of(v, code); text(63, 15 + 23 * i, lab_of(code), c + 8); right(119, 24 + 23 * i, v, c); }
    box(0, 109, N, 1, c); cent(112, "LET GO: OPEN", c);
}
#include "land.c"
#include "boot.c"
static const char *const HP[PAGES] = {[P_FILT2] = "A SLOW LFO ON THE SPEED OF FILTER'S LFO, SO ITS SWEEP NEVER KEEPS THE SAME TIME.", [P_SET] = "HOW THE FM-1 ITSELF BEHAVES. IT IS KEPT, AND NO DRONE CHANGES IT.", [P_MIDI2] = "WHERE THE STRIKES GO BY MIDI, WHEN MIDI IS AT STRK OR BOTH. PLAY STRIKES THEM.", [P_CRIN] = "WHAT COMES IN AT CROW'S TWO INPUTS: PULSES THAT STRIKE, OR VOLTAGES THAT MOVE SOMETHING. NEEDS USB HOST.", [P_ALAP] = "WHILE PLAY RUNS, A SLOW LEAD FINDS ITS WAY IN THE SCALE, WITH KEYS SOUND AND MEEND. IT NEEDS A STRING THAT IS OFF.", [P_JRNY] = "WHILE PLAY RUNS, THE DRONE TURNS SLOWLY INTO THE NEXT ONE: ITS TUNING, ITS SOUNDS, ITS SPACE.", [P_TIDE] = "EVERY STRING BUT A GOES OUT OF TUNE AND COMES HOME, EACH AT ITS OWN RATE. ONCE IN EVERY TIDE THEY ARE ALL PURE TOGETHER.", [P_KA] = "A IS STRUCK IN A PATTERN WHILE PLAY RUNS. BELOW: THE LAST EIGHT SECONDS. ITS STEPS AND TONE: THE NEXT PAGE.", [P_KB] = "B IS STRUCK IN A PATTERN OF ITS OWN WHILE PLAY RUNS. ITS STEPS AND TONE: THE NEXT PAGE.", [P_ANS] = "THE STRINGS RING WITH WHAT IS STRUCK. AND WHERE THE STRIKES GO.", [P_FILTER] = "THE WHOLE DRONE THROUGH ONE FILTER, BEFORE THE ECHO AND THE REVERB. ITS CURVE, OVER THE STRINGS' HARMONICS.", [P_RAGA] = "THE SCALES, IN GROUPS. KNOB 1: THE GROUP. KNOB 2: THE SCALE. BELOW: ITS NOTES, AND THE STRINGS AMONG THEM.", [P_DRONE] = "THE STRINGS AS PETALS. A STRING THAT BEATS TURNS. IN TUNE IT STANDS STILL. A WHITE KEY ADDS ONE, PLAY PLUCKS THEM.", [P_LAND] = "THE STRINGS LIE ON THE WATER. EACH SWELLS AS IT BEATS AND IS FLAT IN TUNE. ALL IN TUNE: THE STAR.", [P_JF] = "JUST FRIENDS, THROUGH CROW ON THE USB PORT. EACH VOICE IS A STRING AND FOLLOWS ITS TUNING.", [P_CROW] = "CROW'S FOUR OUTPUTS, A KNOB EACH: A STRING'S PITCH, ITS BEAT AS A SLOW WAVE, OR A PULSE AT EACH PLUCK.", [P_MIDI] = "EACH STRING ON ITS OWN MIDI CHANNEL, BENT TO ITS TUNING. THE SYNTH NEEDS THE SAME BEND RANGE.", [P_USB] = "WHAT THE USB PORT IS FOR, AND WHAT IS ON IT.",
    [P_ABOUT] = "WHICH BUILD THIS IS. KNOB 1 RIGHT: THE MANUAL, THEN THE MAKER'S MARK.", [P_WHO] = "THE MAKER'S MARK. STILL STRINGS SOUND WHERE THEY PASS THROUGH THE OX.", [P_BOOK] = "POINT A PHONE AT IT: THE WHOLE MANUAL.", [P_PRESETS] = "TURN TO A DRONE, THEN LOAD. YOUR SA STAYS. ON THE FM-1 THE SOUND DIPS AS ONE IS SAVED."};
EXPORT(panel) const u8 *panel(float dt)
{
    t_ += dt; memset(px, 0, sizeof px); own_ink = 0; turned();
    if (!home() && t_ - t_page > page_time() && PAGE[page_].b != B_GLO && page_ != P_PRESETS && menu_on() < 0) { page_ = last_[B_HOME]; mark_ = 0; }
    if (boot_t * 1000.0f < BOOT_MS) { boot_t += dt; if (boot_t * 1000.0f < BOOT_MS) { boot_page(); return px; } boot_t = 9.0f; }
    const int m = menu_on();
    if (down_[B_UP] && !down_[B_SAVE] && (h_t || t_ - t_down[B_UP] > 0.4f)) { used_[B_UP] = 1; if (h_t) card(h_t, h_s, 0); else { card(PAGE[page_].name, HP[page_] ? HP[page_] : "TURN A KNOB, OR PRESS A BUTTON OR A KEY, TO READ WHAT IT DOES. NOTHING CHANGES UNTIL YOU LET GO.", 0); } }
    else if (down_[B_SAVE] && !used_[B_SAVE] && t_ - t_down[B_SAVE] > 0.5f) card("SAVE AND", H_SAVE, 0);
    else if (m >= 0) { used_[m] = 1; menu(m); }
    else if (page_ == P_ABOUT) { char a[160]; a[0] = 0; cat(a, UN_BUILD "\nBY THEO DAINIS\nMADE WITH CLAUDE\nGPL-3.0  " UN_ID "\n"); if (load_) { cat(a, "LOAD "); cati(a, load_); cat(a, "%  H"); cati(a, cap_); cat(a, cores_ > 1 ? " 2C" : " 1C"); } else cat(a, " "); cat(a, "\nKNOB 1 RIGHT: THE\nMANUAL, THE MARK"); card("UNARI", a, 0); }
    else if (page_ == P_BOOK) { book_page(); own_ink = 1; }
    else if (page_ == P_LAND) { land_page(dt); own_ink = 1; }
    else if (page_ == P_WHO) { mark_page(); own_ink = 1; }
    else if (home() || mac_on >= 0) deck(t_ - t_alone < 2.5f);
    else if (page_ == P_RAGA) { head_line(); scales(); foot(); }
    else { head(); if (page_ == P_PRESETS) { presets(); box(0, 109, N, 1, sel_ + 1); cent(112, kp_ask > 0 ? "REPLACE? TURN SAVE" : t_ - t_word < 1.4f ? word_ : slot_ >= SLOTS ? KIND_[kind_of(slot_ - SLOTS)] : "YOURS", sel_ + 1); } else { if (!sn_ok) figure(1), memset(px, 0, sizeof px), head(); picture(); foot(); } }
    return px;
}
EXPORT(lights) const u8 *lights(void)
{
    static u8 l[41]; for (int i = 0; i < 41; i++) l[i] = i < 14; l[14 + 0] = 1;
    for (int b = 0; b < 10; b++) if (PAGE[page_].b == b) l[b] = 2; l[B_PLAY] = play_ ? 2 : 1; l[B_REC] = rec_ ? 2 : 1; l[B_DN] = oct_ < 0 ? 2 : 1; l[B_UP] = oct_ > 0 ? 2 : 1; if (down_[B_SAVE]) l[B_SAVE] = 2;
    const u8 *nt; const int nn = notes_(&nt); for (int k = 0; k < 27; k++) { u8 *q = &l[14 + k]; if (black(k)) { const int n = nth(k); *q = n == 0 ? st.on[sel_] && plucky(st.s[sel_][S_SOUND]) : n == 1 ? (st.on[sel_] && !ru[sel_].still ? 2 : 0) : n >= 4 && n < 9 ? (mac_on == n - 4 ? 2 : 0) : n == 9 ? (mute_ & 1) * 2 : n == 10 ? (mute_ & 2) : 0; continue; }
        const int w = nth(k), r = nt[w % nn], o = w / nn - 1 + oct_ + 2; *q = r == 0; for (int i = 0; i < STRINGS; i++) if (st.on[i] && st.s[i][S_RATIO] == r && st.s[i][S_OCT] == o) *q = 2; }
    return l;
}
static float out_[2][UN_MIXN];
/* the settings, with what the held macros push */
static SW_HOT void pushed(void)
{
    if (jx_ < 1.0f) for (int k = 0; k < G_N; k++) ge[k] = (float)jo_.g[k] + (float)(st.g[k] - jo_.g[k]) * jq_;
    else for (int k = 0; k < G_N; k++) ge[k] = (float)st.g[k];
    for (int m = 0; m < 5; m++) for (int j = 0; j < 4; j++) { if (m != mac_on) { mac[m][j] *= 0.996f; if (mac[m][j] < 0.002f) mac[m][j] = 0; } if (mac[m][j] > 0) { const int g = MAC[m][j].g; ge[g] += mac[m][j] * (float)MAC[m][j].d; if (ge[g] < 0) ge[g] = 0; if (ge[g] > (float)GP[g].max) ge[g] = GP[g].max; } }
    ci_push();
}
/* the drone moving on with no sound made: n blocks of 32. For the site's pictures */
EXPORT(quiet) void quiet(int n) { while (n-- > 0) { pushed(); control(); for (int i = 0; i < STRINGS; i++) if (ru[i].live) for (int h = 0; h < HARM; h++) { osc_t *o = &ru[i].o[h]; o->a += (float)BLOCK * o->da; o->p += (float)BLOCK * o->dp; o->q += (float)BLOCK * o->dq; } } }
EXPORT(mix) const float *mix(int n)                           /* n: a multiple of 32, at most 2048. Left, then right from 2048 on */
{
    for (int i = 0; i + BLOCK <= n && i < UN_MIXN; i += BLOCK) {
        journey((float)BLOCK / SR); alap((float)BLOCK / SR); pushed();
        block(&out_[0][i], &out_[1][i]);
        gear_tick();
    }
    return out_[0];
}
/* what is kept: the seven drones, which are used, the look. The host saves these bytes when save_due says, and puts them back before it plays */
static struct { u8 mark[4], used[SLOTS], look, day, stay, gn, pad; drone_t d[SLOTS]; } keep_;      /* gn: how many settings of its own a drone has */
EXPORT(save_buf) void *save_buf(void) { return &keep_; }
EXPORT(save_size) int save_size(void) { return (int)sizeof keep_; }
EXPORT(save_due) int save_due(void) { if (!due_) return 0; due_ = 0; memcpy(keep_.mark, "UN5", 4); keep_.gn = G_N; memcpy(keep_.used, slot_used, SLOTS); keep_.look = look_; keep_.day = day_; keep_.stay = (u8)stay_old(); for (int i = 0; i < SLOTS; i++) keep_.d[i] = slots_[i]; return 1; }
static int sane(const drone_t *d) { for (int k = 0; k < G_N; k++) if (d->g[k] < 0 || d->g[k] > GP[k].max) return 0; for (int i = 0; i < STRINGS; i++) { if (d->on[i] > 1 || d->twin[i] > 1) return 0; for (int k = 0; k < S_N; k++) if (d->s[i][k] < 0 || d->s[i][k] > SP[k].max) return 0; } return 1; }
/* what the browser versions before this kept: the same, each drone with fewer settings; before UN5 the drones began two bytes sooner. Opened, each new setting is as it comes */
static void from_older(int gs, int sooner)
{
    static u8 o[sizeof keep_]; const u8 *p = o + ((const u8 *)keep_.d - (const u8 *)&keep_) - sooner; memcpy(o, &keep_, sizeof o);
    for (int i = 0; i < SLOTS; i++) { drone_t *d = &keep_.d[i]; drone_clear(d); memcpy(d->g, p, (u32)gs * 2); p += gs * 2; memcpy(d->s, p, sizeof d->s); p += sizeof d->s; memcpy(d->on, p, STRINGS); p += STRINGS; memcpy(d->twin, p, STRINGS); p += STRINGS; }
    keep_.mark[2] = '5'; keep_.gn = G_N;
}
EXPORT(save_open) int save_open(void) { if (keep_.mark[0] == 'U' && keep_.mark[1] == 'N') { const int m = keep_.mark[2] - '1'; static const u8 GN[4] = {G_N1, G_N2, G_N3, G_N4}; if (m >= 0 && m < 4) from_older(GN[m], 2); else if (m == 4 && keep_.gn < G_N) from_older(keep_.gn, 0); } if (keep_.mark[0] != 'U' || keep_.mark[1] != 'N' || keep_.mark[2] != '5' || keep_.gn != G_N) return 0; for (int i = 0; i < SLOTS; i++) if (keep_.used[i] == 1 && sane(&keep_.d[i])) { slots_[i] = keep_.d[i]; slot_used[i] = 1; } look_ = (u8)(keep_.look % LOOKS); day_ = keep_.day == 1; stay_from(keep_.stay % 3); return 1; }
EXPORT(init) void init(void) { sound_init(); gear_init(); drone_clear(&st); drone_made(&st, 0); for (int i = 0; i < STRINGS; i++) { ru[i].t = 99; ru[i].f = 0; } slot_ = SLOTS; has_old = 0; for (int k = 0; k < G_N; k++) ge[k] = (float)st.g[k]; }
EXPORT(probe) float probe(int w, int i) { switch (w) { case 0: return ru[i].f; case 1: return beat_now(i); case 2: return st.on[i]; case 3: return ru[i].still; case 4: return sel_; case 5: return page_; case 6: return st.g[i]; case 7: return st.s[sel_][i]; case 8: return play_; case 9: return sa_hz(); case 10: return PAGES; case 11: return (float)petals(i); case 12: return MADES; case 13: return slot_ < SLOTS ? -1 : slot_ - SLOTS; default: return 0; } }
EXPORT(show) void show(int p) { go(lim(p, 0, PAGES - 1)); }
/* the cards that do not fit: none, or the tests say so */
static int long_(const char *t) { if (!t) return 0; for (int n = 0; ; t++) { if (*t && *t != ' ' && *t != '\n') { if (++n > 19) return 1; } else n = 0; if (!*t) break; } return 0; }
static int over(const char *t) { char o[9][20]; return t && (wrap(t, o, 8) > 7 || long_(t)); }
EXPORT(cards) int cards(void) { int n = over(H_WHITE.s) + over(H_SAVE), m = 0; for (int i = 0; i < G_N; i++) { n += over(H_G[i]); m += !H_G[i]; } for (int i = 0; i < S_N; i++) { n += over(H_S[i]); m += !H_S[i]; } for (int i = 0; i < GE_N; i++) { n += over(H_GE[i]); m += !H_GE[i]; } for (int i = 0; i < 11; i++) n += over(H_KEY[i].s); for (int i = 0; i < 14; i++) n += over(H_BTN[i].s); for (int i = 0; i < 3; i++) n += over(H_LEFT[i].s); for (int i = 0; i < PAGES; i++) n += over(HP[i]); return n * 100 + m; }
/* for the FM-1's app: may a knob that is turned quickly take bigger steps? Only where there is far to go */
EXPORT(far_) int far_(int r) { const int c = r < 3 ? NONE : PAGE[page_].k[r - 3]; return mac_on < 0 && c != NONE && c < X_SLOT && par(c)->max > 40 && par(c)->f != F_WORD; }
EXPORT(hush) void hush(void) { play_ = 0; for (int q = 0; q < KNOTES; q++) kn_[q].left = 0; for (int i = 0; i < STRINGS; i++) { st.on[i] = 0; ru[i].live = 0; } delay_purge(&dl); }      /* (an update begins) */
