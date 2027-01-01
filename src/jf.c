/* Just Friends, through a monome crow on the USB host: string i is always voice i + 1. Short Lua lines, each ending in a newline, wait in a queue with one writer
 * (jf_tick, in the audio) and one reader (the USB's interrupt: crow_take_). After Carpincho's out.c and Soft Wax's sw_crow.c. Part of unari.c's unit.
 *
 * Nothing is sent before ON; the first use sends crow.reset(). What JF should be doing is worked out again every block and set against what it was last told (jv_), so a
 * line that has to wait is late, never lost.
 * - ii carries 1/1638.3 V, 0.73 cents, and crow cuts the rest off: a voice is sent a whole step and a little past it (volts_).
 * - pitch() moves a voice and does not strike it: LOCK, GLIDE and BEAT. Each voice has its turn eight times a second, and is sent only when its step has changed.
 * - A voice is let go at its own pitch, level 0. mode(0) only for OFF and HOST off: JF rings all six voices each time it goes into mode(1).
 * - After mode(1) JF is left alone for 0.3 s: it rings its voices, and crow gives a message up after two tries. Then one call every 3 ms, never a handful at once.
 * - LEVEL reaches a voice that is held by striking it again at the new level, on its turn.
 * - PLUCK: PLAY plucks only the strings whose sound is a plucked one. The others are struck on JF alone, one after another, once in the pattern's CYCLE. */
#ifndef UN_PUBLISH
#define UN_PUBLISH() __asm__ volatile("" ::: "memory")
#endif
enum { CROWQ = 512, II_EVERY = 4, TURN_EVERY = 28, JF_WAKES = 414 };      /* the last three in blocks: 3 ms, 20 ms, 0.3 s */
#define II_STEP 1638.3f
/* gear.c sets them. hold: a voice sounds as long as its string does; else it is struck when the string is plucked */
static struct { u8 on, level, hold; signed char oct; } jf_ = {0, 16, 0, 0};
static u8 host_on_, crow_here;                                /* USB HOST, as it was asked for; and a crow is there (the app says) */
static char cq_[CROWQ] SW_POOL; static volatile u32 cq_w, cq_r, cq_from;      /* cq_from: what was written before it is for a crow that has gone */
static struct { i16 step, lev; u8 snd; } jv_[STRINGS];             /* each voice, as JF was last told */
static u8 crow_up_, jf_mode_, jf_held_, ii_t_, turn_t_, turn_i_, rest_i_; static int jf_wait_; static float rest_at_;      /* ii_t_: blocks until the next call may go */

static u32 cq_tail(void) { const u32 r = cq_r, f = cq_from; return (int)(f - r) > 0 ? f : r; }
static int crow_wants_(void) { return cq_tail() != cq_w; }
static u32 crow_take_(u8 *b, u32 most)                        /* whole lines, as many as fit */
{
    const u32 w = cq_w, r = cq_tail(); u32 n = 0, end = 0;
    UN_PUBLISH();
    while (r + n != w && n < most) { b[n] = (u8)cq_[(r + n) & (CROWQ - 1)]; if (b[n++] == '\n') end = n; }
    if (!end && n == most) end = n;                           /* (never: no line is so long) */
    cq_r = r + end;
    return end;
}
static int crow_line(const char *s)                           /* 0: no room, nothing written */
{
    const u32 n = (u32)slen(s), w = cq_w;
    if (CROWQ - (w - cq_tail()) < n + 1) return 0;
    for (u32 i = 0; i < n; i++) cq_[(w + i) & (CROWQ - 1)] = s[i];
    cq_[(w + n) & (CROWQ - 1)] = '\n';
    UN_PUBLISH();
    cq_w = w + n + 1;
    return 1;
}
static void decimals(char *o, int v, int unit)                /* v / unit; unit 100: two decimals, 100000: five */
{
    if (v < 0) { cat(o, "-"); v = -v; }
    cati(o, v / unit); cat(o, "."); v %= unit;
    while (unit > 1) { unit /= 10; cati(o, v / unit); v %= unit; }
}
static int step_of(int i)                                     /* where string i is now, in ii's steps from C3. (r->f has GLIDE, LOCK and BEAT in it) */
{
    const float x = (fm_log2f(ru[i].f * (1.0f / 130.8128f)) + (float)jf_.oct) * II_STEP;
    return lim((int)(x + (x < 0 ? -0.5f : 0.5f)), -16000, 16000);
}
static void volts_(char *o, int step) { const float v = ((float)step + (step < 0 ? -0.3f : 0.3f)) * (100000.0f / II_STEP); decimals(o, (int)(v + (v < 0 ? -0.5f : 0.5f)), 100000); }
static int ii_send(int i, int step, int level)                /* level: hundredths of a volt; under 0: only move it */
{
    char b[64]; b[0] = 0;
    if (ii_t_) return 0;
    cat(b, level < 0 ? "ii.jf.pitch(" : "ii.jf.play_voice("); cati(b, i + 1); cat(b, ","); volts_(b, step);
    if (level >= 0) { cat(b, ","); decimals(b, level, 100); }
    cat(b, ")");
    if (!crow_line(b)) return 0;
    ii_t_ = II_EVERY; jv_[i].step = (i16)step; if (level >= 0) jv_[i].lev = (i16)level;
    return 1;
}
static int sounds_(int i) { const run_t *r = &ru[i]; return st.on[i] && st.s[i][S_LEVEL] && r->live && r->f > 0 && (!r->temp || r->held) && !(mute_ & 1) && !((mute_ & 2) && st.twin[i]); }      /* is string i there to be heard? */
static int jf_wants(int i) { return jf_.on && host_on_ && jf_.level && sounds_(i); }      /* should voice i + 1 be sounding? */
static int level_(int i, float v) { return (int)(500.0f * k20((float)jf_.level) * k20((float)st.s[i][S_LEVEL]) * v + 0.5f); }
static void rest_(void)                                       /* PLUCK: the strings PLAY doesn't pluck */
{
    int l[STRINGS], n = 0; if (!play_ || jf_.hold) { rest_at_ = 0; return; }
    if ((rest_at_ -= (float)BLOCK / SR) > 0) return;
    for (int i = 0; i < STRINGS; i++) if (jf_wants(i) && !ru[i].temp && !plucky(st.s[i][S_SOUND])) l[n++] = i;
    if (!n) { rest_at_ = 0.2f; return; }
    if (rest_i_ >= n) rest_i_ = 0; hit_[l[rest_i_++]] = 0.35f + 0.55f * k20(ge[G_FORCE]); rest_at_ = secs_cycle(ge[G_CYC]) / (float)n;
}
static void jf_tick(void)                                     /* every block, once the strings have moved */
{
    int i, any = 0;
    if (!crow_here) { cq_from = cq_w; crow_up_ = jf_mode_ = 0; for (i = 0; i < STRINGS; i++) { jv_[i].snd = 0; hit_[i] = 0; } return; }
    if (ii_t_) ii_t_--;
    if (jf_.on && host_on_ && !jf_mode_) {
        if (!crow_up_ && !(crow_up_ = (u8)crow_line("crow.reset()"))) return;
        if (!crow_line("ii.pullup(true) ii.jf.mode(1)")) return;
        jf_mode_ = 1; jf_held_ = jf_.hold; jf_wait_ = JF_WAKES;
    }
    if (jf_wait_) { jf_wait_--; for (i = 0; i < STRINGS; i++) hit_[i] = 0; return; }
    rest_();
    if (jf_held_ != jf_.hold) { for (i = 0; i < STRINGS; i++) { if (jv_[i].snd && ii_send(i, jv_[i].step, 0)) jv_[i].snd = 0; any |= jv_[i].snd; } if (any) return; jf_held_ = jf_.hold; }      /* MODE turned: all let go first */
    for (i = 0; i < STRINGS; i++) {
        const float h = hit_[i]; int go;
        if (!jf_wants(i)) { hit_[i] = 0; if (jv_[i].snd && ii_send(i, jv_[i].step, 0)) jv_[i].snd = 0; any |= jv_[i].snd; continue; }
        go = jf_.hold ? !jv_[i].snd || (ru[i].temp && h > 0) : h > 0;      /* (HOLD: a key struck again strikes it again, PLAY's plucks don't) */
        if (!go) hit_[i] = 0;
        else if (ii_send(i, step_of(i), level_(i, jf_.hold ? 1.0f : h))) { jv_[i].snd = 1; hit_[i] = 0; }
        any |= jv_[i].snd;
    }
    if (!(jf_.on && host_on_) && jf_mode_ && !any && crow_line("ii.jf.mode(0)")) jf_mode_ = 0;
    if (turn_t_ < TURN_EVERY) turn_t_++;
    else if (!ii_t_) {
        turn_t_ = 0; i = turn_i_; turn_i_ = (u8)((i + 1) % STRINGS);
        if (jv_[i].snd && jf_wants(i)) { const int s = step_of(i), v = level_(i, 1.0f); if (jf_.hold && v != jv_[i].lev) (void)ii_send(i, s, v); else if (s != jv_[i].step) (void)ii_send(i, s, -1); }
    }
}
/* for the tests */
EXPORT(jf_set) void jf_set(int k, int v) { if (k == 0) jf_.on = v != 0; else if (k == 1) jf_.level = (u8)lim(v, 0, 20); else if (k == 2) jf_.oct = (signed char)lim(v, -2, 2); else if (k == 3) jf_.hold = v != 0; else if (k == 4) host_on_ = v != 0; }
#ifndef UN_DEVICE
static u8 crow_b[64];
EXPORT(crow_plug) void crow_plug(int on) { crow_here = on != 0; }
EXPORT(crow_buf) void *crow_buf(void) { return crow_b; }
EXPORT(crow_read) int crow_read(void) { return crow_here ? (int)crow_take_(crow_b, sizeof crow_b) : 0; }
#endif
