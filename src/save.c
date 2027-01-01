/* What is kept on the FM-1: the drones under SAVE, the look, the gear's settings (keep.c's image, one flash sector shared with other firmwares). A write stops the sound for
 * up to 0.3 s and a drone has no STOP to wait for. So a drone you keep is written at once, and the sound dips for it: the app fades it out (dip_), writes, and fades it in.
 * Anything else that is kept waits until the FM-1 has been silent for a second and a half, or goes with the next drone. The browser has its own (save_buf). Part of
 * unari.c's unit, after panel.c.
 *   1 DRONES  how many settings a drone has, a string has, strings; then for each one kept: its place (0-6), its settings, each string's, which are on, which are twins: a byte each
 *   2 LOOK    colours, day, PAGE TIME     3 GEAR  gear.c's settings in their order (USB HOST is there, and not used)
 * FIXED: settings are only added at the end of their lists, so an older garden of them opens with the new ones as they come, and a newer one is read as far as it is known. */
static void kp_out(void)
{
    uint32_t a = kp_part(1); kp_b(G_N); kp_b(S_N); kp_b(STRINGS);
    for (int i = 0; i < SLOTS; i++) if (slot_used[i]) { const drone_t *d = &slots_[i]; kp_b(i); for (int k = 0; k < G_N; k++) kp_b(d->g[k]); for (int s = 0; s < STRINGS; s++) for (int k = 0; k < S_N; k++) kp_b(d->s[s][k]); for (int s = 0; s < STRINGS; s++) kp_b(d->on[s]); for (int s = 0; s < STRINGS; s++) kp_b(d->twin[s]); }
    kp_end(a); a = kp_part(2); kp_b(look_); kp_b(day_); kp_b(stay_old()); kp_end(a); a = kp_part(3); for (int k = 0; k < GE_N; k++) kp_b(gr_[k]); kp_end(a);
}
static void kp_in(int tag, const uint8_t *d, uint32_t n)
{
    if (tag == 1 && n >= 3) {
        const u32 gn = d[0], sn = d[1], ns = d[2], one = 1 + gn + ns * sn + 2 * ns; if (ns < STRINGS) return; d += 3; n -= 3;
        for (int i = 0; i < SLOTS; i++) slot_used[i] = 0;
        for (; n >= one; n -= one, d += one) {
            drone_t *o; const u8 *p = d + 1; if (d[0] >= SLOTS) continue; o = &slots_[d[0]]; drone_clear(o);
            for (u32 k = 0; k < gn; k++, p++) if (k < G_N) o->g[k] = (i16)lim(*p, 0, GP[k].max);
            for (u32 s = 0; s < ns; s++) for (u32 k = 0; k < sn; k++, p++) if (s < STRINGS && k < S_N) o->s[s][k] = (i16)lim(*p, 0, SP[k].max);
            for (int s = 0; s < STRINGS; s++) { o->on[s] = p[s] == 1; o->twin[s] = p[ns + (u32)s] == 1; }
            slot_used[d[0]] = 1;
        }
    }
    if (tag == 2 && n >= 3) { look_ = (u8)(d[0] % LOOKS); day_ = d[1] == 1; stay_from(d[2] % 3); }
    if (tag == 3) { for (u32 k = 0; k < n && k < GE_N; k++) if (k != GE_HOST) gr_[k] = (i16)lim(d[k], 0, GEP[k].max); gear_put(); }
}
static u8 lazy_;                                              /* something small waits for silence */
static __attribute__((unused)) void keep_loop(float dt, int faded, float silent)      /* each turn of the app's main loop. faded: the dip is all the way down; silent: for how many seconds nothing has been heard */
{
    const int asked = due_; due_ = 0;
    if (asked == 2) { kp_tap(0); if (kp_due) { dip_ = 1; lazy_ = 0; } } else if (asked) lazy_ = 1;
    if (dip_) { if (faded) { kp_frame(0, 0); dip_ = 0; } return; }
    if (lazy_ && silent >= 1.5f) { lazy_ = 0; if (kp_state == KS_FREE) { kp_tap(0); kp_frame(0, 0); return; } }
    kp_frame(dt, 1);
}
