/* The logo, moving: the power-on, and the install page's picture (logo(), called by the page). It says what Unari does: the halo beats, and comes to rest as a string does when
 * it is tuned, while the statue rises out of the water. Whole, it is the logo to the cell: 32 x 32 of them, three dots each. The power-on takes 2.2 s, makes no sound and
 * holds nothing up; any touch ends it. At its end the halo opens into the circle the petals stand on. Part of unari.c's unit. */
enum { BOOT_MS = 2200, LX = 12, LY = 3 };
static float boot_t;
static const u8 HALF_[20] = {1, 2, 2, 3, 4, 4, 4, 3, 2, 2, 5, 6, 7, 7, 7, 7, 9, 10, 10, 9};      /* the statue, half as wide as this, from row 5 down */
static float ease_(float a, float b, float t) { t = (t - a) / (b - a); return t <= 0 ? 0 : t >= 1.0f ? 1.0f : t * t * (3.0f - 2.0f * t); }
static void cell3(int x, int y, int c) { box(LX + 3 * x, LY + 3 * y, 3, 3, c); }
/* water, statue and ring: how much of each there is, 0 to 1. beat: how far the halo swings, in cells; ph where in its swing. c the ink */
static void logo_pic(float water, float statue, float ring, float beat, float ph, int c)
{
    const int w = (int)(42.0f * water + 0.5f), top = 25 - (int)(20.0f * statue + 0.5f); box(60 - w, LY + 78, 2 * w, 6, c);
    for (int k = 0; k < 3; k++) { const int d = (int)(beat * 2.0f * fm_sinf(ph * 0.7f + 2.0f * (float)k) + 64.5f) - 64; if (water > 0.6f) box(LX + 15 + 24 * k + d, LY + 87, 18, 4, c); }
    for (int y = top < 5 ? 5 : top; y < 25; y++) for (int x = 16 - HALF_[y - 5]; x < 16 + HALF_[y - 5]; x++) cell3(x, y, c);
    for (int y = 0; y < 16; y++) for (int x = 0; x < 32; x++) {      /* the ring closes from the shoulders up, both sides at once */
        const float dx = (float)x - 15.5f, dy = (float)y - 11.0f, q = fm_sqrtf(dx * dx + dy * dy); if (q < 5.0f || q > 14.5f) continue;
        const float up = 0.5f - 0.5f * dy / q; if (up > ring * 1.02f) continue;      /* 0 at the bottom, 1 at the top */
        const float co = dy / q, c2 = 2 * co * co - 1, c4 = 2 * c2 * c2 - 1, r = beat * (0.8f * c2 * fm_cosf(ph) + 0.6f * c4 * fm_sinf(1.3f * ph));
        if (q > 8.6f + r && q <= 10.3f + r) cell3(x, y, c); }
}
static void boot_page(void)
{
    const float t = boot_t * 1000.0f, s = 1.0f - ease_(250, 1250, t); own_ink = 1;
    if (t < 1750) { logo_pic(ease_(0, 450, t), ease_(300, 1000, t), ease_(350, 1050, t), 2.2f * s, 9.0f * boot_t, 8); if (t > 1000) cent(108, "UNARI", t > 1120 ? 8 : 9); return; }
    { const float u = ease_(1750, BOOT_MS, t), r = 29.5f + 9.0f * u, cy = (float)LY + 34.5f + 23.5f * u; const int c = t < 1850 ? 9 : t < 1950 ? 10 : 11;
        if (t < 2050) { box(18, LY + 78, 84, 6, c); for (int y = 5; y < 25; y++) for (int x = 16 - HALF_[y - 5]; x < 16 + HALF_[y - 5]; x++) cell3(x, y, c); }
        for (int q = 0; q < 900; q++) { const float a = (float)q * 0.0069813f, sa = fm_sinf(a), ca = fm_cosf(a); for (float k = 0; k < 4.0f - 2.0f * u; k += 1.0f) cell((int)(60.5f + (r - k) * sa), (int)(cy + 0.5f + (r - k) * ca), 8); } }
}
static void touched(void) { boot_t = 9.0f; }
EXPORT(boot_at) void boot_at(int ms) { boot_t = 0.001f * (float)ms; }      /* a page may start it again (0), or have none (9999) */
/* the install page's: at 0 to 1000 is how far the writing has got. The halo beats less and less, and is still at the end; cut off, it all stops, faint */
EXPORT(logo) const u8 *logo(int at, int failed, float t)
{
    const float p = 0.001f * (float)lim(at, 0, 1000), beat = 2.4f * (1.0f - p); memset(px, 0, sizeof px); own_ink = 1;
    for (int y = 5; y < 25; y++) for (int e = 0; e < 2; e++) cell3(e ? 15 + HALF_[y - 5] : 16 - HALF_[y - 5], y, 11);      /* where it will be */
    logo_pic(p * 4.0f > 1.0f ? 1.0f : p * 4.0f, p, 0.15f + 0.85f * p, failed ? 0.6f * beat : beat, failed ? 1.0f : 3.0f * t, failed ? 10 : 8); return px;
}
