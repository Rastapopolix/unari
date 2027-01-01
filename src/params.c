/* Everything that is set: the whole drone's (g) and each string's (s). Part of unari.c's unit. An amount is 0 to 20, as in the rest of the family.
 * FIXED once a release saves them: only add to the end of each list. */
enum { STRINGS = 6, HARM = 32 };
enum { G_BEATS, G_TONE, G_ECHO, G_REVERB, G_STR, G_AIR, G_KEYS, G_SRATE, G_SDEP, G_SDEST, G_SSPR, G_SHR, G_SHD, G_ETIME, G_EFB, G_ETONE, G_EWOB, G_RDEC, G_RSIZE, G_RDAMP, G_CHO,
       G_WARP, G_JIT, G_HISS, G_SAT, G_DRIVE, G_GFB, G_MOT, G_MRATE, G_CYC, G_ORD, G_LOOSE, G_FORCE, G_AUTO, G_EVERY, G_RANGE, G_TIMER, G_KMODE, G_LIMIT, G_SA, G_FINE, G_TUNING,
       G_NAMES, G_FLOOR, G_LOCK, G_PITCH, G_RAGA, G_LEAD, G_MEEND, G_BREATH, G_CUT, G_RES, G_LRATE, G_LDEP,
       G_KPAT, G_KSND, G_KSPD, G_KLEV, G_KSTP, G_KHIT, G_KLOO, G_KTONE, G_KB, G_ANS = G_KB + 8, G_KECHO, G_KREV, G_KWID, /* (strike A's eight, then B's) */ G_TIDE, G_TTIME, G_TAT, G_JRNY, G_JTIME, G_JREST, G_JORD, G_ALAP, G_APACE, G_ARNGE, G_AREST, G_SWR, G_SWD, G_SWS,
       G_N, G_N1 = G_RAGA, G_N2 = G_BREATH, G_N3 = G_CUT, G_N4 = G_KPAT };      /* G_N1 to G_N4: how many the browser versions that did not say had */
enum { S_RATIO, S_BEAT, S_OCT, S_LEVEL, S_PAN, S_ECHO, S_REV, S_GLIDE, S_SOUND, S_TONE, S_ATT, S_REL, S_LOW, S_HIGH, S_ODD, S_STR, S_BUZZ, S_HGT, S_FALL, S_AIR, S_TO, S_AMT, S_TIME, S_N };
enum { TANPURA, REED, BOW, VOICE, SINE, BOWL, METAL, SITAR, SAROD, VEENA, SANTOOR, SARANGI, BANSURI, SHEHNAI, CHANT, SHOMYO, HORN, SHO, SOUNDS };
enum { F_PCT, F_OFF, F_MID, F_WORD, F_BEAT, F_RATIO, F_OCT, F_SEC, F_HZ, F_NOTE, F_CENT, F_MIN, F_RAGA, F_CUT, F_SPD, F_STEP, F_NUM };   /* how a value reads */
typedef struct { const char *name, *lab; i16 max, def; u8 f; const char *const *w; } par_t;
#define W(...) (const char *const[]){__VA_ARGS__}
static const char *const SOUND_[SOUNDS] = {"TANPURA", "REED", "BOW", "VOICE", "SINE", "BOWL", "METAL", "SITAR", "SAROD", "VEENA", "SANTOOR", "SARANGI", "BANSURI", "SHEHNAI", "CHANT", "SHOMYO", "HORN", "SHO"};
static const char *const LEAD_[SOUNDS + 1] = {"AS IS", "TANPURA", "REED", "BOW", "VOICE", "SINE", "BOWL", "METAL", "SITAR", "SAROD", "VEENA", "SANTOOR", "SARANGI", "BANSURI", "SHEHNAI", "CHANT", "SHOMYO", "HORN", "SHO"};
enum { RAGAS = 28, INDIAN = 24 };
static const char *const PAT_[7] = {"OFF", "HAN", "EVERY", "EUCLID", "DRIFT", "MOTOR", "BEATS"};
static const char *const HIT_[11] = {"WOOD", "CLAVE", "KICK", "TOM", "SHAKER", "BONSHO", "KEISU", "CHIME", "GONG", "ANVIL", "PIPE"};
static const par_t GP[G_N] = {
    [G_BEATS] = {"BEATS", "BEAT", 20, 0, F_OFF, 0}, [G_TONE] = {"DRONE TONE", "TONE", 20, 10, F_MID, 0}, [G_ECHO] = {"ECHO", "ECHO", 20, 6, F_PCT, 0}, [G_REVERB] = {"REVERB", "RVRB", 20, 9, F_PCT, 0},
    [G_STR] = {"STRINGS LEVEL", "STRG", 20, 16, F_PCT, 0}, [G_AIR] = {"AIR LEVEL", "AIR", 20, 10, F_PCT, 0}, [G_KEYS] = {"KEYS LEVEL", "KEYS", 20, 16, F_PCT, 0},
    [G_SRATE] = {"SWAY RATE", "RATE", 20, 6, F_SEC, 0}, [G_SDEP] = {"SWAY DEPTH", "DPTH", 20, 0, F_OFF, 0}, [G_SDEST] = {"SWAY DEST", "DEST", 3, 0, F_WORD, W("LEVEL", "TONE", "PAN", "BEATS")}, [G_SSPR] = {"SWAY SPREAD", "SPRD", 20, 20, F_PCT, 0},
    [G_SHR] = {"SHIMMER RATE", "RATE", 20, 8, F_PCT, 0}, [G_SHD] = {"SHIMMER DEPTH", "DPTH", 20, 10, F_PCT, 0},
    [G_ETIME] = {"ECHO TIME", "TIME", 20, 12, F_SEC, 0}, [G_EFB] = {"FEEDBACK", "FDBK", 20, 10, F_PCT, 0}, [G_ETONE] = {"ECHO TONE", "TONE", 20, 10, F_PCT, 0}, [G_EWOB] = {"WOBBLE", "WOBL", 20, 5, F_PCT, 0},
    [G_RDEC] = {"DECAY", "DCAY", 20, 13, F_SEC, 0}, [G_RSIZE] = {"SIZE", "SIZE", 20, 16, F_PCT, 0}, [G_RDAMP] = {"DAMP", "DAMP", 20, 9, F_PCT, 0}, [G_CHO] = {"CHORUS", "CHOR", 20, 0, F_OFF, 0},
    [G_WARP] = {"WARP", "WARP", 20, 2, F_OFF, 0}, [G_JIT] = {"JITTER", "JITR", 20, 1, F_OFF, 0}, [G_HISS] = {"HISS", "HISS", 20, 0, F_OFF, 0}, [G_SAT] = {"SATURATE", "SATR", 20, 6, F_PCT, 0},
    [G_DRIVE] = {"DRIVE", "DRIV", 20, 0, F_OFF, 0}, [G_GFB] = {"GRIND FEEDBACK", "FDBK", 20, 0, F_OFF, 0}, [G_MOT] = {"MOTOR", "MOTR", 20, 0, F_OFF, 0}, [G_MRATE] = {"MOTOR RATE", "RATE", 20, 7, F_HZ, 0},
    [G_CYC] = {"CYCLE", "CYCL", 20, 8, F_SEC, 0}, [G_ORD] = {"ORDER", "ORDR", 5, 0, F_WORD, W("ROUND", "UP", "DOWN", "RAND", "ALL", "STRUM")}, [G_LOOSE] = {"LOOSE", "LOOS", 20, 6, F_PCT, 0}, [G_FORCE] = {"FORCE", "FRCE", 20, 15, F_PCT, 0},
    [G_AUTO] = {"AUTO", "AUTO", 1, 0, F_WORD, W("OFF", "ON")}, [G_EVERY] = {"EVERY", "EVRY", 20, 8, F_SEC, 0}, [G_RANGE] = {"RANGE", "RNGE", 20, 8, F_PCT, 0}, [G_TIMER] = {"TIMER", "TIMR", 5, 0, F_MIN, 0},
    [G_KMODE] = {"KEYS MODE", "MODE", 1, 0, F_WORD, W("ADD", "PLAY")}, [G_LIMIT] = {"LIMIT", "LIMT", 3, 1, F_WORD, W("3", "5", "7", "UNDER")}, [G_SA] = {"SA", "SA", 24, 12, F_NOTE, 0}, [G_FINE] = {"SA FINE", "FINE", 100, 50, F_CENT, 0},
    [G_TUNING] = {"TUNING", "TUNE", 5, 0, F_WORD, W("OWN", "PA", "MA", "NI", "SA", "SCALE")}, [G_NAMES] = {"NAMES", "NAME", 1, 0, F_WORD, W("3/2", "PA")}, [G_FLOOR] = {"FLOOR", "FLOR", 20, 20, F_PCT, 0}, [G_LOCK] = {"LOCK TIME", "LOCK", 20, 9, F_SEC, 0},
    [G_PITCH] = {"PITCH", "PTCH", 48, 24, F_MID, 0}, [G_RAGA] = {"SCALE", "SCL", RAGAS, 0, F_RAGA, 0}, [G_LEAD] = {"KEYS SOUND", "SND", SOUNDS, 0, F_WORD, LEAD_}, [G_MEEND] = {"MEEND", "MEND", 20, 5, F_SEC, 0}, [G_BREATH] = {"BREATH", "BRTH", 20, 12, F_SEC, 0},
    [G_CUT] = {"CUTOFF", "CUT", 48, 48, F_CUT, 0}, [G_RES] = {"RESONANCE", "RES", 20, 4, F_PCT, 0}, [G_LRATE] = {"LFO RATE", "RATE", 20, 6, F_SEC, 0}, [G_LDEP] = {"LFO DEPTH", "DPTH", 20, 0, F_OFF, 0},
    [G_KPAT] = {"PATTERN A", "PTRN", 6, 0, F_WORD, PAT_}, [G_KSND] = {"STRIKE A", "SND", 10, 0, F_WORD, HIT_}, [G_KSPD] = {"SPEED A", "SPD", 20, 10, F_SPD, 0}, [G_KLEV] = {"LEVEL A", "LEVL", 20, 14, F_PCT, 0},
    [G_KSTP] = {"STEPS A", "STEP", 15, 15, F_STEP, 0}, [G_KHIT] = {"HITS A", "HITS", 16, 5, F_NUM, 0}, [G_KLOO] = {"LOOSE A", "LOOS", 20, 4, F_PCT, 0}, [G_KTONE] = {"TONE A", "TONE", 20, 10, F_MID, 0},
    [G_KPAT + 8] = {"PATTERN B", "PTRN", 6, 0, F_WORD, PAT_}, [G_KSND + 8] = {"STRIKE B", "SND", 10, 6, F_WORD, HIT_}, [G_KSPD + 8] = {"SPEED B", "SPD", 20, 10, F_SPD, 0}, [G_KLEV + 8] = {"LEVEL B", "LEVL", 20, 14, F_PCT, 0},
    [G_KSTP + 8] = {"STEPS B", "STEP", 15, 15, F_STEP, 0}, [G_KHIT + 8] = {"HITS B", "HITS", 16, 5, F_NUM, 0}, [G_KLOO + 8] = {"LOOSE B", "LOOS", 20, 4, F_PCT, 0}, [G_KTONE + 8] = {"TONE B", "TONE", 20, 10, F_MID, 0},
    [G_ANS] = {"ANSWER", "ANSW", 20, 8, F_OFF, 0}, [G_KECHO] = {"STRIKE ECHO", "ECHO", 20, 5, F_PCT, 0}, [G_KREV] = {"STRIKE REVERB", "RVRB", 20, 9, F_PCT, 0}, [G_KWID] = {"STRIKE WIDTH", "WIDE", 20, 8, F_PCT, 0},
    [G_TIDE] = {"TIDE", "TIDE", 20, 0, F_OFF, 0}, [G_TTIME] = {"TIDE TIME", "TIME", 20, 10, F_SEC, 0}, [G_TAT] = {"AT REST", "REST", 3, 0, F_WORD, W("OFF", "PLUCK", "A", "B")},
    [G_JRNY] = {"JOURNEY", "GO", 2, 0, F_WORD, W("OFF", "SLOTS", "KIND")}, [G_JTIME] = {"JOURNEY TIME", "TIME", 20, 10, F_SEC, 0}, [G_JREST] = {"JOURNEY REST", "REST", 20, 6, F_SEC, 0}, [G_JORD] = {"JOURNEY ORDER", "ORDR", 2, 0, F_WORD, W("ROUND", "BACK", "RAND")},
    [G_ALAP] = {"ALAP", "ALAP", 3, 0, F_WORD, W("OFF", "LOW", "MID", "HIGH")}, [G_APACE] = {"ALAP PACE", "PACE", 20, 8, F_PCT, 0}, [G_ARNGE] = {"ALAP RANGE", "RNGE", 20, 10, F_PCT, 0}, [G_AREST] = {"ALAP REST", "REST", 20, 10, F_SEC, 0},
    [G_SWR] = {"LFO 2 RATE", "RATE", 20, 8, F_SEC, 0}, [G_SWD] = {"LFO 2 DEPTH", "DPTH", 20, 0, F_OFF, 0}, [G_SWS] = {"LFO 2 SHAPE", "SHAP", 1, 0, F_WORD, W("SINE", "WANDER")}};
static const par_t SP[S_N] = {
    [S_RATIO] = {"RATIO", "RATO", 18, 0, F_RATIO, 0}, [S_BEAT] = {"BEAT", "BEAT", 160, 80, F_BEAT, 0}, [S_OCT] = {"OCTAVE", "OCT", 4, 2, F_OCT, 0}, [S_LEVEL] = {"STRING LEVEL", "LEVL", 20, 15, F_PCT, 0},
    [S_PAN] = {"PAN", "PAN", 20, 10, F_MID, 0}, [S_ECHO] = {"ECHO SEND", "ECHO", 20, 10, F_PCT, 0}, [S_REV] = {"REVERB SEND", "RVRB", 20, 10, F_PCT, 0}, [S_GLIDE] = {"GLIDE", "GLID", 20, 6, F_SEC, 0},
    [S_SOUND] = {"SOUND", "SND", SOUNDS - 1, 0, F_WORD, SOUND_}, [S_TONE] = {"TONE", "TONE", 20, 12, F_PCT, 0}, [S_ATT] = {"ATTACK", "ATK", 20, 9, F_SEC, 0}, [S_REL] = {"RELEASE", "RELS", 20, 10, F_SEC, 0},
    [S_LOW] = {"LOW", "LOW", 20, 10, F_MID, 0}, [S_HIGH] = {"HIGH", "HIGH", 20, 10, F_MID, 0}, [S_ODD] = {"ODD", "ODD", 20, 10, F_MID, 0}, [S_STR] = {"STRETCH", "STCH", 20, 0, F_OFF, 0},
    [S_BUZZ] = {"BUZZ", "BUZZ", 20, 15, F_OFF, 0}, [S_HGT] = {"HEIGHT", "HGHT", 20, 12, F_PCT, 0}, [S_FALL] = {"FALL", "FALL", 20, 10, F_PCT, 0}, [S_AIR] = {"AIR", "AIR", 20, 0, F_OFF, 0},
    [S_TO] = {"MORPH TO", "TO", SOUNDS - 1, REED, F_WORD, SOUND_}, [S_AMT] = {"MORPH AMOUNT", "AMNT", 20, 0, F_OFF, 0}, [S_TIME] = {"MORPH TIME", "TIME", 20, 0, F_SEC, 0}};
#undef W
/* the ratios within an octave, in order of pitch: how high a prime each needs, and its name in sargam (a small letter: the lower of the two) */
typedef struct { u8 n, d, p; const char *s; } rat_t;
static const rat_t RAT[19] = {{1, 1, 3, "SA"}, {16, 15, 5, "re"}, {9, 8, 3, "RE"}, {8, 7, 7, "RE+"}, {7, 6, 7, "ga-"}, {6, 5, 5, "ga"}, {5, 4, 5, "GA"}, {9, 7, 7, "GA+"}, {4, 3, 3, "MA"}, {7, 5, 7, "ma-"}, {45, 32, 5, "ma"},
    {3, 2, 3, "PA"}, {14, 9, 7, "dh-"}, {8, 5, 5, "dha"}, {5, 3, 5, "DHA"}, {7, 4, 7, "ni-"}, {16, 9, 3, "ni"}, {9, 5, 5, "ni+"}, {15, 8, 5, "NI"}};
enum { R_SA = 0, R_GA = 6, R_MA = 8, R_PA = 11, R_7 = 15, R_NI = 18 };
static const u8 KEYS_[4][7] = {{0, 2, 8, 11, 16}, {0, 2, 6, 8, 11, 14, 18}, {0, 2, 4, 8, 11, 14, 15}, {0, 1, 3, 8, 13, 16}}, KEYS_N[4] = {5, 7, 7, 6};      /* what the white keys play, at each LIMIT */
/* the scales: the ten thaats, then ragas. Which notes a raga has is not the raga: how it moves among them is yours. first: what the tanpura's first string is, for it.
 * Notes as places in RAT, pure as the family of 2, 3 and 5 has them. FIXED: only add to the end */
#define N7(a, b, c, d, e, f, g) {a, b, c, d, e, f, g}, 7
#define N6(a, b, c, d, e, f) {a, b, c, d, e, f}, 6
#define N5(a, b, c, d, e) {a, b, c, d, e}, 5
enum { n_S = 0, n_r = 1, n_R = 2, n_g = 5, n_G = 6, n_m = 8, n_M = 10, n_P = 11, n_d = 13, n_D = 14, n_n = 17, n_N = 18 };
static const struct { const char *name, *lab, *say; u8 n[7], c, first; } RAGA[RAGAS] = {
    {"BILAWAL", "BILA", "S R G m P D N", N7(n_S, n_R, n_G, n_m, n_P, n_D, n_N), R_PA}, {"KHAMAJ", "KHAM", "S R G m P D n", N7(n_S, n_R, n_G, n_m, n_P, n_D, n_n), R_PA}, {"KAFI", "KAFI", "S R g m P D n", N7(n_S, n_R, n_g, n_m, n_P, n_D, n_n), R_PA},
    {"ASAVARI", "ASAV", "S R g m P d n", N7(n_S, n_R, n_g, n_m, n_P, n_d, n_n), R_PA}, {"BHAIRAVI", "BHVI", "S r g m P d n", N7(n_S, n_r, n_g, n_m, n_P, n_d, n_n), R_PA}, {"BHAIRAV", "BHRV", "S r G m P d N", N7(n_S, n_r, n_G, n_m, n_P, n_d, n_N), R_PA},
    {"KALYAN (YAMAN)", "YAMN", "S R G M P D N", N7(n_S, n_R, n_G, n_M, n_P, n_D, n_N), R_PA}, {"MARWA", "MARW", "S r G M D N", N6(n_S, n_r, n_G, n_M, n_D, n_N), R_NI}, {"POORVI", "POOR", "S r G M P d N", N7(n_S, n_r, n_G, n_M, n_P, n_d, n_N), R_PA}, {"TODI", "TODI", "S r g M P d N", N7(n_S, n_r, n_g, n_M, n_P, n_d, n_N), R_PA},
    {"BHUPALI", "BHUP", "S R G P D", N5(n_S, n_R, n_G, n_P, n_D), R_PA}, {"DURGA", "DRGA", "S R m P D", N5(n_S, n_R, n_m, n_P, n_D), R_PA}, {"MALKAUNS", "MALK", "S g m d n", N5(n_S, n_g, n_m, n_d, n_n), R_MA}, {"HANSADHWANI", "HANS", "S R G P N", N5(n_S, n_R, n_G, n_P, n_N), R_PA},
    {"SHIVRANJANI", "SHIV", "S R g P D", N5(n_S, n_R, n_g, n_P, n_D), R_PA}, {"MEGH", "MEGH", "S R m P n", N5(n_S, n_R, n_m, n_P, n_n), R_PA}, {"CHANDRAKAUNS", "CHAN", "S g m d N", N5(n_S, n_g, n_m, n_d, n_N), R_MA}, {"KIRWANI", "KIRW", "S R g m P d N", N7(n_S, n_R, n_g, n_m, n_P, n_d, n_N), R_PA},
    {"CHARUKESHI", "CHAR", "S R G m P d n", N7(n_S, n_R, n_G, n_m, n_P, n_d, n_n), R_PA}, {"MADHUVANTI", "MADH", "S R g M P D N", N7(n_S, n_R, n_g, n_M, n_P, n_D, n_N), R_PA}, {"AHIR BHAIRAV", "AHIR", "S r G m P D n", N7(n_S, n_r, n_G, n_m, n_P, n_D, n_n), R_PA}, {"LALIT", "LALT", "S r G m M d N", N7(n_S, n_r, n_G, n_m, n_M, n_d, n_N), R_MA},
    {"BAIRAGI", "BAIR", "S r m P n", N5(n_S, n_r, n_m, n_P, n_n), R_PA}, {"GUJARI TODI", "GUJR", "S r g M d N", N6(n_S, n_r, n_g, n_M, n_d, n_N), R_NI},
    /* Japan's: ritsu and ryo are shomyo's own */
    {"RITSU", "RITS", "S R m P D", N5(n_S, n_R, n_m, n_P, n_D), R_PA}, {"RYO", "RYO", "S R G P D", N5(n_S, n_R, n_G, n_P, n_D), R_PA}, {"MIYAKOBUSHI", "MIYA", "S r m P d", N5(n_S, n_r, n_m, n_P, n_d), R_PA}, {"IWATO", "IWAT", "S r m M n", N5(n_S, n_r, n_m, n_M, n_n), R_MA}};
#undef N7
#undef N6
#undef N5
typedef struct { i16 g[G_N], s[STRINGS][S_N]; u8 on[STRINGS], twin[STRINGS]; } drone_t;      /* one drone: what is saved, loaded, and undone */
static drone_t st;
/* the built-in drones. A string: ratio, octave (-2 .. 2), beats x 10, sound, level, pan. Then up to six of the drone's own settings */
/* what the keys, RATIO and AUTO have to choose from: the raga's notes, or LIMIT's ratios */
static int notes_(const u8 **o) { const int r = st.g[G_RAGA]; if (r) { *o = RAGA[r - 1].n; return RAGA[r - 1].c; } *o = KEYS_[st.g[G_LIMIT]]; return KEYS_N[st.g[G_LIMIT]]; }
/* UNDER: the overtones' ratios upside down, 8/7, 4/3, 8/5, the undertones of an SA above; and 16/15 and 16/9 */
static int allowed(int q) { static const u8 L[3] = {3, 5, 7}; const int r = st.g[G_RAGA]; if (!r && st.g[G_LIMIT] == 3) { for (int i = 0; i < 6; i++) if (KEYS_[3][i] == q) return 1; return 0; } if (!r) return RAT[q].p <= L[st.g[G_LIMIT]]; for (int i = 0; i < RAGA[r - 1].c; i++) if (RAGA[r - 1].n[i] == q) return 1; return 0; }
typedef struct { const char *name; struct { signed char r, o, b, k, l, p; } s[STRINGS]; struct { u8 k; signed char v; } g[7]; } made_t;
#define NO {-1, 0, 0, 0, 0, 0}
#define TAN(f) {{R_SA, -1, 0, TANPURA, 15, 10}, {f, -1, 0, TANPURA, 15, 7}, {R_SA, 0, 0, TANPURA, 14, 9}, {R_SA, 0, 5, TANPURA, 14, 12}, NO, NO}
static const made_t MADE[] = {      /* in their kinds (KIND_). Nothing saves a place in this list: it may change */
    /* INDIA */
    {"PA", {{R_SA, -1, 0, TANPURA, 16, 10}, {R_PA, -1, 0, TANPURA, 16, 7}, {R_SA, 0, 0, TANPURA, 15, 9}, {R_SA, 0, 5, TANPURA, 15, 12}, NO, NO}, {{0, 0}}},
    {"MA", {{R_SA, -1, 0, TANPURA, 16, 10}, {R_MA, -1, 0, TANPURA, 16, 7}, {R_SA, 0, 0, TANPURA, 15, 9}, {R_SA, 0, 5, TANPURA, 15, 12}, NO, NO}, {{0, 0}}},
    {"NI", {{R_SA, -1, 0, TANPURA, 16, 10}, {R_NI, -1, 0, TANPURA, 14, 7}, {R_SA, 0, 0, TANPURA, 15, 9}, {R_SA, 0, 5, TANPURA, 15, 12}, NO, NO}, {{0, 0}}},
    {"TWO TAN", {{R_SA, -1, 0, TANPURA, 16, 4}, {R_PA, -1, 0, TANPURA, 15, 3}, {R_SA, 0, 0, TANPURA, 15, 5}, {R_SA, -1, 3, TANPURA, 14, 16}, {R_PA, -1, 4, TANPURA, 14, 17}, {R_SA, 0, 6, TANPURA, 14, 15}}, {{G_CYC, 6}, {G_LOOSE, 12}}},
    {"SHRUTI", {{R_SA, -1, 0, REED, 16, 10}, {R_PA, -1, 0, REED, 13, 8}, {R_SA, 0, 0, REED, 13, 12}, {R_SA, 0, 7, REED, 9, 6}, NO, NO}, {{G_REVERB, 6}, {G_ECHO, 0}}},
    {"YAMAN", TAN(R_PA), {{G_RAGA, 7}, {G_TUNING, 5}, {G_LEAD, 1 + SITAR}, {G_NAMES, 1}, {G_MEEND, 7}}},
    {"BHAIRAV", TAN(R_PA), {{G_RAGA, 6}, {G_TUNING, 5}, {G_LEAD, 1 + BANSURI}, {G_NAMES, 1}, {G_MEEND, 9}, {G_REVERB, 12}}},
    {"MALKNS", TAN(R_MA), {{G_RAGA, 13}, {G_TUNING, 5}, {G_LEAD, 1 + SARANGI}, {G_NAMES, 1}, {G_MEEND, 10}}},
    {"MARWA", TAN(R_NI), {{G_RAGA, 8}, {G_TUNING, 5}, {G_LEAD, 1 + SAROD}, {G_NAMES, 1}, {G_MEEND, 8}}},
    {"SHEHNAI", {{R_SA, 0, 0, SHEHNAI, 14, 10}, {R_PA, -1, 0, SHEHNAI, 11, 6}, {R_SA, 0, 6, SHEHNAI, 11, 14}, {R_SA, -1, 0, REED, 13, 10}, NO, NO}, {{G_RAGA, 1}, {G_LEAD, 1 + SHEHNAI}, {G_NAMES, 1}, {G_REVERB, 8}, {G_ECHO, 0}, {G_MEEND, 8}}},
    {"MANDAL", {{R_SA, -1, 0, SANTOOR, 14, 6}, {R_SA, 0, 0, SANTOOR, 14, 8}, {n_R, 0, 0, SANTOOR, 14, 11}, {R_GA, 0, 0, SANTOOR, 14, 13}, {R_PA, 0, 0, SANTOOR, 14, 15}, NO}, {{G_ORD, 5}, {G_CYC, 12}, {G_RAGA, 11}, {G_LEAD, 1 + SANTOOR}, {G_REVERB, 12}, {G_NAMES, 1}}},
    /* AMBIENT */
    {"DREAM", {{R_SA, -1, 0, SINE, 16, 10}, {R_PA, 0, 0, SINE, 13, 6}, {R_7, 0, 0, SINE, 12, 14}, {2, 1, 0, SINE, 9, 4}, {3, 1, 0, SINE, 8, 16}, NO}, {{G_LIMIT, 2}, {G_REVERB, 4}, {G_ECHO, 0}, {G_WARP, 0}, {G_JIT, 0}}},
    {"STRINGS", {{R_SA, -2, 0, BOW, 16, 10}, {R_PA, -2, 2, BOW, 14, 5}, {R_SA, -1, 0, BOW, 14, 14}, {R_GA, -1, 0, BOW, 11, 7}, {R_NI, -1, 0, BOW, 9, 13}, NO}, {{G_REVERB, 14}, {G_SDEP, 9}, {G_SHD, 15}, {G_ECHO, 9}}},
    {"BOWLS", {{R_SA, -1, 0, BOWL, 16, 10}, {R_PA, -1, 6, BOWL, 14, 5}, {2, 0, 0, BOWL, 13, 15}, {R_7, 0, 9, BOWL, 10, 8}, NO, NO}, {{G_REVERB, 14}, {G_CYC, 14}, {G_LOOSE, 18}, {G_ORD, 3}, {G_ECHO, 10}, {G_LIMIT, 2}}},
    {"CHOIR", {{R_SA, -1, 0, VOICE, 16, 10}, {R_PA, -1, 0, VOICE, 14, 5}, {R_SA, 0, 4, VOICE, 13, 15}, {R_GA, 0, 0, VOICE, 11, 7}, {2, 1, 0, SINE, 7, 13}, NO}, {{G_REVERB, 15}, {G_SDEP, 7}, {G_CHO, 6}, {G_ECHO, 8}}},
    /* INDUSTRIAL */
    {"ENGINE", {{R_SA, -2, 0, BOW, 18, 10}, {R_SA, -2, 5, REED, 15, 13}, {R_PA, -2, 0, REED, 12, 6}, {R_7, -2, 0, BOW, 10, 14}, NO, NO}, {{G_DRIVE, 10}, {G_MOT, 9}, {G_GFB, 5}, {G_REVERB, 6}, {G_ECHO, 2}, {G_LIMIT, 2}}},
    {"FURNACE", {{R_SA, -2, 0, REED, 18, 10}, {R_PA, -2, 12, REED, 15, 7}, {1, -1, 0, BOW, 9, 14}, {R_7, 0, 0, METAL, 8, 4}, {10, 0, 0, METAL, 6, 16}, NO}, {{G_DRIVE, 15}, {G_GFB, 9}, {G_REVERB, 8}, {G_AIR, 16}, {G_ECHO, 4}, {G_CYC, 18}, {G_LOOSE, 20}}},
    {"WIRES", {{R_SA, -1, 0, METAL, 14, 10}, {R_PA, -1, 8, METAL, 12, 4}, {4, 0, 0, METAL, 9, 16}, {R_SA, -2, 0, SINE, 16, 10}, NO, NO}, {{G_REVERB, 15}, {G_ECHO, 12}, {G_SHD, 18}, {G_CYC, 16}, {G_ORD, 3}, {G_LIMIT, 2}, {G_DRIVE, 3}}},
    /* TIBET */
    {"MONKS", {{R_SA, -1, 0, CHANT, 16, 10}, {R_SA, -1, 3, CHANT, 15, 4}, {R_SA, -1, -5, CHANT, 15, 16}, {R_SA, -1, 8, CHANT, 13, 7}, {R_SA, 0, 0, BOWL, 9, 13}, NO}, {{G_REVERB, 11}, {G_ECHO, 0}, {G_LEAD, 1 + CHANT}, {G_CYC, 20}}},
    {"HORNS", {{R_SA, -2, 0, HORN, 17, 5}, {R_SA, -2, 7, HORN, 16, 15}, {R_SA, -1, 0, HORN, 11, 10}, {R_SA, -1, 4, CHANT, 12, 10}, NO, NO}, {{G_REVERB, 14}, {G_ECHO, 3}, {G_LEAD, 1 + SHEHNAI}, {G_BREATH, 15}}},
    /* JAPAN */
    {"SHOMYO", {{R_SA, -1, 0, SHOMYO, 16, 10}, {R_SA, -1, 5, SHOMYO, 14, 4}, {R_SA, -1, -8, SHOMYO, 14, 16}, {R_PA, -2, 0, SHOMYO, 12, 8}, {R_SA, 1, 0, BOWL, 8, 13}, NO}, {{G_REVERB, 13}, {G_ECHO, 0}, {G_RAGA, 25}, {G_LEAD, 1 + SHOMYO}, {G_MEEND, 10}, {G_CYC, 20}}},
    {"SHO", {{R_SA, 1, 0, SHO, 14, 10}, {n_R, 1, 0, SHO, 13, 6}, {n_G, 1, 0, SHO, 12, 14}, {R_PA, 1, 0, SHO, 13, 4}, {n_D, 1, 0, SHO, 11, 16}, NO}, {{G_REVERB, 12}, {G_ECHO, 0}, {G_RAGA, 26}, {G_LEAD, 1 + SHOMYO}, {G_MEEND, 10}, {G_BREATH, 10}}}};
#undef NO
enum { MADES = sizeof MADE / sizeof *MADE, SLOTS = 7, KINDS = 5 };
static const char *const KIND_[KINDS] = {"INDIA", "AMBIENT", "INDUSTRIAL", "TIBET", "JAPAN"}; static const u8 KIND_AT[KINDS + 1] = {0, 11, 15, 18, 20, MADES};
static void string_new(drone_t *d, int i) { for (int k = 0; k < S_N; k++) d->s[i][k] = SP[k].def; d->on[i] = d->twin[i] = 0; }
static void sound_set(drone_t *d, int i, int k) { static const u8 BZ[SOUNDS] = {[TANPURA] = 15, [SITAR] = 12, [VEENA] = 5}; if (d->s[i][S_SOUND] == BANSURI && k != BANSURI && d->s[i][S_AIR] == 6) d->s[i][S_AIR] = 0; d->s[i][S_SOUND] = (i16)k; d->s[i][S_BUZZ] = BZ[k]; if (k == BANSURI) d->s[i][S_AIR] = 6; }
static void drone_clear(drone_t *d) { for (int k = 0; k < G_N; k++) d->g[k] = GP[k].def; for (int i = 0; i < STRINGS; i++) string_new(d, i); }
static void drone_made(drone_t *d, int m)
{
    const made_t *a = &MADE[lim(m, 0, MADES - 1)]; const i16 sa = d->g[G_SA], fine = d->g[G_FINE], names = d->g[G_NAMES], km = d->g[G_KMODE];
    drone_clear(d); d->g[G_SA] = sa; d->g[G_FINE] = fine; d->g[G_NAMES] = names; d->g[G_KMODE] = km;      /* your SA stays, whichever drone */
    for (int i = 0; i < STRINGS; i++) if (a->s[i].r >= 0) {
        i16 *s = d->s[i]; s[S_RATIO] = a->s[i].r; s[S_OCT] = (i16)(a->s[i].o + 2); s[S_BEAT] = (i16)(80 + a->s[i].b); sound_set(d, i, a->s[i].k); s[S_LEVEL] = a->s[i].l; s[S_PAN] = a->s[i].p;
        if (a->g[0].k == G_DRIVE && a->s[i].k == METAL) s[S_AIR] = 8;
        d->on[i] = 1; d->twin[i] = a->s[i].b != 0;
    }
    for (int j = 0; j < 7 && (a->g[j].k || a->g[j].v); j++) d->g[a->g[j].k] = a->g[j].v;
}
