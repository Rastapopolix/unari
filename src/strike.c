/* STRIKE: two voices beside the six strings, A and B, that strike something in a pattern while PLAY runs. After the drive and FILTER, into the echo and the reverb: clear
 * over anything. Part of unari.c's unit, in strings.c's middle.
 *
 * A sound is up to six modes, each a point going round a circle that shrinks, and a puff of noise: the mallet's knock, or a shaker's grains. A strike pushes the points
 * outward, so one that still rings is only pushed again. The pitched sounds stand on SA. Three of each voice can ring at once: BEATS strikes each string's own note.
 * ANSWER: a strike wakes the harmonics the strings share with it (rg_, which amp() adds). */
enum { LANES = 2, RINGS = 3, MODES = 6, SHOWN = 48 };
enum { WOOD, CLAVE, KICK, TOM, SHAKER, BONSHO, KEISU, CHIME, GONG, ANVIL, PIPE, HITS_ };
enum { K_OFF, K_HAN, K_EVERY, K_EUCLID, K_DRIFT, K_MOTOR, K_BEATS };
/* hz: its pitch, or 0 and it stands at SA times sa. loud: so that all are as loud as each other. fall: how far above its pitch it starts, and in how many seconds it is there.
 * noise: how much, its pitch, how wide, how long it takes to come and to go. m: a mode's pitch, how strong, how long it rings */
typedef struct { float hz, sa, loud, fall, fall_t, noise, nhz, nwide, nin, nout; struct { float r, a, d; } m[MODES]; } hit_t;
static const hit_t HIT[HITS_] = {
    [WOOD] = {455, 0, 0.80f, 0, 0, 0.9f, 900, 1500, 0.0003f, 0.0025f, {{1, 1, 0.058f}, {1.52f, 0.55f, 0.04f}, {2.32f, 0.62f, 0.03f}, {2.76f, 0.3f, 0.024f}, {4.05f, 0.25f, 0.015f}, {0, 0, 0}}},
    [CLAVE] = {1120, 0, 1.05f, 0, 0, 0.3f, 1800, 2000, 0.0002f, 0.0015f, {{1, 1, 0.05f}, {2.68f, 0.22f, 0.02f}, {0, 0, 0}}},
    [KICK] = {49, 0, 1.60f, 1.7f, 0.022f, 0.12f, 300, 500, 0.001f, 0.006f, {{1, 1, 0.13f}, {2.0f, 0.12f, 0.05f}, {0, 0, 0}}},
    [TOM] = {0, 1, 0.95f, 0.28f, 0.05f, 0.3f, 420, 700, 0.0005f, 0.008f, {{1, 1, 0.26f}, {1.59f, 0.5f, 0.16f}, {2.14f, 0.3f, 0.11f}, {2.92f, 0.12f, 0.07f}, {0, 0, 0}}},
    [SHAKER] = {0, 0, 0.62f, 0, 0, 5.0f, 2300, 1500, 0.014f, 0.038f, {{0, 0, 0}}},
    [BONSHO] = {0, 0.5f, 1.00f, 0, 0, 0.25f, 260, 300, 0.001f, 0.02f, {{1, 0.7f, 8.0f}, {1.0052f, 0.5f, 8.0f}, {2.02f, 0.5f, 3.4f}, {2.71f, 0.34f, 1.7f}, {4.16f, 0.2f, 0.7f}, {5.9f, 0.1f, 0.3f}}},
    [KEISU] = {0, 1.5f, 0.80f, 0, 0, 0.08f, 700, 700, 0.001f, 0.008f, {{1, 0.5f, 6.0f}, {1.0036f, 0.42f, 6.0f}, {2.71f, 0.3f, 3.6f}, {2.717f, 0.22f, 3.6f}, {5.05f, 0.16f, 1.7f}, {7.9f, 0.06f, 0.7f}}},
    [CHIME] = {0, 8, 0.42f, 0, 0, 0.05f, 2600, 1500, 0.0002f, 0.002f, {{1, 0.6f, 2.4f}, {1.0011f, 0.45f, 2.4f}, {2.76f, 0.2f, 0.8f}, {5.4f, 0.06f, 0.25f}, {0, 0, 0}}},
    [GONG] = {0, 0.75f, 1.00f, 0.012f, 0.3f, 0.4f, 380, 500, 0.01f, 0.09f, {{1, 0.6f, 5.0f}, {1.48f, 0.5f, 4.2f}, {2.09f, 0.45f, 3.4f}, {2.56f, 0.4f, 2.6f}, {3.39f, 0.3f, 1.9f}, {4.87f, 0.2f, 1.1f}}},
    [ANVIL] = {0, 4, 0.68f, 0, 0, 0.7f, 2100, 2200, 0.0002f, 0.003f, {{1, 0.6f, 0.55f}, {1.83f, 0.55f, 0.42f}, {2.77f, 0.5f, 0.34f}, {3.61f, 0.4f, 0.22f}, {5.12f, 0.24f, 0.12f}, {0, 0, 0}}},
    [PIPE] = {0, 2, 0.75f, 0, 0, 0.6f, 330, 160, 0.001f, 0.05f, {{1, 0.8f, 0.7f}, {2.756f, 0.5f, 0.45f}, {5.404f, 0.25f, 0.24f}, {8.93f, 0.08f, 0.1f}, {0, 0, 0}}}};
typedef struct { struct { float x, y, c, s, r; } m[MODES]; float f, fall, fall_k, nx, ny, nc, ns, nr, ne, ng, nin, nout, w; u8 kind, n, live; } ring_t;      /* w: how strong it still is */
static ring_t ring_[LANES][RINGS];
static struct { float t, late, v, len, gap, sway, fall; int step, left, stage, round; u32 seed; } ln_[LANES];
static struct { u32 at; float v; u8 lane, key; } shown_[SHOWN]; static u32 shown_n;      /* the last strikes, for the screen and MIDI. key: its own MIDI note */
static const u8 KEY_[HITS_] = {[WOOD] = 77, [CLAVE] = 75, [KICK] = 36, [SHAKER] = 70};      /* what has no pitch on SA: General MIDI's drum for it. The others: the key nearest their pitch */
static u8 k_was; static int k_turn[STRINGS], k_many[LANES][STRINGS]; static float k_mot;
static Rng rn3 = {23u};
#define LG(l, k) ((int)(k) + 8 * (l))                         /* voice B's settings come eight after A's */
static float secs_strike(int kind, float v) { return kind == K_HAN ? 300.0f * e2_(-0.245f * v) : kind == K_EUCLID ? 2.0f * e2_(-0.25f * v) : kind == K_DRIFT ? 60.0f * e2_(-0.35f * v) : 120.0f * e2_(-0.42f * v); }
static int every_strike(float v) { return v > 9.5f ? 1 : 11 - (int)(v + 0.5f); }      /* MOTOR and BEATS: each one, or every second, third .. */
static int euclid(int s, int hits, int steps) { return hits > 0 && (hits >= steps || s * hits % steps < hits); }
static float knock(void) { return rng_f(&rn3); }
/* strike lane l, v hard (0 to 1), a pitched sound at q times its pitch */
static void strike(int l, float v, float q)
{
    const int kind = st.g[LG(l, G_KSND)]; const hit_t *h = &HIT[kind]; const float tone = 0.1f * (ge[LG(l, G_KTONE)] - 10.0f), f0 = (h->hz > 0 ? h->hz : sa_hz() * h->sa * q) * (h->hz > 0 ? e2_(0.35f * tone) * (1.0f + 0.004f * knock()) : 1.0f), lg = e2_(0.7f * tone), spot = 0.5f + 0.06f * knock();
    ring_t *r = 0; float an = 0;
    if (v < 0.05f) v = 0.05f; if (v > 1.0f) v = 1.0f;
    for (int i = 0; i < RINGS; i++) { ring_t *o = &ring_[l][i]; if (o->live && o->kind == kind && fm_fabsf(o->f - f0) < 0.012f * f0) { r = o; break; } }
    if (!r) { for (int i = 0; i < RINGS; i++) { ring_t *o = &ring_[l][i]; if (!o->live) { r = o; break; } if (!r || o->w < r->w) r = o; } for (int i = 0; i < MODES; i++) r->m[i].x = r->m[i].y = 0; r->nx = r->ny = 0; }
    r->kind = (u8)kind; r->f = f0; r->fall = h->fall * (0.5f + 0.5f * v); r->fall_k = h->fall > 0 ? ex_(-(float)BLOCK / (SR * h->fall_t * lg)) : 0; r->n = 0; r->live = 1; r->w = 1;
    for (int i = 0; i < MODES && h->m[i].r > 0; i++) {
        const float f = f0 * h->m[i].r; float a = h->m[i].a * h->loud * v; if (f > 12000.0f) break;
        a *= ex_(-(1.0f - v) * 0.45f * (h->m[i].r - 1.0f)); a *= ex_(tone * 0.45f * (fm_log2f(h->m[i].r) - 0.6f * (tone > 0))); if (kind == WOOD) a *= 0.7f + 0.6f * fm_fabsf(si_(PI * spot * h->m[i].r));
        r->m[i].x += a; r->m[i].r = ex_(-1.0f / (SR * h->m[i].d * lg)); r->m[i].c = co_(TWO_PI * f / SR); r->m[i].s = si_(TWO_PI * f / SR); r->n = (u8)(i + 1);
        an = ge[G_ANS]; if (an > 0 && h->hz <= 0) for (int j = 0; j < STRINGS; j++) if (ru[j].live && ru[j].f > 0) { const int n = (int)(f / ru[j].f + 0.5f); if (n < 1 || n > HARM) continue; const float d = (f / (ru[j].f * (float)n) - 1.0f) * 60.0f; if (d < 3 && d > -3) { rg_[j][n - 1] += 0.0125f * an * a * ex_(-d * d); if (rg_[j][n - 1] > 0.5f) rg_[j][n - 1] = 0.5f; } } }
    an = 0.05f * ge[G_ANS]; if (an > 0) for (int j = 0; j < STRINGS; j++) if (ru[j].live) { const float x = (h->hz > 0 || !h->m[0].r ? 0.35f : 0.12f) * an * v; if (ru[j].lift < x) ru[j].lift = x; }      /* and any strike lifts them all a little */
    { const float w = PI * 2.0f * h->nhz * e2_(0.5f * tone) / SR; r->nc = co_(w); r->ns = si_(w); r->nr = ex_(-PI * h->nwide / SR); r->ng = h->noise * h->loud * v * v; r->ne = 0; r->nin = 1.0f / (h->nin * SR); r->nout = ex_(-1.0f / (h->nout * lg * SR)); if (r->nin > 1) r->nin = 1; }
    shown_[shown_n % SHOWN].at = tick_; shown_[shown_n % SHOWN].v = v; shown_[shown_n % SHOWN].lane = (u8)l; shown_[shown_n % SHOWN].key = KEY_[kind] ? KEY_[kind] : (u8)lim((int)(69.5f + 12.0f * fm_log2f(f0 * (1.0f / 440.0f))), 0, 127); shown_n++;
}
/* HAN: strikes a long way apart; then they gather speed; then a roll-down, a ball coming to rest; then one, two or three, a rest, and round again. How long until the next.
 * LOOSE is a hand, not dice: the pace sways from strike to strike and comes back, each roll-down falls a little faster or slower than the last, and there is a breath before
 * the roll and before the last, loud one. At 20% the gaps sway by about 5%, at 100% by 17%; at 0 none of it, every round the same */
static float han(int l, float *v)
{
    const float T = secs_strike(K_HAN, ge[LG(l, G_KSPD)]), sm = T < 30.0f ? T / 30.0f : 1.0f, acc = 0.3f * T > 30.0f ? 30.0f : 0.3f * T, gap = 0.1f * T, lo = k20(ge[LG(l, G_KLOO)]), hand = lo * (1.6f - 0.6f * lo);
    ln_[l].sway = 0.8f * ln_[l].sway + 0.6f * knock();
    const float pace = 1.0f + hand * (0.3f * (ln_[l].sway > 1.5f ? 1.5f : ln_[l].sway < -1.5f ? -1.5f : ln_[l].sway) + 0.06f * knock()), breath = hand * sm * (0.25f + 0.1f * knock());
    switch (ln_[l].stage) {
    case 0: *v = 0.9f + 0.06f * knock(); if (--ln_[l].left > 0) return gap * pace; ln_[l].stage = 1; ln_[l].len = acc / 6.0f; return ln_[l].len * pace;
    case 1: *v = 0.8f + 0.05f * knock(); { const float d0 = acc / 6.0f, d1 = 0.9f * sm; ln_[l].len *= (acc - d0) / (acc - d1); if (ln_[l].len > d1 * 1.02f) return ln_[l].len * pace; } ln_[l].stage = 2; ln_[l].len = 0.78f * sm * (1.0f + 0.25f * hand * knock()); ln_[l].fall = 0.885f + 0.03f * hand * knock(); ln_[l].v = 0.95f; return 0.78f * sm + breath;
    case 2: *v = ln_[l].v * (1.0f + 0.05f * knock()); ln_[l].v = ln_[l].v * 0.95f < 0.2f ? 0.2f : ln_[l].v * 0.95f; { const float d = ln_[l].len; ln_[l].len *= ln_[l].fall; if (ln_[l].len > 0.055f) return d * (1.0f + 0.4f * (pace - 1.0f)); } ln_[l].stage = 3; ln_[l].left = ln_[l].round + 1; ln_[l].round = (ln_[l].round + 1) % 3; return (0.35f + 0.6f * sm) * pace;
    default: *v = ln_[l].left > 1 ? 0.8f : 1.0f; if (--ln_[l].left > 0) return (0.45f + 0.7f * sm) * pace + (ln_[l].left == 1 ? breath : 0.0f); ln_[l].stage = 0; { const float rest = T - acc - 10.0f * sm; ln_[l].left = lim((int)(rest / gap), 1, 12); } return gap * pace; }
}
/* each block: what each pattern strikes now */
static void strikes(void)
{
    const float dt = (float)BLOCK / SR; const int mot = mot_ < k_mot; k_mot = mot_; const int came_home = ge[G_TIDE] > 0 && td_was < 0.955f && td_ >= 0.955f; td_was = td_;      /* the tide is in: every string pure */
    for (int j = 0; j < STRINGS; j++) for (int h = (int)(tick_ & 15u); h < HARM; h += 16) { rg_[j][h] *= 0.9957f; if (rg_[j][h] < 1e-5f) rg_[j][h] = 0; }      /* the answer dies away in 2.7 s */
    if (!play_ || braking) { k_was = 0; for (int l = 0; l < LANES; l++) ln_[l].late = 0; return; }
    if (!k_was) { k_was = 1; for (int l = 0; l < LANES; l++) { ln_[l].t = 0.02f; ln_[l].step = 0; ln_[l].stage = 0; ln_[l].left = 3; ln_[l].round = 0; ln_[l].late = 0; } for (int j = 0; j < STRINGS; j++) k_turn[j] = (int)ru[j].turn; }
    if (came_home) { const int at = st.g[G_TAT]; if (at == 1) { for (int j = 0; j < STRINGS; j++) if (st.on[j] && !ru[j].temp) pluck(j, 0.8f); } else if (at) strike(at - 2, 1.0f, 1.0f); }
    int came = 0; for (int j = 0; j < STRINGS; j++) { const int t = (int)ru[j].turn; if (t != k_turn[j]) { k_turn[j] = t; if (sounds_like(j) && !ru[j].still && fm_fabsf(beat_now(j)) < 12.0f) came |= 1 << j; } }
    for (int l = 0; l < LANES; l++) {
        const int p = st.g[LG(l, G_KPAT)], steps = st.g[LG(l, G_KSTP)] + 1, hits = st.g[LG(l, G_KHIT)]; const float lo = k20(ge[LG(l, G_KLOO)]), sp = ge[LG(l, G_KSPD)]; float v = 0;
        if (ln_[l].late > 0 && (ln_[l].late -= dt) <= 0) strike(l, ln_[l].v, 1.0f);
        if (p == K_OFF) { ln_[l].t = 0.02f; ln_[l].stage = 0; ln_[l].left = 3; ln_[l].step = 0; continue; }
        if (p == K_BEATS) { for (int j = 0; j < STRINGS; j++) if (came >> j & 1 && ++k_many[l][j] >= every_strike(sp)) { k_many[l][j] = 0; strike(l, (0.45f + 0.5f * k20((float)st.s[j][S_LEVEL])) * (1.0f + 0.2f * lo * knock()), (float)RAT[st.s[j][S_RATIO]].n / (float)RAT[st.s[j][S_RATIO]].d); } continue; }
        if (p == K_MOTOR) { if (!mot || ++k_many[l][0] < every_strike(sp)) continue; k_many[l][0] = 0; if (euclid(ln_[l].step, hits, steps)) strike(l, (ln_[l].step ? 0.75f : 0.95f) * (1.0f + 0.25f * lo * knock()), 1.0f); ln_[l].step = (ln_[l].step + 1) % steps; continue; }
        if ((ln_[l].t -= dt) > 0) { const float most = p == K_HAN ? 0.15f * secs_strike(p, sp) + 6.0f : p == K_DRIFT ? 3.0f * secs_strike(p, sp) : secs_strike(p, sp); if (ln_[l].t > most) ln_[l].t = most; continue; }      /* (SPEED turned up: not left waiting for the old one) */
        const float d = secs_strike(p, sp);
        if (p == K_HAN) { ln_[l].t += han(l, &v); strike(l, v, 1.0f); }
        else if (p == K_DRIFT) {                              /* one alone, or a few close together, then a long gap */
            strike(l, 0.35f + 0.6f * rnd01() * rnd01() + 0.05f, 1.0f); if (ln_[l].left > 5) ln_[l].left = 0;
            if (ln_[l].left > 0) { ln_[l].left--; ln_[l].t += d * (0.05f + 0.12f * rnd01()); } else { ln_[l].left = rnd01() < 0.2f + 0.5f * lo ? 1 + pick_(3) : 0; ln_[l].t += d * (0.35f + 1.6f * rnd01() * (0.5f + lo)); } }
        else {                                                /* EVERY, EUCLID: the grid keeps its time, the hand is late on it */
            ln_[l].t += d; if (ln_[l].t < 0.01f) ln_[l].t = 0.01f;
            if (p == K_EVERY || euclid(ln_[l].step, hits, steps)) { ln_[l].v = (p == K_EVERY || !ln_[l].step ? 0.92f : 0.72f) * (1.0f + 0.3f * lo * knock()); ln_[l].late = 0.0005f + lo * rnd01() * (d * 0.35f > 1.5f ? 1.5f : d * 0.35f); }
            ln_[l].step = (ln_[l].step + 1) % steps; }
    }
}
/* their sound, added to the mix: L, R, and the echo's and the reverb's sends */
/* LEVEL: up to 70% as it always was; past that it climbs faster, and the drone makes room: it dips while a strike is loud and is back in a quarter of a second. A driven
 * drone fills the tape's saturation already, where louder alone is only squashed */
static float room_, duck_ = 1.0f;
static SW_HOT void struck(float (*m)[BLOCK], float *eL, float *eR)
{
    float s[2][BLOCK], most = 0; int some = 0;
    for (int l = 0; l < LANES; l++) {
        const float lv = k20(ge[LG(l, G_KLEV)]), over = ge[LG(l, G_KLEV)] - 14.0f, top = over > 0 ? over * 0.16667f : 0.0f, g = 0.24f * lv * lv * (1.0f + 1.5f * top), pan = (l ? 0.5f : -0.5f) * k20(ge[G_KWID]), gl = g * (1.0f - pan), gr = g * (1.0f + pan), es = 0.05f * ge[G_KECHO], rs = 0.045f * ge[G_KREV]; float o[BLOCK]; int any = 0;
        for (int i = 0; i < RINGS; i++) {
            ring_t *const r = &ring_[l][i]; float w = 0; if (!r->live) continue;
            if (!any) { any = 1; for (int j = 0; j < BLOCK; j++) o[j] = 0; }
            if (r->fall > 0.0005f) { const hit_t *h = &HIT[r->kind]; r->fall *= r->fall_k; for (int k = 0; k < r->n; k++) { const float a = TWO_PI * r->f * h->m[k].r * (1.0f + r->fall) / SR; r->m[k].c = co_(a); r->m[k].s = si_(a); } }
            for (int k = 0; k < r->n; k++) { float x = r->m[k].x, y = r->m[k].y; const float e = x * x + y * y; if (e < 1e-10f) { r->m[k].x = r->m[k].y = 0; continue; } w += e; const float c = r->m[k].c * r->m[k].r, s = r->m[k].s * r->m[k].r;
                for (int j = 0; j < BLOCK; j++) { const float t = c * x - s * y; y = s * x + c * y; x = t; o[j] += y; } r->m[k].x = x; r->m[k].y = y; }
            if (r->ng > 0) { float x = r->nx, y = r->ny; const float c = r->nc * r->nr, s = r->ns * r->nr;
                for (int j = 0; j < BLOCK; j++) { if (r->nin > 0) { r->ne += r->nin; if (r->ne >= 1.0f) { r->ne = 1.0f; r->nin = 0; } } else r->ne *= r->nout; const float q = 0.25f * r->ng * r->ne * rng_f(&rn3), t = c * x - s * y + q; y = s * x + c * y; x = t; o[j] += y; }
                r->nx = x; r->ny = y; w += x * x + y * y; if (r->nin <= 0 && r->ne < 0.0003f) { r->ng = 0; r->nx = r->ny = 0; } else w += 1e-6f; }
            r->w = w; if (w < 1e-10f) r->live = 0;
        }
        if (!any) continue;
        if (!some) { some = 1; for (int j = 0; j < BLOCK; j++) s[0][j] = s[1][j] = 0; }
        float pk = 0; for (int j = 0; j < BLOCK; j++) { const float a = gl * o[j], b = gr * o[j], q = fm_fabsf(a) + fm_fabsf(b); if (q > pk) pk = q; s[0][j] += a; s[1][j] += b; eL[j] += es * a; eR[j] += es * b; m[4][j] += rs * (a + b); }
        pk *= 4.0f * top; if (pk > top) pk = top; if (pk > most) most = pk;
    }
    room_ = most > room_ ? most : room_ + (most - room_) * 0.012f; if (room_ < 1e-4f) room_ = 0;
    const float to = 1.0f - 0.5f * room_, d = (to - duck_) * (1.0f / (float)BLOCK);
    if (to < 1.0f || duck_ < 1.0f) for (int j = 0; j < BLOCK; j++) { duck_ += d; m[0][j] *= duck_; m[1][j] *= duck_; }
    duck_ = to;
    if (some) for (int j = 0; j < BLOCK; j++) { m[0][j] += s[0][j]; m[1][j] += s[1][j]; }
}
/* for the tests: what strikes when (0 how many so far, 1 the last one's lane, 2 how hard, 3 how much string i's harmonics answer, 4 where FILTER's LFO is) */
EXPORT(struck_) float struck_(int w, int i) { const u32 k = (shown_n + SHOWN - 1) % SHOWN; float s = 0; if (w == 3) for (int h = 0; h < HARM; h++) s += rg_[i][h]; return w == 0 ? (float)shown_n : w == 1 ? shown_[k].lane : w == 2 ? shown_[k].v : w == 4 ? fl_ph : s; }
