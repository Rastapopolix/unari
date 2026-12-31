/* The landscape (GLO), and the maker's mark. After Tessera's: it is to look at, it changes nothing, and what moves says something:
 *   the lines on the water   the six strings, A the farthest: one swells and falls as its string beats, and lies flat when it is pure. None: the string is off
 *   a falling leaf           a string was plucked, or a chant or a horn took a breath. It is that string's ink, and lands on its line
 *   the morning star         every string is pure (by day, the sun fills)
 *   the reflection           as still as the strings are, together
 * It has inks of its own (land_ink). Part of unari.c's unit. */
#include "art.h"
#include "about_qr.h"
enum { LINE = 80, LEAVES = 3 };
static const u8 WATER_[STRINGS] = {85, 89, 94, 100, 107, 115};
static struct { float a[STRINGS], ph[STRINGS], t[STRINGS], bp[STRINGS], calm, since; struct { float t, x, y; u8 on, i; } leaf[LEAVES]; } ld_ = {.since = 9.0f};
static u32 land_ink(int v)
{
    static const u32 NI[16] = {0, 0, 0, 0, 0, 0, 0, 0xF0F0F0, 0xFFE296, 0xB8923C, 0x6E5426, 0x382C16, 0x3A5470, 0x5E5338, 0x707070, 0x2C2618}, DA[16] = {0, 0, 0, 0, 0, 0, 0, 0x222222, 0xC87800, 0xA05C08, 0x7A4408, 0x4A2806, 0x8C96B8, 0xD8BC8C, 0xC4BCA8, 0xE0D2B8};
    u32 c = day_ ? DA[v] : NI[v]; if (look_ == 1 && v != 7) { const u32 g = ((c >> 16) * 5 + (c >> 8 & 255) * 9 + (c & 255) * 2) >> 4; c = g << 16 | g << 8 | g; } return c;
}
static void leaf_(int x, int y, int d, int c) { box(x, y, 2, 1, c); box(x - 1, y + 1, 3, 1, c); box(x - 1 + d, y + 2, 3, 1, c); cell(x + d, y + 3, c); }
static void land_step(float dt)
{
    int on = 0, pure = 1; ld_.since += dt;
    for (int i = 0; i < STRINGS; i++) {
        const run_t *r = &ru[i]; const float b = fm_fabsf(beat_now(i)), want = !r->live || r->still ? 0.0f : 0.9f + 1.1f * fm_sqrtf(b > 2.4f ? 2.4f : b), k = dt * 0.9f > 1.0f ? 1.0f : dt * 0.9f;
        ld_.a[i] += (want - ld_.a[i]) * k; ld_.ph[i] += dt * (b > 2.5f ? 2.5f : b); if (ld_.ph[i] > 64.0f) ld_.ph[i] -= 64.0f;
        if (r->live) { on++; pure &= r->still; if (ld_.since > 2.2f && (r->t < ld_.t[i] - 0.01f || (breathes(st.s[i][S_SOUND]) && r->bp < ld_.bp[i] - 0.5f))) for (int q = 0; q < LEAVES; q++) if (!ld_.leaf[q].on) {
            ld_.leaf[q].on = 1; ld_.leaf[q].i = (u8)i; ld_.leaf[q].t = 0; ld_.leaf[q].x = 50.0f + 6.0f * (float)i; ld_.leaf[q].y = 25.0f - 1.2f * (float)i; ld_.since = 0; break; } }
        ld_.t[i] = r->t; ld_.bp[i] = r->bp;
    }
    ld_.calm += on >= 2 && pure ? dt / 4.0f : -dt / 1.5f; ld_.calm = ld_.calm < 0 ? 0 : ld_.calm > 1.0f ? 1.0f : ld_.calm;
    for (int q = 0; q < LEAVES; q++) if (ld_.leaf[q].on && (ld_.leaf[q].t += dt) > 14.0f) ld_.leaf[q].on = 0;
}
static void land_page(float dt)
{
    static const u8 FEW[6][2] = {{110, 12}, {97, 36}, {113, 44}, {80, 40}, {104, 56}, {90, 6}}; float wob = 0; const float cl = ld_.calm < 0.3f ? 0 : (ld_.calm - 0.3f) / 0.7f; const int sx = 99, sy = 24;
    if (!sn_ok) { figure(1); memset(px, 0, sizeof px); } land_step(dt);
    if (!day_) { for (int i = 0; i < 6; i++) cell(FEW[i][0], FEW[i][1], 14);
        if (cl > 0) { const int n = 1 + (int)(6.0f * cl); cell(sx, sy, 7); for (int q = 1; q <= n; q++) { const int c = q * 2 <= n ? 7 : 14; cell(sx + q, sy, c); cell(sx - q, sy, c); cell(sx, sy + q, c); cell(sx, sy - q, c); } if (cl > 0.7f) { cell(sx + 1, sy + 1, 14); cell(sx - 1, sy + 1, 14); cell(sx + 1, sy - 1, 14); cell(sx - 1, sy - 1, 14); } } }
    else for (int y = -7; y <= 7; y++) for (int x = -7; x <= 7; x++) { const int d = x * x + y * y; if (d <= 52 && (d >= 38 || (cl > 0 && (float)d <= 40.0f * cl))) cell(sx + x, sy + y, 8); }
    for (int y = 0; y < SHORE_H; y++) for (int x = 0; x < N; x++) { const int v = SHORE[(y * N + x) >> 1] >> (x & 1 ? 0 : 4) & 15; if (v) px[y * N + x] = (u8)v; }
    for (int x = 0; x < N; x++) if (!px[LINE * N + x]) cell(x, LINE, 12);
    for (int i = 0; i < STRINGS; i++) wob += ld_.a[i]; wob = wob * 0.3f > 1.6f ? 1.6f : wob * 0.3f;
    for (int y = LINE + 1; y < N; y++) { const int d = y - LINE, s = LINE - d * 27 / 20; if (s < 0) break; if ((y & 1) && d > 14) continue;      /* upside down in the water, fainter as it goes down */
        const int off = (int)(wob * (0.5f + 0.05f * (float)d) * sin1((float)d * 0.111f + t_ * 0.3f) + 64.5f) - 64;
        for (int x = 0; x < N; x++) { const int q = x + off, v = q < 0 || q >= N ? 0 : px[s * N + q]; if (v == 8 || v == 7) cell(x, y, d < 22 ? 13 : 15); else if (v == 9) cell(x, y, d < 10 ? 13 : 15); else if (v == 10 || v == 12) cell(x, y, 15); } }
    for (int i = 0; i < STRINGS; i++) { if (!ru[i].live) continue; const float w = 0.052f - 0.005f * (float)i, a = ld_.a[i] * sin1(ld_.ph[i] * 0.5f);      /* full twice a turn: as often as it beats */
        for (int x = 0; x < N; x++) { if (sin1((float)x * 0.0143f * (1.0f + 0.13f * (float)i) + 0.33f * (float)i) + 0.6f * sin1((float)x * 0.0334f + 0.16f * (float)i) > 0.95f) continue; cell(x, (int)((float)WATER_[i] + 0.5f + a * sin1((float)x * w)), i + 1); } }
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
