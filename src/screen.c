/* The drawing, 120 x 120 cells of one byte. The frame is Reel's to the cell (its rings.c): a dial and a name in each corner, the knob pages' row of
 * four over a picture, the tabs, the menu, the cards. The middle is Unari's own: the strings as a rosette. Part of unari.c's unit. */
#include "font.h"
enum { N = 120, CX = 60, CY = 61 };
static u8 px[N * N];
static int slen(const char *s) { int n = 0; while (s[n]) n++; return n; }
static char *cat(char *o, const char *s) { while (*o) o++; while (*s) *o++ = *s++; *o = 0; return o; }
static char *cati(char *o, int v) { char b[8]; int n = 0; while (*o) o++; if (v < 0) { *o++ = '-'; v = -v; } do b[n++] = (char)('0' + v % 10); while (v /= 10); while (n) *o++ = b[--n]; *o = 0; return o; }
static void cell(int x, int y, int c) { if (x >= 0 && x < N && y >= 0 && y < N) px[y * N + x] = (u8)c; }
static void box(int x, int y, int w, int h, int c) { for (int j = y; j < y + h; j++) for (int i = x; i < x + w; i++) cell(i, j, c); }
static void text(int x, int y, const char *s, int c) { for (; *s; s++, x += 6) { const int k = *s < 32 || *s > 124 ? '?' - 32 : *s - 32; for (int r = 0; r < 7; r++) for (int b = 0; b < 5; b++) if (FONT[k][r] & (16 >> b)) cell(x + b, y + r, c); } }
static void tag(int x, int y, const char *s, int c) { box(x - 1, y - 1, 6 * slen(s) + 1, 9, c); text(x, y, s, 0); }
static void cent(int y, const char *s, int c) { text(60 - (6 * slen(s) - 1) / 2, y, s, c); }
static void right(int x, int y, const char *s, int c) { text(x - 6 * slen(s) + 1, y, s, c); }
static void dial(int cx, int cy, float f, int c)              /* f 0 to 1 */
{
    const float a = (f - 0.5f) * 4.712389f, sa = fm_sinf(a), ca = fm_cosf(a);
    for (int y = -7; y <= 7; y++) for (int x = -7; x <= 7; x++) { const int q = 4 * (x * x + y * y); if (q > 169 && q < 225) cell(cx + x, cy + y, c); }
    for (int y = 0; y <= 7; y++) { const float q = y == 7 ? 6.6f : (float)y; cell((int)((float)cx + 0.5f + q * sa), (int)((float)cy + 0.5f - q * ca), c); }
}
/* ---- a value in words ---- */
static void secs(char *o, float s) { if (s >= 60.0f) { cati(o, (int)(s / 60.0f + 0.5f)); cat(o, "M"); } else if (s >= 9.95f) { cati(o, (int)(s + 0.5f)); cat(o, "S"); } else { const int t = (int)(s * 10.0f + 0.5f); cati(o, t / 10); cat(o, "."); cati(o, t % 10); cat(o, "S"); } }
static void beat_text(char *o, float b) { const int t = (int)((b < 0 ? -b : b) * 10.0f + 0.5f); if (t > 99) { cat(o, "SLIDE"); return; } cat(o, b < 0 ? "-" : "+"); cati(o, t / 10); cat(o, "."); cati(o, t % 10); }
static void ratio_text(char *o, int r) { if (st.g[G_NAMES]) { cat(o, RAT[r].s); return; } cati(o, RAT[r].n); cat(o, "/"); cati(o, RAT[r].d); }
static void value_text(char *o, int code, int v)              /* code: a setting of the drone's, or 100 + a string's */
{
    const par_t *p = code >= 100 ? &SP[code - 100] : &GP[code]; const float f = (float)v; o[0] = 0;
    switch (p->f) {
    case F_OFF: if (!v) { cat(o, "OFF"); break; } /* fall through */
    case F_PCT: cati(o, v * 5); cat(o, "%"); break;
    case F_MID: { const int m = v - p->max / 2; if (m > 0) cat(o, "+"); cati(o, m); break; }
    case F_WORD: cat(o, code == 100 + S_SOUND || code == 100 + S_TO ? SOUND_[v] : code == G_LEAD ? LEAD_[v] : p->w[v]); break;
    case F_BEAT: if (v == 80) cat(o, "PURE"); else beat_text(o, 0.1f * (float)(v - 80)); break;
    case F_RATIO: ratio_text(o, v); break;
    case F_RAGA: cat(o, v ? RAGA[v - 1].lab : "OFF"); break;
    case F_OCT: if (v > 2) cat(o, "+"); cati(o, v - 2); break;
    case F_NOTE: { static const char *const M[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"}; cat(o, M[v % 12]); cati(o, 2 + v / 12); break; }
    case F_CENT: if (v > 50) cat(o, "+"); cati(o, v - 50); cat(o, "C"); break;
    case F_MIN: if (!v) cat(o, "OFF"); else if (v < 3) { cati(o, TIMER_[v]); cat(o, "M"); } else { cati(o, TIMER_[v] / 60); cat(o, "H"); } break;
    case F_HZ: { const int t = (int)(hz_motor(f) * 10.0f + 0.5f); cati(o, t / 10); cat(o, "."); cati(o, t % 10); cat(o, "HZ"); break; }
    case F_STEP: cati(o, v + 1); break;
    case F_NUM: cati(o, v); break;
    case F_SPD: { const int pt = st.g[code == G_KSPD ? G_KPAT : G_KPAT + 8]; if (pt >= 5) { cat(o, "/"); cati(o, every_strike(f)); } else { const float s = secs_strike(pt, f); if (s < 0.95f) { const int t = (int)(s * 100.0f + 0.5f); cat(o, t < 10 ? ".0" : "."); cati(o, t); cat(o, "S"); } else secs(o, s); } break; }
    case F_CUT: { const int t = (int)hz_cut(f); if (v == p->max) cat(o, "OPEN"); else if (t < 1000) cati(o, t); else { cati(o, t / 1000); if (t < 10000) { cat(o, "."); cati(o, t % 1000 / 100); } cat(o, "K"); } break; }
    default:
        if ((code == 100 + S_GLIDE || code == G_MEEND || code == G_BREATH || code == G_JREST) && !v) cat(o, "OFF"); else if (code == 100 + S_TIME && !v) cat(o, "HOLD");
        else secs(o, code == G_SRATE ? secs_long(20.0f - f) : code == G_LRATE ? secs_lfo(f) : code == G_SWR ? secs_lfo2(f) : code == G_TTIME ? secs_tide(f) : code == G_JTIME ? secs_go(f) : code == G_AREST ? secs_hush(f) : code == G_JREST ? secs_stay(f) : code == G_ETIME ? secs_echo(f) : code == G_RDEC ? 0.8f * fm_exp2f(0.22f * f) : code == G_CYC ? secs_cycle(f) : code == G_BREATH ? secs_breath(f) : code == G_EVERY || code == 100 + S_TIME ? secs_long(f) : code == G_LOCK ? 0.15f + secs_glide(f) : code == 100 + S_GLIDE || code == G_MEEND ? secs_glide(f) : secs_env(f));
    }
}
/* ---- the rosette ----
 * A string as it looks when it sounds, both ends of its swing, wrapped round one circle: a chain of petals, two for each harmonic of SA it meets. It turns one pair
 * a beat, and stands still when it is locked. The lowest SA is the circle itself. Louder, wider */
static int petals(int i)
{
    const int r = st.s[i][S_RATIO], n = RAT[r].n; if (n > 1) return n > 16 ? 16 : n;
    if (!ru[i].still) return 2;
    for (int j = 0; j < STRINGS; j++) if (j != i && st.on[j] && st.s[j][S_RATIO] == 0 && (st.s[j][S_OCT] < st.s[i][S_OCT] || (st.s[j][S_OCT] == st.s[i][S_OCT] && j < i))) return 2;
    return 0;
}
static float sn_[1024]; static u8 sn_ok;
static float sin1(float turns) { int k = (int)(turns * 1024.0f); return sn_[k & 1023]; }
static void ring_put(float r, int q, int of, int fat, int c)
{
    const float t = (float)q / (float)of, s = sin1(t), k = sin1(t + 0.25f); const int x = (int)((float)CX + 0.5f + r * s), y = (int)((float)CY + 0.5f - r * k);
    cell(x, y, c); if (fat) { cell(x + 1, y, c); cell(x, y + 1, c); cell(x + 1, y + 1, c); }
}
/* how far each string's petals have turned. As its beat does (run_t's turn, which goes on for the strikes and the gear), but only while it is heard: a plucked string that
 * has rung out slows down and stands. hr_: 1 heard, 0 not: a tanpura 13 s after its pluck */
static float vt_[STRINGS], vt_was[STRINGS], hr_[STRINGS]; static u32 vt_tick;
static void turned(void)
{
    const float dt = (float)(tick_ - vt_tick) * (float)BLOCK / SR, k = dt * 2.0f > 1.0f ? 1.0f : dt * 2.0f; vt_tick = tick_;
    for (int i = 0; i < STRINGS; i++) {
        const run_t *r = &ru[i]; float d = r->turn - vt_was[i], s = 0, v; vt_was[i] = r->turn; if (d > 32.0f) d -= 64.0f; if (d < -32.0f) d += 64.0f;
        if (r->live) for (int h = 0; h < HARM; h++) s += r->o[h].a * r->o[h].a;
        s = fm_sqrtf(s); v = s < 0.05f || r->gain < 0.0005f ? 0 : 0.67f * fm_log2f(s * 20.0f);      /* (a held sound is over 0.15 whatever it does) */ hr_[i] = v > 1.0f ? 1.0f : v;
        v = vt_[i]; if (r->still) v += ((float)(int)(v + 0.5f) - v) * k; else v += d * hr_[i];
        if (v >= 64.0f) v -= 64.0f; if (v < 0) v += 64.0f; vt_[i] = v; }
}
static float level_seen(int i) { float v = ru[i].live ? ru[i].gain * 9.0f : 0; if (plucky(st.s[i][S_SOUND])) v = 0.55f * v + 0.45f * v * fm_expf(-0.35f * ru[i].t); if (v > 1.0f) v = 1.0f; return st.on[i] && !ru[i].temp ? 0.3f + 0.7f * v : v; }
/* fine: how much of its own lace of overtones shows, when it is alone */
static void rosette(int i, int chosen, int lace)
{
    const int n = petals(i), c = i + 1 + (chosen ? 0 : 8); const float A = 12.5f * level_seen(i) * (n > 7 ? 7.0f / (float)n : 1.0f), tu = vt_[i]; const float b = fm_fabsf(beat_now(i)); const int fast = !ru[i].still && b > 2.6f && hr_[i] > 0.3f;      /* faster than the screen can turn: broken up */
    if (!n) { for (int q = 0; q < 720; q++) ring_put(38, q, 720, chosen, c); }
    if (lace) {                                               /* a chain of finer petals for each of its three strongest overtones, as deep as it is loud */
        int best[3] = {0, 0, 0}; float top = 0.0f; const osc_t *o = ru[i].o; const int m = n ? n : 1;
        for (int h = 1; h < 12; h++) for (int k = 0; k < 3; k++) if (o[h].a > (best[k] ? o[best[k]].a : 0.0f)) { for (int j = 2; j > k; j--) best[j] = best[j - 1]; best[k] = h; break; }
        for (int h = 0; h < HARM; h++) if (o[h].a > top) top = o[h].a;
        for (int k = 2; k >= 0; k--) if (best[k] && top > 0.0002f) { const int h = best[k] + 1; float d = 6.5f * fm_sqrtf(o[best[k]].a / top); int w = m * h; if (w > 48) w = 48; if (d > 6.5f) d = 6.5f;
            for (int q = 0; q < 1900; q++) { const float t = (float)q / 1900.0f; float e = n ? sin1(t * (float)n - tu + 0.25f) : 0.6f; if (e < 0) e = -e; const float base = 38.0f + (k == 0 ? 1.0f : k == 1 ? -1.0f : 0.0f) * e * A * 0.36f, v = d * (0.35f + 0.65f * e) * sin1(t * (float)w - tu * (float)h + 0.25f);
                ring_put(base + v, q, 1900, 0, i + 1 + (k ? 8 : 0)); ring_put(base - v, q, 1900, 0, i + 1 + (k ? 8 : 0)); } }
    } else if (chosen && n) for (int y = CY - 52; y <= CY + 52; y++) for (int x = CX - 52; x <= CX + 52; x++) {      /* its petals filled, in dots */
        const int dx = x - CX, dy = y - CY, q = dx * dx + dy * dy; if (((x + y) & 1) || (!ru[i].still && (y & 1)) || q < 576 || q > 2704) continue;
        const float d = fm_sqrtf((float)q), ax = (float)iabs(dx), ay = (float)iabs(dy), z = ax < ay ? ax / ay : ay / ax; float t = z * (0.9724f - 0.1919f * z * z) * 0.15915f, w; if (ax > ay) t = 0.25f - t; if (dy > 0) t = 0.5f - t; if (dx < 0) t = 1.0f - t;
        w = A * sin1(t * (float)n - tu + 0.25f); if (w < 0) w = -w; if ((d < 38 ? 38 - d : d - 38) < w - 1.0f) cell(x, y, i + 9); }
    if (n) for (int q = 0; q < 900; q++) { if (fast && (q >> 3 & 1)) continue; const float w = A * sin1((float)q / 900.0f * (float)n - tu + 0.25f); ring_put(38 + w, q, 900, chosen, c); ring_put(38 - w, q, 900, chosen, c); }
}
static void figure(int alone)
{
    const u32 kn = shown_n;
    if (!sn_ok) { for (int i = 0; i < 1024; i++) sn_[i] = fm_sinf((float)i * 0.00613592f); sn_ok = 1; }
    if (!alone) for (int i = 0; i < STRINGS; i++) if (i != sel_ && (ru[i].live || st.on[i])) rosette(i, 0, 0);
    if (ru[sel_].live || st.on[sel_]) rosette(sel_, 1, alone);
    else for (int q = 0; q < 24; q++) ring_put(38, q, 24, 0, sel_ + 9);      /* no string there: a circle of dots */
    for (u32 k = 0; k < 4 && k < kn; k++) { const u32 q = (kn - 1 - k) % SHOWN; const float a = (float)(tick_ - shown_[q].at) * (float)BLOCK / SR; if (a < 0.6f) { const float r = 16.0f + 60.0f * a; const int n = shown_[q].v > 0.6f ? 48 : 24; for (int j = 0; j < n; j++) ring_put(r, j, n, 0, a < 0.2f ? 7 : sel_ + 9); } }      /* a strike goes out through them */
    static const signed char PX[STRINGS] = {-54, -50, -21, 20, 49, 53}, PY[STRINGS] = {17, -24, -52, -52, -24, 17};
    for (int i = 0; i < STRINGS; i++) { const char c[2] = {(char)('A' + i), 0}; const int x = CX + PX[i] - 2, y = CY + PY[i] - 3; box(x - 1, y - 1, 7, 9, 0); if (i == sel_) tag(x, y, c, i + 1); else text(x, y, c, i + 1 + (alone || !st.on[i] ? 8 : 0)); }
}
