/* SPDX-License-Identifier: GPL-3.0-only
 * The whole FM-1 firmware on the PC (tests/app_host.py): booted, played from the matrix, its sound and screen read back. After Strofa's. There is
 * no second core here, so this one does its part too, as the FM-1 does when that core is away. */
#include <stdio.h>
#include <sys/mman.h>
static unsigned writes; unsigned sim_room = 100000;
int sim_erase(unsigned o) { (void)o; writes++; return 0; }
int sim_prog(unsigned o, const unsigned char *s, unsigned n) { (void)o; (void)s; (void)n; writes++; return 0; }
int sim_read(unsigned o, unsigned char *d, unsigned n) { unsigned i; (void)o; for (i = 0; i < n; i++) d[i] = 0xFF; return 0; }
static unsigned short scr[240 * 240]; static unsigned blits;
void sim_blit(unsigned x, unsigned y, unsigned w, unsigned h, const unsigned short *px) { unsigned i, j; blits++; for (j = 0; j < h; j++) for (i = 0; i < w; i++) scr[(y + j) * 240 + x + i] = px[j * w + i]; }
static int bad; static void ok(const char *n, int v) { printf("%s %s\n", v ? "ok  " : "FAIL", n); if (!v) bad = 1; }
static float peak; static double sum; static unsigned over, cnt, pct = 50; enum { N_ = 32 };
static void audio(unsigned ms_) { int32_t o[2 * N_]; unsigned n = ms_ * 441u / (10u * N_), i, k; for (k = 0; k < n; k++) { app_audio_block(o, N_, 0); if (!(k & 3)) app_audio_done((pct * UNA_HALF_US / 100u + 1u) * UNA_TICKS); for (i = 0; i < 2 * N_; i++) { float a = (float)o[i] / 32768.f; if (a < 0) a = -a; if (a > peak) peak = a; sum += a * a; cnt++; if (!(a < 1.f)) over++; } } fm1_ms += ms_; }
static float rms(void) { const float r = (float)__builtin_sqrt(sum / (cnt ? cnt : 1)); sum = 0; cnt = 0; return r; }
static void run_(unsigned ms_) { unsigned k; for (k = 0; k < ms_; k += 40) { audio(40); app_frame(fm1_ms); } }
static const unsigned ID[14] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 0, 1};
static void hold(unsigned b) { fm1_in.pressed |= 1u << ID[b]; fm1_in.buttons |= 1u << ID[b]; app_frame(fm1_ms += 40); }
static void let(unsigned b) { fm1_in.buttons &= ~(1u << ID[b]); app_frame(fm1_ms += 40); }
static void press(unsigned b) { hold(b); let(b); }
static void key(unsigned k, unsigned ms_) { fm1_in.notes_pressed |= 1u << k; fm1_in.notes |= 1u << k; app_frame(fm1_ms); run_(ms_); fm1_in.notes &= ~(1u << k); app_frame(fm1_ms); audio(20); }
static void turn_(unsigned r, int d) { static const uint8_t E[7] = {0, 1, 6, 2, 3, 4, 5}; fm1_in.enc_steps[E[r]] = (int16_t)d; app_frame(fm1_ms += 100); }
static int strings_(void) { int n = 0, i; for (i = 0; i < un_STRINGS; i++) n += un_st.on[i]; return n; }
static char got[2000]; static void crow_read(void) { unsigned n = 0, k; while (n < 1900 && (k = crow_take((uint8_t *)got + n, 64))) n += k; got[n] = 0; }
int main(void)
{
    unsigned i, lit = 0, r = 7;
    if (mmap((void *)0x10000, 0x200000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) { puts("no low memory"); return 1; }
    memset((void *)0x10000, 0xFF, 0x200000);
    { int32_t o[64]; for (i = 0; i < 64; i++) o[i] = 9; app_audio_block(o, 32, 0); for (i = 0; i < 64; i++) lit += o[i] != 0; ok("silent until it is set up", !lit); }
    app_boot_settings(); app_boot_state(); app_master(1024);
    ok("the identity is Unari's", !strcmp(MELODEE_ID, "FM-1_627")); ok("the echo has room for its longest TIME", una_echo >= UNA_ECHO_LEAST);
    run_(400); ok("the power-on plays", un_boot_t > .3f && un_boot_t < 2.3f && blits > 4); run_(2200); ok("and is over", un_boot_t > 2.3f); lit = 0; for (i = 0; i < 240 * 240; i++) lit += scr[i] != 0; ok("the screen is drawn", lit > 2000); ok("and silence", peak < 2e-3f);
    press(un_B_PLAY); rms(); run_(6000); ok("PLAY plucks the tanpura", un_play_ && rms() > .03f && !over); ok("four strings", strings_() == 4);
    key(19, 400); ok("a white key adds one", strings_() == 5 && un_sel_ == 4); key(8, 40); ok("ERASE takes it off", strings_() == 4);
    turn_(1, 1); ok("ALGORITHM goes on a string", un_sel_ == 5); turn_(1, 1); press(un_B_ARP); ok("ARP: STRING", un_page_ == un_P_STRING); turn_(4, 1); ok("KNOB 2 puts it out of tune", un_st.s[0][un_S_BEAT] == 85); key(3, 200); ok("LOCK, black key 2", un_st.s[0][un_S_BEAT] == 80);
    press(un_B_HOME); for (i = 0; i < 8; i++) { fm1_in.enc_steps[3] = 1; app_frame(fm1_ms += 8); } ok("a quick turn of a short knob: a step a click", un_st.g[un_G_TONE] >= 0 && un_st.g[un_PAGE[0].k[1]] <= un_GP[un_PAGE[0].k[1]].max);
    for (i = 0; i < un_MADES; i++) { un_made_load((int)i); peak = 0; run_(900); if (!(peak < 1.f)) break; } ok("every drone, never past full", i == un_MADES && !over);
    ok("every harmonic at half load", un_cap_ == 32); pct = 105; run_(400); ok("over the limit: fewer", un_cap_ == 8); rms(); run_(500); ok("  and it sounds on", rms() > .02f); pct = 50; run_(30000); ok("  they come back", un_cap_ == 32);
    press(un_B_GLO); press(un_B_GLO); run_(200); ok("ABOUT", un_page_ == un_P_ABOUT && un_load_ > 0); press(un_B_HOME);
    hold(un_B_SAVE); press(un_B_GLO); let(un_B_SAVE); run_(2000); ok("SAVE + GLO: day", un_day_ && scr[239 * 240 + 120] != 0); hold(un_B_SAVE); press(un_B_GLO); let(un_B_SAVE);
    { int o = un_oct_; hold(un_B_UP); run_(700); key(3, 40); let(un_B_UP); ok("OCT+ held: help, and nothing changes", un_oct_ == o); press(un_B_UP); ok("  tapped, an octave", un_oct_ == o + 1); }
    press(un_B_SAVE); turn_(3, -40); turn_(5, 1); turn_(5, 1); ok("SAVE: one turn asks", !un_slot_used[0]); run_(400); turn_(5, 1); ok("  the next keeps it, until power-off", un_slot_used[0] && !strcmp(un_word_, "TILL OFF")); run_(200); app_service(fm1_ms);
    /* the USB host and Just Friends: off at power-on, nothing for crow; then on; and HOST going off lets every voice go before the port turns */
    app_usb_host(); ok("USB HOST is off at power-on", !uh.want && !un_jf_.on); uh_crow = 1; run_(400); ok("  and crow is told nothing", !crow_wants());
    un_made_load(4); un_jf_set(3, 1); un_jf_set(0, 1); un_jf_set(4, 1); app_usb_host(); ok("HOST on", uh.want == 1); uh.on = 1; run_(400); crow_read(); ok("crow.reset(), mode(1), four voices", !strncmp(got, "crow.reset()\nii.pullup(true) ii.jf.mode(1)\nii.jf.play_voice(1,", 62) && strstr(got, "play_voice(4,") && !strstr(got, "play_voice(5,"));
    un_jf_set(4, 0); app_usb_host(); ok("HOST off: the port waits", uh.want == 1); run_(40); app_usb_host(); crow_read(); ok("  every voice let go, then mode(0)", !strncmp(got, "ii.jf.play_voice(1,", 19) && strstr(got, "play_voice(4,") && strstr(got, ",0.00)") && !strcmp(got + strlen(got) - 14, "ii.jf.mode(0)\n")); app_usb_host(); ok("  then it goes off", !uh.want);
    un_jf_set(4, 1); app_usb_host(); run_(200); app_usb_host(); un_jf_set(4, 0); app_usb_host(); run_(480); app_usb_host(); ok("a crow that takes nothing: half a second, no more", uh.want == 1); run_(80); app_usb_host(); ok("  then off all the same", !uh.want); uh.on = 0; uh_crow = 0; un_jf_set(0, 0); un_jf_set(3, 0); run_(40);
    app_quiet(); peak = 0; run_(600); peak = 0; un_reverb_init(&un_rv); run_(40); peak = 0; run_(300);  ok("an update: silence", strings_() == 0 && peak < .01f);
    un_made_load(0); for (i = 0; i < 6000; i++) { r = r * 1103515245u + 12345u; switch (r >> 28 & 3) { case 0: { unsigned b = (r >> 8) % 14; if (fm1_in.buttons >> ID[b] & 1) let(b); else hold(b); break; } case 1: fm1_in.enc_steps[(r >> 8) % 7] = (int16_t)((int)(r >> 16 & 7) - 3); app_frame(fm1_ms += 40); break; default: { unsigned k = (r >> 8) % 27; if (fm1_in.notes >> k & 1) fm1_in.notes &= ~(1u << k); else { fm1_in.notes |= 1u << k; fm1_in.notes_pressed |= 1u << k; } app_frame(fm1_ms += 40); } } if (!(i & 3)) audio(20); }
    ok("6000 random presses, never past full", !over); ok("nothing was written to flash", !writes); puts(bad ? "FAILED" : "OK"); return bad;
}
