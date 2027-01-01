/* SPDX-License-Identifier: GPL-3.0-only
 * The whole FM-1 firmware on the PC (tests/app_host.py): booted, played from the matrix, its sound and screen read back. After Strofa's. There is
 * no second core here, so this one does its part too, as the FM-1 does when that core is away. */
#include <math.h>
#include <stdio.h>
#include <sys/mman.h>
static unsigned writes, astray; unsigned sim_room = 100000; static unsigned char nor[0x100000]; static float heard_at_write;      /* the flash; astray: a write outside the sector, or in its last 256 bytes */
static float now_loud(void);
int sim_erase(unsigned o) { writes++; astray += o != 0xF9000u; heard_at_write = now_loud(); memset(nor + o, 0xFF, 4096); return 0; }
int sim_prog(unsigned o, const unsigned char *s, unsigned n) { unsigned i; astray += o < 0xF9000u || o + n > 0xF9F00u; for (i = 0; i < n; i++) nor[o + i] &= s[i]; return 0; }
int sim_read(unsigned o, unsigned char *d, unsigned n) { memcpy(d, nor + o, n); return 0; }
static unsigned short scr[240 * 240]; static unsigned blits;
void sim_blit(unsigned x, unsigned y, unsigned w, unsigned h, const unsigned short *px) { unsigned i, j; blits++; for (j = 0; j < h; j++) for (i = 0; i < w; i++) scr[(y + j) * 240 + x + i] = px[j * w + i]; }
static int bad; static void ok(const char *n, int v) { printf("%s %s\n", v ? "ok  " : "FAIL", n); if (!v) bad = 1; }
static float peak, last_top; static float now_loud(void) { return last_top; } static double sum; static unsigned over, cnt, pct = 50; enum { N_ = 32 };
static void audio(unsigned ms_) { int32_t o[2 * N_]; unsigned n = ms_ * 441u / (10u * N_), i, k; for (k = 0; k < n; k++) { app_audio_block(o, N_, 0); if (!(k & 3)) app_audio_done((pct * UNA_HALF_US / 100u + 1u) * UNA_TICKS); last_top = 0; for (i = 0; i < 2 * N_; i++) { float a = (float)o[i] / 32768.f; if (a < 0) a = -a; if (a > last_top) last_top = a; if (a > peak) peak = a; sum += a * a; cnt++; if (!(a < 1.f)) over++; } } fm1_ms += ms_; }
static float rms(void) { const float r = (float)__builtin_sqrt(sum / (cnt ? cnt : 1)); sum = 0; cnt = 0; return r; }
static void run_(unsigned ms_) { unsigned k; for (k = 0; k < ms_; k += 40) { audio(40); app_service(fm1_ms); app_frame(fm1_ms); } }
static const unsigned ID[14] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 0, 1};
static void hold(unsigned b) { fm1_in.pressed |= 1u << ID[b]; fm1_in.buttons |= 1u << ID[b]; app_frame(fm1_ms += 40); }
static void let(unsigned b) { fm1_in.buttons &= ~(1u << ID[b]); app_frame(fm1_ms += 40); }
static void press(unsigned b) { hold(b); let(b); }
static void key(unsigned k, unsigned ms_) { fm1_in.notes_pressed |= 1u << k; fm1_in.notes |= 1u << k; app_frame(fm1_ms); run_(ms_); fm1_in.notes &= ~(1u << k); app_frame(fm1_ms); audio(20); }
static void turn_(unsigned r, int d) { static const uint8_t E[7] = {0, 1, 6, 2, 3, 4, 5}; fm1_in.enc_steps[E[r]] = (int16_t)d; app_frame(fm1_ms += 100); }
static int strings_(void) { int n = 0, i; for (i = 0; i < un_STRINGS; i++) n += un_st.on[i]; return n; }
static char got[2000]; static void crow_read(void) { unsigned n = 0, k; while (n < 1900 && (k = crow_take((uint8_t *)got + n, 64))) n += k; got[n] = 0; }
static int says(const char *s) { return !strcmp(un_word_, s); }
static void power_on(void) { memset(un_slot_used, 0, sizeof un_slot_used); memset(un_slots_, 0, sizeof un_slots_); un_look_ = un_day_ = un_stay_ = 0; un_play_ = 0; app_boot_storage(); app_boot_state(); app_master(1024); run_(200); }
static void silent_(void) { unsigned i; for (i = 0; i < un_STRINGS; i++) { un_st.on[i] = 0; un_ru[i].live = 0; } un_play_ = 0; un_delay_purge(&un_dl); un_reverb_init(&un_rv); memset(un_rin_, 0, sizeof un_rin_); memset(un_rw_, 0, sizeof un_rw_); }
#define BK_OK(w, v) ok(w, v)
#define BK_SECTOR (nor + 0xF9000)
#define BK_TURN() app_service(fm1_ms)
#define BK_PLAY() do { un_made_load(4); run_(600); } while (0)
#define BK_STOP() do { silent_(); run_(1200); } while (0)
#define BK_AGAIN() (void)un_kp_open()
static un_drone_t bk_was;
#define BK_SAME() (un_slot_used[0] && !memcmp(&un_slots_[0], &bk_was, sizeof bk_was))
#define BK_CHANGE() (un_slots_[0].g[0] ^= 3)
#include "backup_check.h"
int main(void)
{
    unsigned i, lit = 0, r = 7;
    if (mmap((void *)0x10000, 0x200000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) { puts("no low memory"); return 1; }
    memset((void *)0x10000, 0xFF, 0x200000);
    { int32_t o[64]; for (i = 0; i < 64; i++) o[i] = 9; app_audio_block(o, 32, 0); for (i = 0; i < 64; i++) lit += o[i] != 0; ok("silent until it is set up", !lit); }
    memset(nor, 0xFF, sizeof nor); app_boot_settings(); app_boot_storage(); app_boot_state(); app_master(1024);
    ok("the identity is Unari's", !strcmp(MELODEE_ID, "FM-1_627")); ok("the echo has room for its longest TIME", una_echo >= UNA_ECHO_LEAST);
    run_(400); ok("the power-on plays", un_boot_t > .3f && un_boot_t < 2.3f && blits > 4); run_(2200); ok("and is over", un_boot_t > 2.3f); lit = 0; for (i = 0; i < 240 * 240; i++) lit += scr[i] != 0; ok("the screen is drawn", lit > 2000); ok("and silence", peak < 2e-3f);
    press(un_B_PLAY); rms(); run_(6000); ok("PLAY plucks the tanpura", un_play_ && rms() > .03f && !over); ok("four strings", strings_() == 4);
    key(19, 400); ok("a white key adds one", strings_() == 5 && un_sel_ == 4); key(8, 40); ok("ERASE takes it off", strings_() == 4);
    turn_(1, 1); ok("ALGORITHM goes on a string", un_sel_ == 5); turn_(1, 1); press(un_B_ARP); ok("ARP: STRING", un_page_ == un_P_STRING); turn_(4, 1); ok("KNOB 2 puts it out of tune", un_st.s[0][un_S_BEAT] == 85); key(3, 200); ok("LOCK, black key 2", un_st.s[0][un_S_BEAT] == 80);
    press(un_B_HOME); for (i = 0; i < 8; i++) { fm1_in.enc_steps[3] = 1; app_frame(fm1_ms += 8); } ok("a quick turn of a short knob: a step a click", un_st.g[un_G_TONE] >= 0 && un_st.g[un_PAGE[0].k[1]] <= un_GP[un_PAGE[0].k[1]].max);
    for (i = 0; i < un_MADES; i++) { un_made_load((int)i); peak = 0; run_(900); if (!(peak < 1.f)) break; } ok("every drone, never past full", i == un_MADES && !over);
    ok("every harmonic at half load", un_cap_ == 32); pct = 105; run_(400); ok("over the limit: fewer", un_cap_ == 8); rms(); run_(500); ok("  and it sounds on", rms() > .02f); pct = 50; run_(30000); ok("  they come back", un_cap_ == 32);
    press(un_B_GLO); turn_(0, 1); turn_(0, 1); turn_(0, 1); turn_(0, 1); turn_(0, 1); turn_(0, 1); turn_(0, 1); run_(200); ok("ABOUT", un_page_ == un_P_ABOUT && un_load_ > 0); press(un_B_HOME);
    hold(un_B_SAVE); press(un_B_GLO); let(un_B_SAVE); run_(2000); ok("SAVE + GLO: day", un_day_ && scr[239 * 240 + 120] != 0); hold(un_B_SAVE); press(un_B_GLO); let(un_B_SAVE);
    { int o = un_oct_; hold(un_B_UP); run_(700); key(3, 40); let(un_B_UP); ok("OCT+ held: help, and nothing changes", un_oct_ == o); press(un_B_UP); ok("  tapped, an octave", un_oct_ == o + 1); }
    press(un_B_SAVE); turn_(3, -40); turn_(5, 1); turn_(5, 1); ok("SAVE: one turn asks", !un_slot_used[0]); run_(400); turn_(5, 1); { const unsigned w = writes; ok("  the next keeps it", un_slot_used[0]); peak = 0; run_(40); run_(400); ok("  and it is written, the sound down first", writes == w + 1 && !astray && says("SAVED") && heard_at_write < 1e-3f); rms(); run_(600); ok("  the drone sounds on", rms() > .02f && una_fade == 1.0f); }
    { /* power-on: the drone is there, and the settings; USB HOST is not */
        const un_drone_t was = un_slots_[0]; unsigned w; un_gear_set(un_GE_CH, 6); un_gear_set(un_GE_BEND, 3); un_gear_set(un_GE_HOST, 1); un_due(1); w = writes; run_(3000); ok("a setting waits while it sounds", writes == w);
        silent_(); run_(2600); ok("  and is written in silence", writes == w + 1 && !astray); power_on(); ok("power-on: the drone as it was", un_slot_used[0] && !un_slot_used[1] && !memcmp(&un_slots_[0], &was, sizeof was)); ok("  the settings, but not USB HOST", un_gear_get(un_GE_CH) == 6 && un_gear_get(un_GE_BEND) == 3 && !un_gear_get(un_GE_HOST) && !un_host_on_);
        un_gear_set(un_GE_CH, 0); un_gear_set(un_GE_BEND, 0); { int k, s; for (k = 0; k < un_G_N; k++) if (un_GP[k].max > 255) break; for (s = 0; s < un_S_N; s++) if (un_SP[s].max > 255) break; ok("every setting fits its byte", k == un_G_N && s == un_S_N); }
        ok("seven drones fit with room for more", 12 + 4 + 3 + 7 * (1 + un_G_N + un_STRINGS * un_S_N + 12) + 4 + 3 + 4 + un_GE_N + 200 < (int)sizeof un_kp_im);
        /* the whole of it, full: every slot */
        for (w = 0; w < 7; w++) { un_slots_[w] = un_st; un_drone_made(&un_slots_[w], (int)w * 3); un_slot_used[w] = 1; } { static un_drone_t all[7]; memcpy(all, un_slots_, sizeof all); un_due(2); run_(400); power_on(); ok("  all seven come back", !memcmp(all, un_slots_, sizeof all)); }
        /* damaged; then another firmware's */
        nor[0xF9000 + 300] ^= 4; power_on(); ok("damaged: said, and not used", says("SAVE BROKEN") && !un_slot_used[0]); nor[0xF9000 + 300] ^= 4; power_on(); ok("  whole again", un_slot_used[6]);
        memcpy(nor + 0xF9000, "RPL1", 4); w = writes; power_on(); un_made_load(4); un_due(1); silent_(); run_(3000); ok("another firmware's data is never written over by itself", writes == w && !un_slot_used[0]);
        un_made_load(4); un_page_ = un_P_PRESETS; un_slot_ = 0; turn_(5, 1); run_(400); un_page_ = un_P_PRESETS; turn_(5, 1); run_(200); ok("  a drone kept: it asks", writes == w && says("OVERWRITE?") && un_kp_ask > 0); un_page_ = un_P_PRESETS; turn_(5, 1); run_(400); ok("  turned again, it is replaced", writes == w + 1 && !memcmp(nor + 0xF9000, "UNA1", 4) && says("SAVED"));
        un_slots_[0] = un_st; un_due(2); run_(400); silent_(); run_(1200); bk_was = un_slots_[0]; usb.config = 1; bk_checks(); usb.config = 0; power_on(); un_made_load(4); run_(400); }
    /* the USB host and Just Friends: off at power-on, nothing for crow; then on; and HOST going off lets every voice go before the port turns */
    app_usb_host(); ok("USB HOST is off at power-on", !uh.want && !un_jf_.on); uh_crow = 1; run_(400); ok("  and crow is told nothing", !crow_wants());
    un_made_load(4); un_gear_set(un_GE_JMODE, 1); un_gear_set(un_GE_JF, 1); un_gear_set(un_GE_HOST, 1); app_usb_host(); ok("HOST on", uh.want == 1); uh.on = 1; run_(400); crow_read(); ok("crow.reset(), mode(1), four voices", !strncmp(got, "crow.reset()\nii.pullup(true) ii.jf.mode(1)\nii.jf.play_voice(1,", 62) && strstr(got, "play_voice(4,") && !strstr(got, "play_voice(5,"));
    { const float sa = un_sa_hz(); un_gear_set(un_GE_IN1, 1); un_gear_set(un_GE_IN2, 7); run_(60); crow_read(); ok("its inputs asked for", strstr(got, "input[2].mode('stream',0.02)\n")); const unsigned w = un_shown_n; crow_in((const uint8_t *)"^^change(1,1)\n\r^^stre", 21); crow_in((const uint8_t *)"am(2,1.0)\n\r", 11); run_(300); ok("  and heard: a strike, an octave up", un_shown_n == w + 1u && un_sa_hz() > 1.99f * sa && un_sa_hz() < 2.01f * sa); un_gear_set(un_GE_IN1, 0); un_gear_set(un_GE_IN2, 0); run_(300); crow_read(); app_usb_host(); }
    un_gear_set(un_GE_HOST, 0); app_usb_host(); ok("HOST off: the port waits", uh.want == 1); run_(40); app_usb_host(); crow_read(); ok("  every voice let go, then mode(0)", !strncmp(got, "ii.jf.play_voice(1,", 19) && strstr(got, "play_voice(4,") && strstr(got, ",0.00)") && !strcmp(got + strlen(got) - 14, "ii.jf.mode(0)\n")); fm1_ms += 100; app_usb_host(); ok("  then it goes off", !uh.want);
    un_gear_set(un_GE_HOST, 1); app_usb_host(); run_(200); app_usb_host(); un_gear_set(un_GE_HOST, 0); app_usb_host(); run_(480); app_usb_host(); ok("a crow that takes nothing: half a second, no more", uh.want == 1); run_(80); app_usb_host(); ok("  then off all the same", !uh.want); uh.on = 0; uh_crow = 0; un_gear_set(un_GE_JF, 0); un_gear_set(un_GE_JMODE, 0); run_(40);
    { /* MIDI out, by USB to a computer: a channel a string */
        unsigned ons = 0, bends = 0, rpn = 0, chans = 0; usb.config = 1; mo_r = mo_w; run_(200); mo_r = mo_w; un_gear_set(un_GE_MIDI, 1); run_(400); for (; mo_r != mo_w; mo_r++) { const uint32_t q = midi_out_q[mo_r % (sizeof midi_out_q / sizeof *midi_out_q)], s = q >> 12 & 15u; ons += s == 9u; bends += s == 14u; rpn += s == 11u; if (s == 9u) chans |= 1u << (q >> 8 & 15u); }
        ok("MIDI out: a note a string, each on its channel, after its bend range", ons == 4 && chans == 15u && rpn == 36u && bends >= 6u); un_gear_set(un_GE_MIDI, 0); run_(80); ons = 0; for (; mo_r != mo_w; mo_r++) ons += (midi_out_q[mo_r % (sizeof midi_out_q / sizeof *midi_out_q)] >> 12 & 15u) == 8u; ok("  off: let go", ons == 4); usb.config = 0; }
    /* one oscillator, two sides (strings.c): each side at its own pitch, a hair apart, and as strong as the other however far they have drifted */
    { double re[2][2] = {{0}}, im[2][2] = {{0}}, d, want; const un_drone_t was = un_st; int k, j, w; float f; static float m[5][32]; un_hush(); un_play_ = 0; for (k = 0; k < 6; k++) un_st.on[k] = k == 0; un_st.s[0][un_S_SOUND] = un_SINE; un_st.s[0][un_S_OCT] = 4; un_st.s[0][un_S_PAN] = 10; un_st.s[0][un_S_GLIDE] = 0; un_ge[un_G_SDEP] = un_ge[un_G_AIR] = un_ge[un_G_SHD] = 0; un_ru[0].f = 0; un_ru[0].live = 0;
      for (k = 0; k < 9 * 1378; k++) { un_control(); un_strings(0, 2, m); f = un_ru[0].f; w = k >= 2 * 1378 && k < 3 * 1378 ? 0 : k >= 8 * 1378 ? 1 : -1; if (w >= 0) for (j = 0; j < 32; j++) { const double t = 6.283185307179586 * f * (k * 32.0 + j) / 44100.0, l = (m[0][j] - 0.3 * m[1][j]) / 0.91, r = (m[1][j] - 0.3 * m[0][j]) / 0.91; re[w][0] += l * cos(t); im[w][0] += l * sin(t); re[w][1] += r * cos(t); im[w][1] += r * sin(t); } }
      d = (atan2(re[1][1], im[1][1]) - atan2(re[1][0], im[1][0])) - (atan2(re[0][1], im[0][1]) - atan2(re[0][0], im[0][0])); want = 6.283185307179586 * f * 0.00032 * 6.0 * 1378 * 32 / 44100.0; d = remainder(d - want, 6.283185307179586); printf("     at %.1f Hz, off by %.5f of a turn in 6 s; strengths %.5f and %.5f\n", f, d / 6.283185307179586, hypot(re[0][1], im[0][1]) / hypot(re[0][0], im[0][0]), hypot(re[1][1], im[1][1]) / hypot(re[1][0], im[1][0]));
      ok("the two sides, each at its own pitch", fabs(d) < 0.02); ok("  and as strong as each other", fabs(hypot(re[0][1], im[0][1]) / hypot(re[0][0], im[0][0]) - 1) < 0.003 && fabs(hypot(re[1][1], im[1][1]) / hypot(re[1][0], im[1][0]) - 1) < 0.003); un_st = was; un_hush(); run_(40); }
    app_quiet(); peak = 0; run_(600); peak = 0; un_reverb_init(&un_rv); run_(40); peak = 0; run_(300);  ok("an update: silence", strings_() == 0 && peak < .01f);
    un_made_load(0); for (i = 0; i < 6000; i++) { r = r * 1103515245u + 12345u; switch (r >> 28 & 3) { case 0: { unsigned b = (r >> 8) % 14; if (fm1_in.buttons >> ID[b] & 1) let(b); else hold(b); break; } case 1: fm1_in.enc_steps[(r >> 8) % 7] = (int16_t)((int)(r >> 16 & 7) - 3); app_frame(fm1_ms += 40); break; default: { unsigned k = (r >> 8) % 27; if (fm1_in.notes >> k & 1) fm1_in.notes &= ~(1u << k); else { fm1_in.notes |= 1u << k; fm1_in.notes_pressed |= 1u << k; } app_frame(fm1_ms += 40); } } if (!(i & 3)) audio(20); }
    ok("6000 random presses, never past full", !over); ok("every write in its own place", !astray); puts(bad ? "FAILED" : "OK"); return bad;
}
