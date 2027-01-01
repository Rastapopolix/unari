/* The sound: six strings, each a bank of 32 harmonics, every one a pair a hair apart, one a side. A sound is only how loud each harmonic is, and how
 * that moves (amp). Two harmonics of each string are worked out again every block, so all of them every 16 (11 ms), and glide between.
 * Then MOTOR, GRIND and FILTER over them all, Reel's chorus, echo, reverb and tape. Part of unari.c's unit. */
/* One point going round a circle does for both sides. They are f0 x 0.99984 and x 1.00016, so the one is as far behind the middle as the other is ahead, z, which grows slowly:
 * sin(x - z) and sin(x + z) are sin x cos z -+ cos x sin z. s is sin x; c is cos x half a sample early, which makes going round two multiplies, not four (k = 2 sin(w / 2));
 * strings() puts the half sample back, for all of a string's harmonics at once. ch: cos(w / 2). p, q: a cos z and a sin z / ch, and dp, dq how they move, a sample */
typedef struct { float a, da, c, s, k, ch, z, p, q, dp, dq; } osc_t;
typedef struct { osc_t o[HARM]; float f, df, env, t, hit, gain, pan, lift, turn, mph, bp, br, r1[3], r2[3]; u8 live, held, temp, still; } run_t;      /* f: where it is now, df: that from pure. live: sounding, or dying away */
static run_t ru[STRINGS];
static float lv_[HARM][5], ph_[HARM], pk_[HARM];             /* powers of a harmonic's number, and where it shimmers from */
static float rg_[STRINGS][HARM];                             /* what a strike has woken in them (strike.c) */
static float ge[G_N];                                        /* the drone's settings as they sound: the macros' push added (panel.c) */
static float now_, sway_, shim_, mot_, brake_ = 1.0f, fade_ = 1.0f;
static u32 tick_; static Rng rn = {7u};
static u8 play_, mute_, braking; static float pl_at; static int pl_i; static float au_at, tm_left;
static Delay dl; static Reverb rv SW_POOL; static Chorus ch; static Tape tp;      /* (SW_POOL: large, and not zeroed at power-on: sound_init sets it) */
#define GL_ONE 12000.0f                                       /* 1.0 in GRIND's loop, which is kept in 16 bits, as the echo is */
static i16 *pool_, *gl_[2]; static int pool_n;                /* the echo's memory and GRIND's: the FM-1's app gives them (app/app.c), out of what it has */
#ifndef UN_DEVICE
static i16 pool_mem[POOL_SAMPLES], gl_mem[2][16384];
#endif
static float gl_lp[2], gl_hp[2]; static u32 gl_w; static float dc_[2];
static int cap_ = HARM;                                       /* how many harmonics a string has: fewer while the FM-1 is short of time (shed_) */
/* the maths once each, in the FM-1's fast memory, not a copy at every use */
/* JOURNEY: the drone on its way from jo_ to st, which is already where it is going. jx_ is how far, 0 to 1, and 1 when it is there; jq_ the same, setting out and arriving gently */
static drone_t jo_; static float jx_ = 1.0f, jq_ = 1.0f, jf0_[STRINGS];
static SW_HOT float sj_(int i, int k) { const float b = (float)st.s[i][k]; if (jx_ >= 1.0f || !jo_.on[i]) return b; if (!st.on[i]) return (float)jo_.s[i][k]; return (float)jo_.s[i][k] + (b - (float)jo_.s[i][k]) * jq_; }
static SW_HOT float ex_(float x) { return fm_expf(x); }
static SW_HOT float e2_(float x) { return fm_exp2f(x); }
static SW_HOT float si_(float x) { return fm_sinf(x); }
static SW_HOT float co_(float x) { return fm_cosf(x); }
SW_INLINE float k20(float v) { return v * 0.05f; }
static float rnd01(void) { return 0.5f + 0.5f * rng_f(&rn); }
static int pick_(int n) { return (int)(rnd01() * 0.9999f * (float)n); }
static SW_HOT float secs_env(float v) { return 0.05f * e2_(0.42f * v); }        /* 0.05 to 17 s */
static SW_HOT float secs_glide(float v) { return v < 0.5f ? 0.0f : 0.12f * e2_(0.45f * v); }      /* to a minute */
static SW_HOT float secs_long(float v) { return 3.0f * e2_(0.3f * v); }          /* 3 s to 3 min */
static float secs_cycle(float v) { return 1.5f * e2_(0.17f * v); }        /* 1.5 to 16 s */
static SW_HOT float secs_hush(float v) { return 1.5f * e2_(0.22f * v); }     /* 1.5 to 32 s */
static SW_HOT float secs_go(float v) { return 10.0f * e2_(0.35f * v); }       /* 10 s to 21 min */
static SW_HOT float secs_stay(float v) { return v < 0.5f ? 0.0f : 3.0f * e2_(0.38f * v); }      /* to 10 min */
static SW_HOT float secs_breath(float v) { return v < 0.5f ? 0.0f : 2.0f * e2_(0.2f * v); }      /* 2.3 to 32 s */
static SW_HOT float secs_echo(float v) { return 0.06f * e2_(0.22f * v); }        /* 0.06 to 1.3 s */
static SW_HOT float hz_motor(float v) { return 0.12f * e2_(0.32f * v); }         /* 0.12 to 10 Hz */
static SW_HOT float hz_cut(float v) { return 60.0f * e2_(v * (1.0f / 6.0f)); }         /* FILTER's: 60 Hz to 15 kHz, a whole tone a step */
static SW_HOT float secs_lfo(float v) { return 60.0f * e2_(-0.46f * v); }          /* its LFO: a minute to a tenth of a second */
static SW_HOT float secs_lfo2(float v) { return 300.0f * e2_(-0.31f * v); }        /* the slow LFO on its speed: five minutes to four seconds */
static const u8 TIMER_[6] = {0, 15, 30, 60, 120, 180};
static SW_HOT float sa_hz(void) { return 440.0f * e2_(((float)(st.g[G_SA] + 36 - 69) + 0.01f * (float)(st.g[G_FINE] - 50) + 0.5f * (ge[G_PITCH] - 24.0f)) / 12.0f); }
static SW_HOT float pure_hz(const i16 *s) { const rat_t *r = &RAT[s[S_RATIO]]; static const float O[5] = {0.25f, 0.5f, 1, 2, 4}; return sa_hz() * O[s[S_OCT]] * (float)r->n / (float)r->d; }
/* how far each string goes when BEATS pulls the whole drone apart: never the first, and no two alike */
static const float APART[STRINGS] = {0, 0.37f, -0.53f, 0.71f, -0.89f, 1.13f};
static SW_HOT float beat_set(int i) { return 0.1f * (float)(st.s[i][S_BEAT] - 80) + APART[i] * 0.02f * ge[G_BEATS] * ge[G_BEATS] * 0.5f; }
static SW_HOT float beat_now(int i) { return ru[i].df * (float)RAT[st.s[i][S_RATIO]].d; }      /* beats a second, as they are heard now */
/* TIDE: every string out of tune and back, B once in the time it takes, C twice .. F five times, the lowest slowest, and A not at all. They set out slowly and come home slowly, all in the
 * same moment; td_ is where in it they are, 0 to 1 */
static float td_, td_was;
static SW_HOT float tide(int i)
{
    static const signed char N_[STRINGS] = {0, 1, -2, 3, -4, 5}; const float d = ge[G_TIDE]; if (d <= 0 || !i || ru[i].temp) return 0;
    { const float p = (td_ < 0.06f ? 0 : td_ > 0.94f ? 1.0f : (td_ - 0.06f) / 0.88f), u = p - si_(TWO_PI * p) * (1.0f / TWO_PI); return 0.0125f * d * d * si_(PI * (float)N_[i] * u); }
}
/* and how much of its own BEAT a string keeps meanwhile: none as they come home, so that all of them are pure */
static SW_HOT float ebb(void) { float q; if (ge[G_TIDE] <= 0) return 1.0f; q = ((td_ < 0.5f ? td_ : 1.0f - td_) - 0.06f) / 0.12f; return q <= 0 ? 0 : q >= 1.0f ? 1.0f : q * q * (3.0f - 2.0f * q); }
static SW_HOT float secs_tide(float v) { return 20.0f * e2_(0.295f * v); }      /* 20 s to 20 min */
static SW_HOT float gauss(float x) { return x > 4.0f || x < -4.0f ? 0.0f : ex_(-0.5f * x * x); }
static SW_HOT float formant(float f, float c, float w) { const float x = (f - c) / w; return x > 3.0f || x < -3.0f ? 0.0f : ex_(-x * x); }
/* harmonic h (0 is the string's own pitch, at f hertz) of sound k */
static SW_HOT float amp1(const run_t *r, const i16 *s, int k, int h, float f, float m)
{
    const float n = (float)(h + 1), t = r->t;
    switch (k) {
    case TANPURA: return t > 40.0f ? 0.0f : 0.8f * lv_[h][0] * pk_[h] * ex_(-t * (0.17f + 0.002f * n * n));
    case REED: return 0.36f * lv_[h][1] * (ex_(f * -0.00038f) * (1.0f + 0.7f * formant(f, 900, 420))) * (0.85f + 0.15f * m);
    case BOW: return 0.6f * lv_[h][2] * ex_(f * -0.00072f) * (1.0f + 0.8f * formant(f, 430, 130) + 0.5f * formant(f, 1150, 270)) * m * m;
    case VOICE: return 0.62f * lv_[h][3] * (formant(f, 520 + 140 * si_(now_ * 0.19f + r->pan), 160) + 0.6f * formant(f, 1000 + 260 * si_(now_ * 0.13f), 200) + 0.2f * formant(f, 2650, 330) + 0.12f) * (0.8f + 0.2f * m) * ex_(f * -0.00025f);
    case SINE: return h == 0 ? 0.55f : h == 1 ? 0.13f * m : h == 2 ? 0.07f * m : 0.0f;
    case BOWL: return (h == 0 ? 0.16f : 0.05f * lv_[h][2] * m) + (h < 9 ? 0.9f * lv_[h][2] * r->hit * ex_(-t * (0.11f + 0.09f * n)) : 0.0f);
    case SITAR: return t > 30.0f ? 0.0f : 0.8f * lv_[h][1] * pk_[h] * ex_(-t * (0.34f + 0.006f * n * n));
    case SAROD: return t > 15.0f ? 0.0f : 0.98f * lv_[h][2] * pk_[h] * (1.0f + 0.6f * formant(f, 330, 160)) * ex_(-t * (0.95f + 0.09f * n) - f * 0.00012f);
    case VEENA: return t > 30.0f ? 0.0f : 0.95f * lv_[h][0] * pk_[h] * (1.0f + 0.4f * formant(f, 260, 120)) * ex_(-t * (0.26f + 0.014f * n * n));
    case SANTOOR: return t > 12.0f ? 0.0f : 0.8f * lv_[h][2] * (h < 9 ? 1.0f : 0.4f) * ex_(-t * (0.75f + 0.1f * n) - f * 0.0001f) * (0.7f + 0.3f * m);
    case SARANGI: return 0.56f * lv_[h][3] * ex_(f * -0.00036f) * (0.35f + formant(f, 720, 210) + 0.9f * formant(f, 1450, 330) + 0.5f * formant(f, 2700, 480)) * (0.7f + 0.3f * m);
    case BANSURI: return h == 0 ? 0.42f * (0.9f + 0.1f * m) : h == 1 ? 0.13f * m : h == 2 ? 0.07f * m : h < 6 ? 0.02f * m : 0.0f;
    case SHEHNAI: return 0.52f * lv_[h][4] * ex_(f * -0.0003f) * (0.3f + 1.1f * formant(f, 1150, 420) + 0.7f * formant(f, 2500, 650)) * (0.85f + 0.15f * m);
    /* the deep Tibetan voice: a period doubled, so each second overtone is weaker, and the mouth set to bring out the 5th and the 10th, two thirds high above the note */
    case CHANT: { const float w = 0.5f + 0.5f * si_(now_ * 0.55f + 0.35f * (float)(r - ru)); return (h & 1 ? 1.0f : 0.68f) * (0.5f * lv_[h][2] * ex_(f * -0.0015f) + (0.16f + 0.12f * w) * gauss((n - 5.0f) * 1.5f) + (0.3f - 0.12f * w) * gauss((n - 10.0f) * 1.5f) + 0.05f * gauss((n - 20.0f) * 0.6f)) * (0.8f + 0.2f * m); }
    /* a man's plain voice on long vowels, o to a and back */
    case SHOMYO: { const float w = 0.5f + 0.5f * si_(now_ * 0.42f + 0.5f * (float)(r - ru)); return 0.75f * lv_[h][3] * (formant(f, 400 + 280 * w, 130) + 0.55f * formant(f, 780 + 380 * w, 170) + 0.22f * formant(f, 2600, 300) + 0.1f) * (0.85f + 0.15f * m) * ex_(f * -0.0003f); }
    /* the long horn: dark, and brighter as the breath swells */
    case HORN: return 0.62f * lv_[h][1] * ex_(f * -(0.0042f - 0.0026f * r->br)) * (0.7f + 0.9f * formant(f, 210, 110)) * (0.9f + 0.1f * m);
    /* the mouth organ: most of it in the 2nd and 4th partials */
    case SHO: { static const float P[8] = {0.2f, 0.5f, 0.17f, 0.36f, 0.09f, 0.13f, 0.05f, 0.08f}; return h < 8 ? 0.62f * P[h] * (0.9f + 0.1f * m) * ex_(f * -0.00012f) : 0.03f * lv_[h][1]; }
    default: return 0.4f * lv_[h][4] * ex_(f * -0.0004f) * m * m + 0.8f * lv_[h][4] * r->hit * ex_(-t * (0.4f + 0.03f * n) - f * 0.0002f);
    }
    (void)s;
}
static SW_HOT float stretch_of(int k) { return k == SANTOOR ? 0.0003f : k == BOWL ? 0.055f : k == METAL ? 0.021f : 0.0f; }
static SW_HOT float amp2(int i, const i16 *s, int h, float f)
{
    run_t *r = &ru[i]; const float n = (float)(h + 1), dep = 0.076f * ge[G_SHD], m = 1.0f - dep * (0.5f + 0.5f * si_(shim_ * (0.6f + 0.09f * n) + ph_[h] + (float)i)); float a, x;
    if (f > 11000.0f || h >= cap_) return 0.0f;
    a = amp1(r, s, s[S_SOUND], h, f, m);
    if (s[S_AMT] && s[S_TO] != s[S_SOUND]) { x = k20((float)s[S_AMT]); if (s[S_TIME]) x *= 0.5f - 0.5f * co_(r->mph); a += (amp1(r, s, s[S_TO], h, f, m) - a) * x; }
    if (s[S_BUZZ]) {                                          /* the jivari: a band of overtones that starts high and comes down as the string dies. On a sound that is held it goes up and down slowly */
        const int pl = s[S_SOUND] == TANPURA || s[S_SOUND] == SITAR || s[S_SOUND] == VEENA; const float top = 4.0f + 1.4f * (float)s[S_HGT], c = 4.5f + top * (pl ? ex_(-r->t / (0.4f + 0.16f * (float)s[S_FALL])) : 0.5f + 0.5f * si_(now_ * 6.2832f / secs_long((float)s[S_FALL]) + (float)i));
        x = gauss((n - c) / (2.2f + 0.12f * c)) * k20((float)s[S_BUZZ]); a += pl ? (r->t > 40.0f ? 0.0f : 0.36f * x * ex_(-0.22f * r->t) * (0.75f + 0.25f * m)) : 0.09f * x; }
    a *= ex_(f * -0.00055f * (e2_(0.33f * (float)(12 - s[S_TONE]) + 0.3f * (10.0f - ge[G_TONE])) - 1.0f) * (s[S_TONE] < 12 || ge[G_TONE] < 10.0f ? 1.0f : 0.4f));
    if (h < 2) a *= k20((float)s[S_LOW]) * 2.0f; else if (h > 5) a *= k20((float)s[S_HIGH]) * k20((float)s[S_HIGH]) * 4.0f;
    x = 0.1f * (float)(s[S_ODD] - 10); if (h && x > 0 && (h & 1)) a *= 1.0f - x; if (h && x < 0 && !(h & 1)) a *= 1.0f + x;
    return a;
}
static SW_HOT float amp(int i, int h, float f)
{
    float a = 0; const int way = jx_ < 1.0f && jo_.on[i];     /* on a journey: from the one sound to the other */
    if (!way || st.on[i]) a = amp2(i, st.s[i], h, f);
    if (way) { const float b = amp2(i, jo_.s[i], h, f); a = st.on[i] ? b + (a - b) * jq_ : b; }
    a += rg_[i][h];
    return a > 1.5f ? 1.5f : a < 1e-6f ? 0.0f : a;            /* (never next to nothing: the FM-1 is slow at that) */
}
SW_INLINE int breathes(int k) { return k >= CHANT && k <= SHO; }
/* a breath, p from 0 to 1 through it: in quickly, held, let go, and a gap. The mouth organ sounds breathing in and out, so it only dips between, and swells */
static SW_HOT float breath_(int k, float p) { const float e = p < 0.5f ? p : 1.0f - p; if (k == SHO) { const float d = e * 9.0f; return (0.34f + 0.66f * (d > 1 ? 1.0f : d * d * (3 - 2 * d))) * (0.7f + 0.3f * p); } if (p > 0.93f) return 0; { float q = p < 0.12f ? p / 0.12f : p > 0.78f ? (0.93f - p) / 0.15f : 1.0f; return q * q * (3 - 2 * q); } }
/* and what shomyo's voice does on it: up into the note from under it, and near the end a slow shake, as cents of its pitch. The tuning underneath is not touched */
static SW_HOT float yuri_(float p, float secs) { const float a = p < 0.14f ? (0.14f - p) / 0.14f : 0, b = p > 0.5f && p < 0.93f ? (p - 0.5f) * 2.3f : 0; return -110.0f * a * a + 26.0f * b * si_(6.2832f * 2.6f * (p - 0.5f) * secs); }
static int plucky(int k) { return k == TANPURA || (k >= BOWL && k <= SANTOOR); }
static float hit_[STRINGS];                                   /* how hard each was plucked since Just Friends last heard (jf.c) */
static u8 strk_[STRINGS];                                     /* how many times each has begun to sound, round and round: for crow and MIDI (gear.c) */
static void pluck(int i, float v) { hit_[i] = v; strk_[i]++; ru[i].t = 0; ru[i].hit = v; if (!plucky(st.s[i][S_SOUND])) ru[i].lift = 0.8f * v; }
static void string_on(int i) { run_t *r = &ru[i]; if (!r->live) { strk_[i]++; memset(r->o, 0, sizeof r->o); for (int h = 0; h < HARM; h++) r->o[h].c = r->o[h].ch = 1; r->env = 0; r->f = 0; r->t = 99; r->hit = 0; r->live = 1; r->br = 1; r->bp = st.s[i][S_SOUND] == SHO ? 0 : 0.37f * (float)i - (float)(int)(0.37f * (float)i); r->pan = 0.05f * (float)st.s[i][S_PAN]; } }
static void sound_init(void)
{
    for (int h = 0; h < HARM; h++) { const float n = (float)(h + 1); lv_[h][0] = 1.0f / n; lv_[h][1] = fm_powf(n, -0.85f); lv_[h][2] = fm_powf(n, -0.8f); lv_[h][3] = fm_powf(n, -0.6f); lv_[h][4] = fm_powf(n, -0.55f);
        ph_[h] = 0.1f * (float)(h * 37 % 63); pk_[h] = fm_fabsf(si_(n * 0.848f)); }
    
#ifndef UN_DEVICE
    pool_ = pool_mem; pool_n = POOL_SAMPLES; gl_[0] = gl_mem[0]; gl_[1] = gl_mem[1];
#endif
    delay_init(&dl, pool_, pool_n); reverb_init(&rv); chorus_init(&ch); tape_init(&tp); rv.p.type = RV_HALL; ch.p.rate = 0.25f; ch.p.depth = 0.5f; tp.p.rev_hz = -1.0f; dl.p.run = 1.0f;
}
/* PLAY: the plucks, one string after another, never quite even. ROUND: from the second string round to the first, the low SA last, as a tanpura is played */
static void plucks(void)
{
    int l[STRINGS], n = 0, i; const float cyc = secs_cycle(ge[G_CYC]), lo = k20(ge[G_LOOSE]), v = 0.35f + 0.65f * k20(ge[G_FORCE]);
    pl_at -= (float)BLOCK / SR; if (pl_at > 0) return;
    for (i = 0; i < STRINGS; i++) if (st.on[i] && !ru[i].temp && plucky(st.s[i][S_SOUND])) l[n++] = i;
    if (!n) { pl_at = 0.2f; return; }
    if (st.g[G_ORD] == 5) {                                   /* STRUM: a hand across them all, as a swarmandal is played, then a rest */
        if (pl_i >= n) pl_i = 0; pluck(l[pl_i], v * (0.7f + 0.3f * rnd01())); pl_i++; pl_at = pl_i >= n ? cyc * (1.0f + 0.4f * lo * rng_f(&rn)) : 0.07f + 0.09f * lo * rnd01(); return; }
    if (st.g[G_ORD] == 4) { for (i = 0; i < n; i++) pluck(l[i], v * (1.0f - 0.2f * rnd01())); pl_at = cyc * (1.0f + 0.3f * lo * rng_f(&rn)); return; }
    if (pl_i >= n) pl_i = 0;
    i = st.g[G_ORD] == 0 ? (pl_i + 1) % n : st.g[G_ORD] == 2 ? n - 1 - pl_i : st.g[G_ORD] == 3 ? pick_(n) : pl_i;
    pluck(l[i], v * (1.0f - 0.35f * lo * rnd01())); pl_i++;
    { const float g = cyc / ((float)n + 0.7f); pl_at = (pl_i >= n && st.g[G_ORD] < 3 ? 1.7f * g : g) * (1.0f + (0.03f + 0.4f * lo) * rng_f(&rn)); }
}
/* AUTO: every so often one small thing changes, never the lowest SA. How far is RANGE's */
static void wander(void)
{
    au_at -= (float)BLOCK / SR; if (au_at > 0) return; au_at = secs_long(ge[G_EVERY]) * (0.7f + 0.6f * rnd01());
    const int i = 1 + pick_(STRINGS - 1); i16 *s = st.s[i]; const float ra = k20(ge[G_RANGE]); if (st.on[i] && ru[i].temp) return;
    if (!st.on[i]) { if (rnd01() < 0.35f + 0.4f * ra && s[S_LEVEL]) { int n = 0; for (int j = 0; j < STRINGS; j++) n += st.on[j]; if (n && n < 5) { st.on[i] = 1; string_on(i); pluck(i, 0.6f); } } return; }
    switch (pick_(4)) {
    case 0: s[S_BEAT] = (i16)lim(80 + (int)(14.0f * ra * rng_f(&rn)), 0, 160); break;
    case 1: s[S_LEVEL] = (i16)lim(s[S_LEVEL] + (int)(8.0f * ra * rng_f(&rn)), 6, 18); break;
    case 2: s[S_TONE] = (i16)lim(s[S_TONE] + (int)(8.0f * ra * rng_f(&rn)), 4, 18); break;
    default: if (rnd01() < ra) { const u8 *o; const int c = notes_(&o); s[S_RATIO] = o[pick_(c)]; s[S_BEAT] = 80; } }
}
static float lock_[STRINGS];                                  /* LOCK: the beat it still has, going to none */
/* the strings that were not coming along: silent by now */
static void gone_(void) { for (int i = 0; i < STRINGS; i++) if (jo_.on[i] && !st.on[i]) { ru[i].live = 0; ru[i].gain = 0; ru[i].f = 0; } }
static SW_HOT void control(void)
{
    const float dt = (float)BLOCK / SR; const u32 g = tick_++ & 15u;
    now_ += dt; if (now_ > 6000.0f) now_ = 0; shim_ += dt * 0.12f * e2_(0.22f * ge[G_SHR]); if (shim_ > 6000.0f) shim_ = 0;
    sway_ += dt / secs_long(20.0f - ge[G_SRATE]); if (sway_ >= 1.0f) sway_ -= 1.0f;
    for (int i = 0; i < STRINGS; i++) if (st.on[i] && !ru[i].live && !braking) string_on(i);      /* before the plucks: a new string is not plucked yet */
    if (jx_ < 1.0f) { jx_ += dt / secs_go(ge[G_JTIME]); if (jx_ >= 1.0f) { jx_ = 1.0f; gone_(); } jq_ = jx_ * jx_ * (3.0f - 2.0f * jx_); }
    if (ge[G_TIDE] > 0) { td_ += dt / secs_tide(ge[G_TTIME]); if (td_ >= 1.0f) td_ -= 1.0f; } else td_ = 0;
    if (play_) { plucks(); if (st.g[G_AUTO]) wander(); }
    if (tm_left > 0 && (tm_left -= dt) <= 0) { for (int i = 0; i < STRINGS; i++) st.on[i] = 0; st.g[G_TIMER] = 0; play_ = 0; }
    if (braking) { brake_ -= dt / 2.2f; if (brake_ <= 0) { brake_ = 0; braking = 0; play_ = 0; for (int i = 0; i < STRINGS; i++) ru[i].live = 0; delay_purge(&dl); } } else if (brake_ < 1.0f) { brake_ += dt / 1.2f; if (brake_ > 1.0f) brake_ = 1.0f; }
    for (int i = 0; i < STRINGS; i++) {
        run_t *r = &ru[i]; const i16 *s = st.s[i]; if (!r->live) continue;
        const float sw = si_(6.2832f * (sway_ + k20(ge[G_SSPR]) * (float)i / 6.0f)), sd = k20(ge[G_SDEP]); const int dest = st.g[G_SDEST]; float to, k, lvl;
        /* its pitch: gliding there in as long as GLIDE says; pure is pure at the end, not nearly */
        lock_[i] += (0.0f - lock_[i]) * dt * 3.0f / (0.15f + secs_glide(ge[G_LOCK])); if (fm_fabsf(lock_[i]) < 0.012f) lock_[i] = 0;
        const float pure = pure_hz(s), rd = 1.0f / (float)RAT[s[S_RATIO]].d; to = pure + (beat_set(i) * ebb() + tide(i) + lock_[i] + (dest == 3 ? 3.0f * sd * sw * APART[i] : 0.0f)) * rd;
        if (jx_ < 1.0f && jo_.on[i] && jf0_[i] > 0) to = st.on[i] ? jf0_[i] * e2_(jq_ * fm_log2f(to / jf0_[i])) : jf0_[i];
        if (r->f <= 0) r->f = to; k = secs_glide((float)s[S_GLIDE]); k = k <= 0 ? 1.0f : dt * 4.0f / k; if (k > 0.3f) k = 0.3f; r->f += (to - r->f) * k; if (fm_fabsf(to - r->f) < 0.004f) r->f = to; r->df = r->f - pure;
        { const float b = beat_now(i); r->still = fm_fabsf(b) < 0.02f; if (r->still) { r->turn += ((float)(int)(r->turn + 0.5f) - r->turn) * dt * 2.0f; } else r->turn += b * dt; if (r->turn > 64.0f) r->turn -= 64.0f; if (r->turn < 0) r->turn += 64.0f; }
        r->t += dt; r->lift -= r->lift * dt * 0.9f; if (r->lift < 1e-6f) r->lift = 0; if (s[S_TIME]) { r->mph += 6.2832f * dt / secs_long((float)s[S_TIME]); if (r->mph > 6.2832f) r->mph -= 6.2832f; }
        { const int up = (st.on[i] || (jx_ < 1.0f && jo_.on[i])) && (!r->temp || r->held); k = dt * 3.0f / secs_env((float)(up ? s[S_ATT] : s[S_REL])); if (k > 1) k = 1; r->env += ((up ? 1.0f : 0.0f) - r->env) * k; if (!up && r->env < 0.0004f) { r->live = 0; if (r->temp) { st.on[i] = 0; r->temp = 0; } continue; } }
        float cents = 0; if (breathes(s[S_SOUND]) && st.g[G_BREATH]) { const float T = secs_breath(ge[G_BREATH]) * (s[S_SOUND] == SHO || r->temp ? 1.0f : 1.0f + 0.07f * APART[i]); r->bp += dt / T; if (r->bp >= 1.0f) r->bp -= 1.0f; r->br = breath_(s[S_SOUND], r->bp); if (s[S_SOUND] == SHOMYO) cents = yuri_(r->bp, T); } else r->br = 1.0f;
        lvl = k20(sj_(i, S_LEVEL)); if (jx_ < 1.0f) lvl *= !jo_.on[i] ? jq_ : !st.on[i] ? 1.0f - jq_ : 1.0f; lvl *= lvl * 1.6f * r->br; if (r->temp) lvl *= k20(ge[G_KEYS]) * 1.25f; if (!r->temp) lvl *= r->held ? 1.25f : k20(ge[G_FLOOR]); if (dest == 0) lvl *= 1.0f - 0.85f * sd * (0.5f - 0.5f * sw);
        if ((mute_ & 1) || ((mute_ & 2) && st.twin[i])) lvl = 0;
        r->gain += (0.17f * lvl * r->env * (1.0f + r->lift) * brake_ - r->gain) * 0.02f; if (r->gain < 1e-8f) r->gain = 0; to = 0.05f * sj_(i, S_PAN) + (dest == 2 ? 0.5f * sd * sw : 0.0f); r->pan += ((to < 0 ? 0 : to > 1 ? 1 : to) - r->pan) * 0.01f;
        const float stc = sj_(i, S_STR), sta = stretch_of(s[S_SOUND]), B = (jx_ < 1.0f && jo_.on[i] ? st.on[i] ? stretch_of(jo_.s[i][S_SOUND]) + (sta - stretch_of(jo_.s[i][S_SOUND])) * jq_ : stretch_of(jo_.s[i][S_SOUND]) : sta) + 0.00018f * stc * stc, f0 = r->f * (0.25f + 0.75f * brake_) * (cents != 0 ? e2_(cents / 1200.0f) : 1.0f), b1 = 1.0f / (1.0f + B);
        for (u32 h = g; h < HARM; h += 16) {
            const float n = (float)(h + 1), f = f0 * n * (B > 0 ? fm_sqrtf((1.0f + B * n * n) * b1) : 1.0f); float a = amp(i, (int)h, f); if (dest == 1) a *= ex_(-0.00045f * f * sd * (1.0f - sw));
            { osc_t *o = &r->o[h]; const float w = f > 20000.0f ? 0 : TWO_PI * f / SR, sh = si_(0.5f * w), ch_ = co_(0.5f * w); const float x = o->s; float y = (o->c - 0.5f * o->k * x) / o->ch;
                const float q = 1.5f - 0.5f * (x * x + y * y); y *= q; o->s = x * q; o->k = 2.0f * sh; o->ch = ch_; o->c = y * ch_ + o->s * sh;      /* its place kept as the pitch moves */
                if (a > 0 || o->a > 0) o->z += w * (0.00016f * 16.0f * (float)BLOCK); if (o->z > TWO_PI) o->z -= TWO_PI;      /* (not while it is silent: it stands still then) */
                o->da = (a - o->a) * (1.0f / (16.0f * (float)BLOCK)); o->dp = (a * co_(o->z) - o->p) * (1.0f / (16.0f * (float)BLOCK)); o->dq = (a * si_(o->z) / ch_ - o->q) * (1.0f / (16.0f * (float)BLOCK)); } }
    }
}
/* strings first, first + step, ..: added into m, a sum of its own for each core: L, R (dry), their sends to the echo, L and R, and to the reverb */
static float mix_[5][BLOCK], mix2_[5][BLOCK]; static Rng rn2[2] = {{11u}, {5u}};
static SW_HOT void strings(int first, int step, float (*m)[BLOCK])
{
    Rng *const g_ = &rn2[first & 1];
    for (int k = 0; k < 5; k++) for (int j = 0; j < BLOCK; j++) m[k][j] = 0;
    for (int i = first; i < STRINGS; i += step) {
        run_t *r = &ru[i]; float p[2][BLOCK], w[2 * BLOCK + 2]; if (!r->live) continue;      /* w: the two sums side by side, so that the FM-1 fetches one while it multiplies */
        for (int j = 0; j < 2 * BLOCK + 2; j++) w[j] = 0;
        for (int h = 0; h < HARM; h++) {
            osc_t *const o = &r->o[h]; if (fm_fabsf(o->a) < 1e-7f && fm_fabsf(o->da) < 1e-9f) { o->a = o->p = o->q = 0; continue; }
            float c = o->c, s = o->s, u = o->p, v = o->q; const float k = o->k, du = 4.0f * o->dp, dv = 4.0f * o->dq; float *m_ = w;
            for (int j = 0; j < BLOCK; j += 4) {
#define ONE(J) m_[2 * J] += s * u; m_[2 * J + 1] += c * v; c -= k * s; s += k * c;
                ONE(0) ONE(1) ONE(2) ONE(3)
#undef ONE
                u += du; v += dv; m_ += 8;
            }
            m_[1] += c * v; o->c = c; o->s = s; o->p = u; o->q = v; o->a += (float)BLOCK * o->da;
        }
        for (int j = 0; j < BLOCK; j++) { const float a = w[2 * j], b = 0.5f * (w[2 * j + 1] + w[2 * j + 3]); p[0][j] = a - b; p[1][j] = a + b; }
        const float air = sj_(i, S_AIR); if (air > 0 && ge[G_AIR] > 0) for (int j = 0; j < 3; j++) {      /* AIR: noise through its own pitches */
            const float f = r->f * (j == 0 ? 2.0f : j == 1 ? 4.0f : 7.0f), rr = 0.9984f - 0.0007f * (float)j, co = 2.0f * rr * co_(TWO_PI * (f > 9000.0f ? 9000.0f : f) / SR), g = 0.0011f * air * ge[G_AIR]; float a = r->r1[j], b = r->r2[j];
            for (int q = 0; q < BLOCK; q++) { const float o = co * a - rr * rr * b + 0.012f * rng_f(g_); b = a; a = o; p[j & 1][q] += g * o; p[1 - (j & 1)][q] += 0.35f * g * o; } r->r1[j] = a; r->r2[j] = b; }
        const float l = r->gain * (1.2f - r->pan), q = r->gain * (0.2f + r->pan), es = 0.1f * sj_(i, S_ECHO), rs = 0.1f * sj_(i, S_REV);
        for (int j = 0; j < BLOCK; j++) { const float a = l * (p[0][j] + 0.3f * p[1][j]), b = q * (p[1][j] + 0.3f * p[0][j]); m[0][j] += a; m[1][j] += b; m[2][j] += es * a; m[3][j] += es * b; m[4][j] += rs * (a + b); }
    }
}
static float dr_, fb_, mo_;
static SW_HOT void grind(float *L, float *R)                         /* MOTOR's throb, then DRIVE with a loop round it. Strings in tune thicken; out of tune they growl at the beat.
 * The loop's gain is FDBK's alone (lo: DRIVE's is divided out). With DRIVE's in it, a little of both ran away into plain noise */
{
    const float hz = hz_motor(ge[G_MRATE]);
    if (dr_ <= 0 && fb_ <= 0 && mo_ <= 0 && ge[G_DRIVE] <= 0 && ge[G_GFB] <= 0 && ge[G_MOT] <= 0) { mot_ += (float)BLOCK * hz * (1.0f + 0.15f * fm_fabsf(gl_lp[0])) / SR; if (mot_ >= 1.0f) mot_ -= 1.0f; return; }      /* all off: only MOTOR goes round, for the strikes */
    u32 d1 = 10729u, d2 = 8047u;
    for (int j = 0; j < BLOCK; j++) {
        float x = L[j], y = R[j], m, w; dr_ += (k20(ge[G_DRIVE]) - dr_) * 0.0008f; fb_ += (0.55f * k20(ge[G_GFB]) - fb_) * 0.0008f; mo_ += (0.8f * k20(ge[G_MOT]) - mo_) * 0.0008f;
        mot_ += hz * (1.0f + 0.15f * fm_fabsf(gl_lp[0])) / SR; if (mot_ >= 1.0f) mot_ -= 1.0f; m = mot_ < 0.18f ? mot_ * 5.5556f : 1.0f - (mot_ - 0.18f) * 1.2195f; m = 1.0f - mo_ * (1.0f - m * m); x *= m; y *= m;
        if (dr_ > 0.002f || fb_ > 0.002f) {
            const float g = 1.0f + 26.0f * dr_ * dr_, o = 0.42f * dr_, wet = dr_ < 0.12f && fb_ < 0.06f ? 8.0f * (dr_ + 2.0f * fb_) : 1.0f, dk = g < 4.0f ? (g - 1.0f) * 0.3333f : 1.0f, lo = fb_ * (1.0f + 3.0f * dk * fb_ * fb_) / g * (1.0f / GL_ONE), a = x + lo * (float)gl_[1][(gl_w - d1) & 16383u], b = y + lo * (float)gl_[0][(gl_w - d2) & 16383u]; float u = tanh_a(a * g * 2.2f + o), v = tanh_a(b * g * 2.2f + o);
            dc_[0] += 0.0012f * (u - dc_[0]); dc_[1] += 0.0012f * (v - dc_[1]); u -= dc_[0]; v -= dc_[1];
            gl_lp[0] += 0.17f * (u - gl_lp[0]); gl_lp[1] += 0.17f * (v - gl_lp[1]); gl_hp[0] += 0.012f * (gl_lp[0] - gl_hp[0]); gl_hp[1] += 0.012f * (gl_lp[1] - gl_hp[1]);
            gl_[0][gl_w & 16383u] = (i16)(GL_ONE * (gl_lp[0] - gl_hp[0])); gl_[1][gl_w & 16383u] = (i16)(GL_ONE * (gl_lp[1] - gl_hp[1])); gl_w++; w = wet > 1.0f ? 1.0f : wet;
            const float lv = 0.45f / (1.0f + 1.6f * dr_); x += (u * lv - x) * w; y += (v * lv - y) * w;
        }
        L[j] = x; R[j] = y;
    }
    { float *const z[9] = {&dr_, &fb_, &mo_, &gl_lp[0], &gl_lp[1], &gl_hp[0], &gl_hp[1], &dc_[0], &dc_[1]}; for (int j = 0; j < 9; j++) if (fm_fabsf(*z[j]) < 1e-9f) *z[j] = 0; }
}
/* FILTER: the whole drone through one low-pass, 24 dB an octave: two in a row, the second resonant. After the drive, before the echo and the reverb, so what is already in
 * those rings on as it closes. The strings' own sends go through it too (ch 2 to 4), unless the drive has taken them over. CUTOFF is the top of the LFO's sweep: DEPTH goes
 * down from there, six octaves at most. OPEN with no DEPTH, it is out of the way and costs nothing */
static float fl_cut = 48.0f, fl_res, fl_dep, fl_ph, fl_w, fl_a[7], fl_z[5][4], fl_now = 48.0f;      /* fl_now: where it is, in CUTOFF's steps, for the screen */
/* FILTER 2: a slow LFO on the speed of FILTER's LFO, up to eight times slower and eight times faster. WANDER: on its way from one place to another, twice in RATE's time, and
 * never the same way again. fl_rate: how many times its own speed FILTER's LFO goes now */
static float sw_ph, sw_x, sw_a, sw_b = 0.5f, sw_dep, fl_rate = 1.0f; static u8 sw_half; static Rng rn4 = {41u};
static int filt_on(void) { return ge[G_CUT] < 47.5f || ge[G_LDEP] > 0; }
static SW_HOT void filt(float (*m)[BLOCK], int chs)
{
    const float dt = (float)BLOCK / SR; float t[7], d[7]; const int on = filt_on();
    sw_dep += (k20(ge[G_SWD]) - sw_dep) * 0.01f; if (sw_dep < 1e-5f) sw_dep = 0; fl_rate = 1.0f;
    if (sw_dep > 0) {
        sw_ph += dt / secs_lfo2(ge[G_SWR]); if (sw_ph >= 1.0f) sw_ph -= 1.0f;
        const int half = sw_ph >= 0.5f; if (half != sw_half) { sw_half = (u8)half; sw_a = sw_b; sw_b = rng_f(&rn4); }
        const float u = 2.0f * sw_ph - (float)half, to = st.g[G_SWS] ? sw_a + (sw_b - sw_a) * u * u * (3.0f - 2.0f * u) : si_(TWO_PI * sw_ph); sw_x += (to - sw_x) * 0.01f; fl_rate = e2_(3.0f * sw_dep * sw_x); }
    { float q = dt * fl_rate / secs_lfo(ge[G_LRATE]); if (q > 12.0f * dt && fl_rate > 1.0f) q = 12.0f * dt; fl_ph += q; if (fl_ph >= 1.0f) fl_ph -= 1.0f; }      /* (past 12 a second it would be a note) */
    if (!on && fl_w <= 0) { fl_cut = 48.0f; fl_dep = 0; fl_now = 48.0f; fl_res = k20(ge[G_RES]); return; }
    const int fresh = fl_w <= 0; const float w0 = fl_w; fl_w += on ? 0.04f : -0.04f; if (fl_w > 1.0f) fl_w = 1.0f; if (fl_w < 0) fl_w = 0;      /* 18 ms in or out */
    fl_cut += (ge[G_CUT] - fl_cut) * 0.03f; fl_res += (k20(ge[G_RES]) - fl_res) * 0.03f; fl_dep += (k20(ge[G_LDEP]) - fl_dep) * 0.03f;
    fl_now = fl_cut - 36.0f * fl_dep * (0.5f - 0.5f * co_(TWO_PI * fl_ph)); if (fl_now < -3.0f) fl_now = -3.0f;
    { const float w = PI * hz_cut(fl_now) / SR, g = si_(w) / co_(w), k = 1.4f - 1.3f * fl_res * (2.0f - fl_res); t[0] = 1.0f / (1.0f + g * (g + 1.4f)); t[1] = g * t[0]; t[2] = g * t[1]; t[3] = 1.0f / (1.0f + g * (g + k)); t[4] = g * t[3]; t[5] = g * t[4]; t[6] = 1.0f - 0.45f * fl_res; }
    if (fresh) { for (int i = 0; i < 7; i++) fl_a[i] = t[i]; for (int c = 0; c < 5; c++) for (int i = 0; i < 4; i++) fl_z[c][i] = 0; }
    for (int i = 0; i < 7; i++) d[i] = (t[i] - fl_a[i]) * (1.0f / (float)BLOCK);
    for (int c = 0; c < chs; c++) {
        float *const x = m[c], *const z = fl_z[c], a = fl_a[0], b = fl_a[1], e = fl_a[2], p = fl_a[3], q = fl_a[4], r = fl_a[5], v = fl_a[6], w = w0, z0 = z[0], z1 = z[1], z2 = z[2], z3 = z[3]; const float dw = (fl_w - w0) * (1.0f / (float)BLOCK);
        for (int j = 0; j < BLOCK; j++) {
            a += d[0]; b += d[1]; e += d[2]; p += d[3]; q += d[4]; r += d[5]; v += d[6]; w += dw;
            const float i0 = v * x[j] - z1, y0 = a * z0 + b * i0, y1 = z1 + b * z0 + e * i0; z0 = 2.0f * y0 - z0; z1 = 2.0f * y1 - z1;
            const float i1 = y1 - z3, y2 = p * z2 + q * i1, y3 = z3 + q * z2 + r * i1; z2 = 2.0f * y2 - z2; z3 = 2.0f * y3 - z3;
            x[j] += (soft(y3) - x[j]) * w; }
        z[0] = z0; z[1] = z1; z[2] = z2; z[3] = z3; for (int i = 0; i < 4; i++) if (fm_fabsf(z[i]) < 1e-9f) z[i] = 0;
    }
    for (int c = chs; c < 5; c++) for (int i = 0; i < 4; i++) fl_z[c][i] = 0;
    for (int i = 0; i < 7; i++) fl_a[i] = t[i];
}
static float ein_[2][BLOCK], ew_[2][BLOCK], rw_[2][BLOCK], rin_[BLOCK];
/* the second core's part on the FM-1: every other string, and the reverb of the block before (0.7 ms: nobody hears it). In the browser it comes in its turn */
static SW_HOT void side(void *none)
{
    (void)none; strings(1, 2, mix2_);
    for (int j = 0; j < BLOCK; j++) rw_[0][j] = rw_[1][j] = 0;
    reverb_block(&rv, rin_, rw_[0], rw_[1], BLOCK);
}
static int sounds_like(int i) { return st.on[i] && !ru[i].temp && ru[i].live && st.s[i][S_LEVEL] && !(mute_ & 1) && !((mute_ & 2) && st.twin[i]); }
#include "strike.c"
static u8 cores_ = 1;
static SW_HOT void block(float *L, float *R)
{
    dl.p.time = secs_echo(ge[G_ETIME]); dl.p.fb = 0.048f * ge[G_EFB]; dl.p.cutoff = 400.0f * e2_(0.22f * ge[G_ETONE]); dl.p.wobble = k20(ge[G_EWOB]); dl.p.run = brake_ < 0.02f ? 0.02f : brake_;
    rv.p.decay = 0.8f * e2_(0.22f * ge[G_RDEC]); rv.p.size = k20(ge[G_RSIZE]); rv.p.damp = 10000.0f * e2_(-0.2f * ge[G_RDAMP]); ch.p.mix = k20(ge[G_CHO]);
    tp.p.wow = k20(ge[G_WARP]); tp.p.flutter = k20(ge[G_JIT]); { const float h = k20(ge[G_HISS]); tp.p.hiss = 40.0f * h * h; } tp.p.drive = k20(ge[G_SAT]);
    control(); strikes(); reverb_ready(&rv);
    { const int on = UN_SUBMIT(side); strings(0, 2, mix_);
        for (int j = 0; j < BLOCK; j++) ew_[0][j] = ew_[1][j] = 0;      /* the echo, of the block before, as the reverb is: here, while the second core has the reverb still to do */
        delay_block(&dl, ein_[0], ein_[1], ew_[0], ew_[1], BLOCK);
        if (!on) { side(0); cores_ = 1; }
        else if (UN_JOIN()) cores_ = 2;
        else { cores_ = 1; for (int j = 0; j < BLOCK; j++) { for (int k = 0; k < 5; k++) mix2_[k][j] = 0; rw_[0][j] = rw_[1][j] = 0; } } }      /* the second core has stopped: its part left out, once */
    for (int k = 0; k < 5; k++) for (int j = 0; j < BLOCK; j++) mix_[k][j] += mix2_[k][j];
    grind(mix_[0], mix_[1]); filt(mix_, dr_ > 0.12f ? 2 : 5); chorus_block(&ch, mix_[0], mix_[1], BLOCK);
    { const float e = 0.085f * ge[G_ECHO], q = dr_ > 0.12f ? 1.0f : dr_ * 8.0f; for (int j = 0; j < BLOCK; j++) { const float a = mix_[2][j] + (0.5f * mix_[0][j] - mix_[2][j]) * q, b = mix_[3][j] + (0.5f * mix_[1][j] - mix_[3][j]) * q; ein_[0][j] = e * a; ein_[1][j] = e * b; mix_[4][j] += (0.5f * (mix_[0][j] + mix_[1][j]) - mix_[4][j]) * q; } }
    struck(mix_, ein_[0], ein_[1]);
    { const float r = 0.075f * ge[G_REVERB], g = 1.9f * k20(ge[G_STR]) * 1.25f; for (int j = 0; j < BLOCK; j++) { L[j] = g * (mix_[0][j] + ew_[0][j] + r * rw_[0][j]); R[j] = g * (mix_[1][j] + ew_[1][j] + r * rw_[1][j]); } }
    for (int j = 0; j < BLOCK; j++) rin_[j] = 0.8f * mix_[4][j] + 0.3f * (ew_[0][j] + ew_[1][j]);      /* (the next block's reverb) */
    tape_block(&tp, L, R, BLOCK);
}
/* Short of time (the FM-1's app says how much of each half buffer went, in per cent, 345 times a second): the highest harmonics of every string fade out, four at a time, never
 * under eight; nothing stops and nothing clicks. They come back two by two, more slowly each time that turns out to be too soon */
static int load_;
static __attribute__((unused)) void shed_(int pct)      /* (not in the browser) */
{
    enum { S = 345 }; static int over, calm, rest, wait = 2, back = 9999;
    load_ = pct > load_ ? pct : load_ - (tick_ & 15u ? 0 : load_ > pct);
    if (back < 9999) back++;
    if (rest) { rest--; return; }
    over = pct >= 93 ? over + 1 : 0; calm = pct < 84 ? calm + 1 : 0;
    if ((over >= 2 || pct >= 100) && cap_ > 8) { cap_ -= 4; rest = 8; over = calm = 0; if (back < 5 * S && wait < 60) wait *= 2; }
    else if (cap_ < HARM && calm > (pct < 65 ? 1 : wait) * S) { cap_ += 2; calm = 0; back = 0; }
}
