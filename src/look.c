/* The colours: Reel's four sets of Tessera's inks, a string each, by night on black and by day on paper. The drawing writes a string's ink (1 to 6) or the
 * accent (7), and 8 more for faint; colours() says what each is. Colour says nothing alone: a string has its letter. FIXED: a look's number is saved. */
enum { LOOKS = 4 };
static const struct { const char *name; u32 n[6], d[6]; } LOOK[LOOKS] = {
    {"MOSAIC", {0xFFD020, 0x88C0FF, 0xFF58B0, 0x60FF80, 0xC096FF, 0x40E0D0}, {0x643C08, 0x1E328C, 0x8C102E, 0x105422, 0x642882, 0x005054}},
    {"MONO", {0x9C9C9C, 0x9C9C9C, 0x9C9C9C, 0x9C9C9C, 0x9C9C9C, 0x9C9C9C}, {0x50504C, 0x50504C, 0x50504C, 0x50504C, 0x50504C, 0x50504C}},
    {"SUNSET", {0xFF9028, 0xFF58B0, 0xC096FF, 0xFFD020, 0xFF7064, 0xFFB0D8}, {0x643C08, 0x8C102E, 0x642882, 0x005054, 0x105422, 0x1E328C}},
    {"OCEAN", {0x88C0FF, 0x40E0D0, 0x60FF80, 0xC096FF, 0xFFB0D8, 0xB4FF00}, {0x1E328C, 0x005054, 0x105422, 0x642882, 0x8C102E, 0x643C08}}};
static u32 land_ink(int v);                                   /* land.c: the landscape and the mark have inks of their own, own_ink */
static u8 look_, day_, sel_, own_ink;                                  /* sel_: the string chosen, which MONO shows in the accent */
EXPORT(colours) const u8 *colours(void)
{
    static u8 c_[48]; const u32 bg = day_ ? 0xECE8DC : 0x000000, acc = day_ ? 0x222222 : 0xF0F0F0;
    for (int v = 0; v < 16; v++) { const int i = v & 7; const u32 c = own_ink && v > 6 ? land_ink(v) : !i ? bg : i == 7 || (look_ == 1 && i == sel_ + 1) ? acc : day_ ? LOOK[look_].d[i - 1] : LOOK[look_].n[i - 1];
        for (int j = 0; j < 3; j++) { const u32 a = c >> (16 - 8 * j) & 255, b = bg >> (16 - 8 * j) & 255; c_[3 * v + j] = (u8)(own_ink ? (v && v < 7 ? (a * 3 + b) / 4 : a) : v > 8 ? (a * 5 + b) / 6 : a); } }
    return c_;
}
EXPORT(is_day) int is_day(void) { return day_; }
EXPORT(set_day) void set_day(int d) { day_ = d != 0; }
