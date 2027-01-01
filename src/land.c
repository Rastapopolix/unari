/* The landscape (GLO), and the maker's mark. After Tessera's: it is to look at, it changes nothing, and what moves says something:
 *   the lines on the water   the six strings, A the farthest: waves run along one as its string beats, a crest a beat, and a pluck sends ripples out both ways.
 *                            It lies flat when the string is pure and has rung out. None: the string is off
 *   a falling leaf           a string was plucked, or a chant or a horn took a breath. It is that string's ink, and lands on its line
 *   a ring on the water      something was struck (SEQ): a drop, each one somewhere else, and smaller far out
 *   the morning star         small while a string beats; when every string is pure it opens, and more stars come out
 *   the sun, by day          behind the morning's mist; when every string is pure the mist lifts and it fills
 *   the reflection           as still as the strings are, together
 * It has inks of its own (land_ink). Part of unari.c's unit. */
#include "art.h"
#include "about_qr.h"
enum { LINE = 80, LEAVES = 3 };
static const u8 WATER_[STRINGS] = {85, 89, 94, 100, 107, 115};
static struct { float a[STRINGS], ph[STRINGS], t[STRINGS], bp[STRINGS], calm, since; struct { float t, x, y; u8 on, i; } leaf[LEAVES]; } ld_ = {.since = 9.0f};
static u32 land_ink(int v)
{
    static const u32 NI[16] = {0, 0, 0, 0, 0, 0, 0, 0xF0F0F0, 0xFFE296, 0xB8923C, 0x6E5426, 0x382C16, 0x3A5470, 0x5E5338, 0x707070, 0x2C2618}, DA[16] = {0, 0, 0, 0, 0, 0, 0, 0x222222, 0xD08400, 0x7C9A3C, 0x4C7430, 0x4A2E18, 0x8CA0BC, 0xE2C480, 0x8A6238, 0xCCD4D0};
    u32 c = day_ ? DA[v] : NI[v]; if (look_ == 1 && v != 7) { const u32 g = ((c >> 16) * 5 + (c >> 8 & 255) * 9 + (c & 255) * 2) >> 4; c = g << 16 | g << 8 | g; } return c;
}
static void leaf_(int x, int y, int d, int c) { box(x, y, 2, 1, c); box(x - 1, y + 1, 3, 1, c); box(x - 1 + d, y + 2, 3, 1, c); cell(x + d, y + 3, c); }
static void land_step(float dt)
{
    int on = 0, pure = 1; ld_.since += dt;
    for (int i = 0; i < STRINGS; i++) {
        const run_t *r = &ru[i]; const float b = fm_fabsf(beat_now(i)), want = !r->live || r->still ? 0.0f : hr_[i] * (0.9f + 1.1f * fm_sqrtf(b > 2.4f ? 2.4f : b)), k = dt * 0.9f > 1.0f ? 1.0f : dt * 0.9f;
        ld_.a[i] += (want - ld_.a[i]) * k; ld_.ph[i] += dt * hr_[i] * (b > 2.5f ? 2.5f : b); if (ld_.ph[i] > 64.0f) ld_.ph[i] -= 64.0f;
        if (r->live) { on++; pure &= r->still; if (ld_.since > 2.2f && (r->t < ld_.t[i] - 0.01f || (breathes(st.s[i][S_SOUND]) && r->bp < ld_.bp[i] - 0.5f))) for (int q = 0; q < LEAVES; q++) if (!ld_.leaf[q].on) {
            ld_.leaf[q].on = 1; ld_.leaf[q].i = (u8)i; ld_.leaf[q].t = 0; ld_.leaf[q].x = 50.0f + 6.0f * (float)i; ld_.leaf[q].y = 25.0f - 1.2f * (float)i; ld_.since = 0; break; } }
        ld_.t[i] = r->t; ld_.bp[i] = r->bp;
    }
    ld_.calm += on >= 2 && pure ? dt / 4.0f : -dt / 1.5f; ld_.calm = ld_.calm < 0 ? 0 : ld_.calm > 1.0f ? 1.0f : ld_.calm;
    for (int q = 0; q < LEAVES; q++) if (ld_.leaf[q].on && (ld_.leaf[q].t += dt) > 14.0f) ld_.leaf[q].on = 0;
}
/* d from where it was plucked, out: how far the ripples have come */
static float ripple_(float h, float d, float out, float t) { const float e = (out - d) * 0.08f; return e <= 0 ? 0 : h * (e < 1.0f ? e : 1.0f) * sin1(d * 0.055f - 1.5f * t + 64.0f); }
static void land_page(float dt)
{
    /* the stars: the first SOME are always out, the rest come as the strings come to rest */
    enum { SOME = 25, STARS = 42 };
    static const u8 STAR[STARS][2] = {{81, 60}, {25, 57}, {114, 5}, {76, 22}, {58, 52}, {4, 58}, {59, 29}, {117, 35}, {37, 42}, {105, 21}, {86, 41}, {96, 9}, {3, 42}, {90, 23}, {103, 58}, {33, 70}, {54, 40}, {71, 36},
        {36, 55}, {100, 50}, {72, 49}, {117, 21}, {1, 70}, {96, 65}, {112, 62}, {101, 1}, {59, 60}, {115, 51}, {24, 47}, {92, 54}, {78, 29}, {104, 14}, {69, 28}, {33, 36}, {112, 29}, {77, 41},
        {63, 44}, {65, 22}, {7, 65}, {66, 61}, {107, 47}, {92, 2}};
    /* the picture's parts in their inks: 1 to 3 the leaves, 4 to 6 the bank, then the figure, the trunk's three, the hills, and the shade between the leaves, which night leaves black. By day the tree is green, and he and the sun are the only gold */
    static const u8 PART[2][14] = {{0, 8, 9, 10, 9, 10, 11, 7, 8, 9, 10, 11, 12, 0}, {0, 9, 9, 10, 10, 9, 9, 7, 8, 13, 14, 11, 12, 10}};
    static const struct { u8 y, w; i16 x; float v; } MIST[7] = {{76, 40, 78, 0.5f}, {73, 34, 92, -0.4f}, {70, 26, 70, 0.6f}, {66, 38, 90, -0.3f}, {44, 20, 100, 0.35f}, {41, 26, 84, -0.3f}, {30, 22, 98, 0.25f}};
    float wob = 0; const float cl = ld_.calm < 0.3f ? 0 : (ld_.calm - 0.3f) / 0.7f; const int sx = 99, sy = 36;
    if (!sn_ok) { figure(1); memset(px, 0, sizeof px); } land_step(dt);
    if (!day_) { for (int i = 0; i < SOME + (int)(ld_.calm * (STARS - SOME) + 0.01f); i++) cell(STAR[i][0], STAR[i][1], i % 6 == 1 ? 7 : i % 3 == 2 ? 12 : 14);
        const int n = 1 + (int)(6.0f * cl); cell(sx, sy, 7); for (int q = 1; q <= n; q++) { const int c = cl > 0 && q * 2 <= n + 1 ? 7 : 14; cell(sx + q, sy, c); cell(sx - q, sy, c); cell(sx, sy + q, c); cell(sx, sy - q, c); }
        if (cl > 0.7f) { cell(sx + 1, sy + 1, 14); cell(sx - 1, sy + 1, 14); cell(sx + 1, sy - 1, 14); cell(sx - 1, sy - 1, 14); } }
    else for (int y = -7; y <= 7; y++) for (int x = -7; x <= 7; x++) { const int d = x * x + y * y; if (d <= 52) cell(sx + x, sy + y, cl > 0 && (float)d <= 52.0f * cl ? 8 : 13); }
    for (int y = 0; y < SHORE_H; y++) for (int x = 0; x < N; x++) { const int v = SHORE[(y * N + x) >> 1] >> (x & 1 ? 0 : 4) & 15; if (v && PART[day_][v]) px[y * N + x] = PART[day_][v]; }
    if (day_) for (int x = 60; x < N; x++) { int y = 70; while (y < LINE && px[y * N + x] != 12) y++; while (++y < LINE) if (!px[y * N + x]) cell(x, y, 15); }      /* far hills, pale; the mist shows light against them */
    if (day_) for (int i = 0; i < 7; i++) { const int half = (int)((float)MIST[i].w * 0.5f * (1.0f - cl)), mx = MIST[i].x + (int)(4.0f * sin1(t_ * 0.02f * MIST[i].v + 0.17f * (float)i) + 64.5f) - 64, my = MIST[i].y - (int)(7.0f * cl);
        if (half > 4) for (int k = 0; k < 2; k++) for (int x = mx - half + 5 * k; x <= mx + half - 3 * k; x++) if (x >= 0 && x < N) { u8 *c = &px[(my + 1 - k) * N + x]; *c = !*c || *c == 13 ? 15 : *c == 12 || *c == 15 ? 0 : *c; } }
    for (int x = 0; x < N; x++) if (!px[LINE * N + x]) cell(x, LINE, 12);
    for (int i = 0; i < STRINGS; i++) wob += ld_.a[i]; wob = wob * 0.3f > 1.6f ? 1.6f : wob * 0.3f;
    for (int y = LINE + 1; y < N; y++) { const int d = y - LINE, s = LINE - d * 27 / 20; if (s < 0) break; if ((y & 1) && d > 14) continue;      /* upside down in the water, fainter as it goes down */
        const int off = (int)(wob * (0.5f + 0.05f * (float)d) * sin1((float)d * 0.111f + t_ * 0.3f) + 64.5f) - 64;
        for (int x = 0; x < N; x++) { const int q = x + off, v = q < 0 || q >= N ? 0 : px[s * N + q]; if (day_) { if (v == 8 || (v == 13 && x > 80)) cell(x, y, 13); else if (v && v != 15 && (v != 12 || d < 14)) cell(x, y, 15); } else if (v == 7) cell(x, y, 14); else if (v == 8) cell(x, y, d < 22 ? 13 : 15); else if (v == 9) cell(x, y, d < 10 ? 13 : 15); else if (v == 10 || v == 12) cell(x, y, 15); } }
    for (int i = 0; i < STRINGS; i++) { if (!ru[i].live) continue; const float w = 0.034f - 0.003f * (float)i, near = 0.7f + 0.1f * (float)i, a = ld_.a[i] * near, t = ru[i].t, h = t < 6.0f ? 3.4f * near * ru[i].hit * ex_(-0.7f * t) : 0, from = 55.5f + 6.0f * (float)i, out = 4.0f + 42.0f * t;      /* the pluck's ripples: from where its leaf lands */
        for (int x = 0; x < N; x++) { if (sin1((float)x * 0.0143f * (1.0f + 0.13f * (float)i) + 0.33f * (float)i) + 0.6f * sin1((float)x * 0.0334f + 0.16f * (float)i) > 0.95f) continue; cell(x, (int)((float)WATER_[i] + 0.5f + a * sin1((float)x * w - ld_.ph[i] + 64.0f) + (h > 0.05f ? ripple_(h, fm_fabsf((float)x - from), out, t) : 0)), i + 1); } }
    for (u32 k = 0; k < 20 && k < shown_n; k++) { const u32 z = (shown_n - 1 - k) % SHOWN; const float a = (float)(tick_ - shown_[z].at) * (float)BLOCK / SR, v = shown_[z].v; if (a > 1.6f * v + 0.3f) continue;
        u32 q = (shown_n - k) * 2654435761u; q ^= q >> 15; q *= 2246822519u; q ^= q >> 13; const int x0 = 7 + (int)(q % 106u), y0 = 85 + (int)((q >> 8) % 31u); const float r = (2.0f + 13.0f * a) * (0.6f + 0.016f * (float)(y0 - 85));      /* where: out of its number, so it stays there as it spreads */
        for (int j = 0; j < 160; j += a > 0.9f ? 3 : a > 0.45f ? 2 : 1) cell((int)((float)x0 + r * sin1((float)j / 160.0f + 0.25f)), (int)((float)y0 + 0.5f + 0.26f * r * sin1((float)j / 160.0f)), a < 0.5f ? 7 : 14); }
    for (int q = 0; q < LEAVES; q++) if (ld_.leaf[q].on) {   /* slowly, side to side; where it lands a ring, and it floats off */
        const float t = ld_.leaf[q].t, u = t / 4.2f; const int c = ld_.leaf[q].i + 1, yw = WATER_[ld_.leaf[q].i]; const float x0 = ld_.leaf[q].x;
        if (u < 1.0f) { leaf_((int)(x0 + 9.0f * u + 3.5f * sin1(u * 1.5f)), (int)(ld_.leaf[q].y + ((float)yw - ld_.leaf[q].y) * u), sin1(u * 1.5f + 0.25f) > 0 ? 1 : -1, c); continue; }
        const float g = t - 4.2f, x = x0 + 5.5f + 0.9f * g; for (int k = 0; k < 2; k++) { const float r = 7.0f * g - 6.0f * (float)k; if (r > 2.0f && r < 17.0f) for (int j = 0; j < 160; j += r > 11.0f ? 2 : 1) cell((int)(x0 + 5.5f + r * sin1((float)j / 160.0f + 0.25f)), (int)((float)yw + 0.5f + 0.26f * r * sin1((float)j / 160.0f)), c); }
        box((int)x - 1, yw, 3, 1, c); }
    { char o[24]; o[0] = 0; if (t_ - t_word < 1.4f) cat(o, word_); else if (t_ - t_knob < 1.6f && mark_) { const int code = PAGE[page_].k[mark_ - 1]; char v[14]; val_of(v, code); cat(o, lab_of(code)); cat(o, " "); cat(o, v); } if (o[0]) { const int w = 6 * slen(o); box(58 - w / 2, 0, w + 5, 11, 0); cent(2, o, 7); } }
}
static void mark_page(void) { static const u8 K[2][4] = {{0, 8, 10, 7}, {0, 11, 13, 7}}; for (int i = 0; i < N * N; i++) px[i] = K[day_][MARK[i >> 2] >> (6 - 2 * (i & 3)) & 3]; }
/* the manual's address, for a phone: always dark on light, four modules clear round it */
static void book_page(void)
{
    const int d = 3 * ABOUT_QR_N + 24, x0 = 60 - d / 2; text(1, 0, "THE MANUAL", 8); if (!day_) box(x0, N - d, d, d, 7);
    for (int y = 0; y < ABOUT_QR_N; y++) for (int x = 0; x < ABOUT_QR_N; x++) if (ABOUT_QR[y] >> (ABOUT_QR_N - 1 - x) & 1) box(x0 + 12 + 3 * x, N - d + 12 + 3 * y, 3, 3, day_ ? 7 : 0);
}
