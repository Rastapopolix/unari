/* SPDX-License-Identifier: GPL-3.0-only
 * Unari: the FM-1 firmware's unity build, on Tessera's platform (Theo Dainis; Felucca's, by Leo Kuroshita, under it):
 *   python3 tessera/tools/build.py --app .
 * After Strofa's app.c. The platform keeps the boot, USB, the audio interrupt and the update entry; this file defines the app_* hooks and hands the panel, the
 * screen and the sound to src/unari.c, the same code as the browser's.
 * What is kept (src/save.c) is in the flash sector the family shares, with its own mark. MIDI goes out by USB; none is listened to yet. The USB host, for crow and MIDI gear,
 * is off at power-on.
 * The audio interrupt owns the strings; the hands reach them only while it waits (HANDS). */
#include "build_options.h"
#ifndef MELODEE_CACHE_RAM
#define MELODEE_CACHE_RAM 0
#endif
#ifndef MELODEE_CORE1_TEST
#define MELODEE_CORE1_TEST 0
#endif
#define MELODEE_FLASH 1                                 /* the update entry needs the driver */
#define MELODEE_OTA 1                                   /* always replaceable over USB */
#define MELODEE_OTA_DRYRUN 0
#define MELODEE_USB_AUDIO 1
#define UH_CDC 1                                        /* a crow on the host */
#define UH_MULTI 1                                      /* (which needs this) */
#define MELODEE_USB_HOST 1
#define MELODEE_CDC 0
#define MELODEE_UART 1
#ifndef MELODEE_ID
#define MELODEE_ID "FM-1_627"                           /* "NAR" on a phone's keys: its first letters start with an 8, which is Tessera's */
#endif
#ifndef MELODEE_VERSION
#define MELODEE_VERSION "v0.1-test"
#endif
#define APP_USB_BCD 0x0C01                       /* (its own: docs/design/new-firmware.md has the list) */
#define APP_USB_STR2 {22, 3, 'U', 0, 'n', 0, 'a', 0, 'r', 0, 'i', 0, ' ', 0, 'F', 0, 'M', 0, '-', 0, '1', 0}
#define APP_USB_STR3 {18, 3, 'U', 0, 'n', 0, 'a', 0, 'r', 0, 'i', 0, ' ', 0, 'I', 0, 'n', 0}
#define APP_USB_STR4 {20, 3, 'U', 0, 'n', 0, 'a', 0, 'r', 0, 'i', 0, ' ', 0, 'O', 0, 'u', 0, 't', 0}
#define TESS_BIG_SCREEN 0
#include <stdint.h>
#include "fm1_time.h"
#include "fm1_sys.h"
#include "fm1_power.h"
#include "fm1_clock.h"
#include "fm1_irq.h"
#include "fm1_guard.h"
#include "fm1_cache.h"
#include "fm1_multicore.h"
#include "fm1_input.h"
#include "fm1_timer.h"
#include "fm1_audio.h"
#include "fm1_adc.h"
#include "fm1_lcd_hw.h"
#include "melodee_tables.h"
#include "libc.c"
#ifndef LCD_BAUD
#define LCD_BAUD 1u                                     /* 30 MHz, as Soft Wax found clean */
#endif
#include "lcd.c"
#include "gfx.c"
#include "core.h"
#define MIDI_TIME_NOW() fm1_ticks()
#define MIDI_TICKS_PER_MS (1000u * FM1_TICKS_PER_US)
#include "usb.c"
#include "midi_uart.c"
static void bk_byte(uint8_t b);                          /* the backup (backup.c) */
static void app_sysex_byte(uint8_t b) { bk_byte(b); }
static int app_sysex_short(const uint8_t *m, uint32_t n) { (void)m; (void)n; return 0; }
static void hexs(char *b, uint32_t v)
{
    uint32_t i;
    for (i = 0; i < 8u; i++) b[i] = "0123456789ABCDEF"[(v >> (28u - 4u * i)) & 15u];
    b[8] = 0;
}
static void scr_wake_now(void);                         /* device.c */
static void crash_where(char *b, uint32_t audio, uint32_t stage, uint32_t page, uint32_t ms)
{
    (void)stage; (void)page; (void)ms;
    str_cpy(b, audio ? "IN AUDIO" : "MAIN LOOP", 10);
}

/* ---- Unari ---- */
#define UN_DEVICE 1
#define SW_DEVICE 1
#define EXPORT(n) static
#define SW_HOT __attribute__((noinline, section(".audio_text"), aligned(16)))
#define SW_POOL __attribute__((section(".pool")))
#define UN_MIXN 32
#define UN_SUBMIT(f) audio_worker_submit(f, 0)
#define UN_JOIN() audio_worker_join()
#define UN_PUBLISH() RING_PUBLISH()
#define UN_SEND(st, a, b) midi_out_event((uint32_t)(st) >> 4 | (uint32_t)(st) << 8 | (uint32_t)(a) << 16 | (uint32_t)(b) << 24)      /* (from the audio, as it wants; on the host, to every device) */
#if defined __has_include
#if __has_include("build_no.h")
#include "build_no.h"                                   /* GitHub's: UN_BUILD "BUILD 12" */
#endif
#endif
#ifndef UN_BUILD
#define UN_BUILD MELODEE_VERSION
#endif
int kp_read(uint8_t *b, uint32_t n);                     /* below */
int kp_write(const uint8_t *b, uint32_t n);
#include "un_names.h"                                   /* its short names, apart from the platform's */
#include "../src/unari.c"
enum { UNA_BLOCK = BLOCK, UNA_ECHO_MOST = POOL_SAMPLES, UNA_HALF_US = HALF_FRAMES * 1000000 / 44100, UNA_TICKS = FM1_TICKS_PER_US };
typedef char una_same_id[sizeof UN_ID == sizeof MELODEE_ID ? 1 : -1];
#include "un_names_end.h"
#define DEV_LIGHTS 2
#define DEV_DARK 0
#define DEV_POWER(l) (void)(l)
#include "device.c"
typedef char una_block_fits[(uint32_t)CTL == (uint32_t)UNA_BLOCK && UNA_BLOCK == UN_MIXN ? 1 : -1];
#define HANDS(x) do { const uint32_t una_f = irq_save(); x; irq_restore(una_f); } while (0)

static volatile uint8_t una_ready;
static uint32_t una_master = 1024u;
static uint16_t una_ink[16];                             /* what each byte of the screen is now, for the panel */
static void una_inks(void)
{
    const uint8_t *c = un_colours();
    uint32_t i;
    for (i = 0; i < 16u; i++) una_ink[i] = swap16((uint16_t)((c[3u * i] >> 3) << 11 | (c[3u * i + 1u] >> 2) << 5 | c[3u * i + 2u] >> 3));
}
static void app_boot_settings(void) { ux.bg = 0; ux.theme = ux.text = ux.ink = 0xE71Fu; }
static void app_boot_clock(uint32_t mhz) { (void)mhz; }
static void app_boot_splash(void) { lcd_fill(0, 0, 240, 240, 0); }
extern uint8_t _resource_start[], _resource_end[];      /* the platform's free memory (app.ld): first GRIND's loop, then the echo with what is left */
enum { UNA_GRIND = 16384, UNA_ECHO_LEAST = 2 * 29056 };  /* samples: ECHO's longest TIME, 1.27 s, needs so many */
static uint32_t una_echo;
static void una_settled(void) { un_dip_ = 0; una_inks(); }
static void app_boot_state(void)
{
    const uint32_t have = (uint32_t)(_resource_end - _resource_start) / 2u;
    short *at = (short *)(void *)_resource_start;
    if (have < 2u * UNA_GRIND + 8192u) return;          /* (never: the linker promises more) */
    un_gl_[0] = at; un_gl_[1] = at + UNA_GRIND; memset(at, 0, 4u * UNA_GRIND);
    una_echo = have - 2u * UNA_GRIND; if (una_echo > UNA_ECHO_MOST) una_echo = UNA_ECHO_MOST;
    un_pool_ = at + 2u * UNA_GRIND; un_pool_n = (int)una_echo;
    un_init();
    (void)un_kp_open();
    una_settled();
    RING_PUBLISH();
    una_ready = 1;
}
static void app_boot_cores(void) {}
static void app_boot_start(void) {}
static void app_boot_shown(void) {}
static void app_loop_start(uint32_t ms) { (void)ms; }
static int crow_wants(void) { return un_crow_wants_(); }
static uint32_t crow_take(uint8_t *b, uint32_t max) { return un_crow_take_(b, max); }
static void crow_in(const uint8_t *b, uint32_t n) { un_crow_heard_(b, n); }      /* what it says of its inputs */
static void una_usb(void)                               /* what the host found, for the page USB */
{
    static const uint8_t WHY[16] = {[UH_R_HUB] = 1, [UH_R_NOMIDI] = 2, [UH_R_LOW] = 3, [UH_R_RESET] = 4, [UH_R_ENABLE] = 4, [UH_R_DESC] = 4, [UH_R_ADDR] = 4, [UH_R_CFG] = 4, [UH_R_SETCFG] = 4, [UH_R_HUBFAIL] = 4, [UH_R_DEEP] = 4};
    uint32_t s, p, why = 0, n = 0;
    if (uh.on) {
        for (s = 0; s < UH_DEVS; s++) if (uh_d[s].addr && !uh_d[s].cdc && n < 4u) str_cpy(un_usb_name[n++], uh_d[s].name, sizeof un_usb_name[0]);
        why = WHY[uh_dg.root & 15u];
        if (why == 4u && uh.tries < UH_ROOT_TRIES) why = 0; /* (it is asked again) */
        for (s = 0; s < UH_HUBS; s++) for (p = 0; p < uh_dg.ports[s]; p++) if (WHY[uh_dg.res[s][p] & 15u] > why) why = WHY[uh_dg.res[s][p] & 15u];
    }
    un_usb_n = (uint8_t)n; un_usb_why = (uint8_t)why;
}
static void app_usb_host(void)                          /* asked to go off with something still sounding out there: it is let go first, half a second at most */
{
    static uint32_t since;
    if (un_host_on_) since = fm1_ms;
    uh.want = un_host_on_ || (uh.on && (fm1_ms - since < 60u || (un_gear_busy() && fm1_ms - since < 500u)));      /* (60 ms: for what has just been queued) */
    uh.msg = 0;
    una_usb();
}
static void app_usb_retried(uint32_t ms) { (void)ms; }
static void app_usb_audio_switched(void) {}
static void app_master(uint32_t k10) { una_master = k10; pn.master = (uint16_t)k10; }
static uint32_t app_uboot_buttons(void) { return 3u; }  /* OCT- and OCT+ held 5 s */
static void app_uboot_countdown(uint32_t left) { (void)left; }
static void app_uboot_screen(const char *what, uint32_t wake)
{
    (void)wake;
    lcd_fill(0, 0, 240, 240, T_BG);
    draw_text_box(0, 110, 240, &AF_M, what, T_THEME, 1);
}
static void bk_loop(void);
static float una_fade = 1.0f; static volatile uint32_t una_down, una_quiet;      /* the dip while a drone is written; how many blocks it has been all the way down, and how many the output has been silent */
static void app_service(uint32_t ms)
{
    static uint32_t was;
    const uint32_t dt = ms - was;
    was = ms;
    bk_loop();
    un_keep_loop(dt > 1000u ? 0 : (float)dt * 0.001f, una_down > 16u, (float)una_quiet * ((float)UNA_BLOCK / 44100.0f));      /* (16 blocks: what the converter still has to play) */
}
static void app_service_after(uint32_t ms) { (void)ms; }
static void app_quiet(void) { HANDS(un_hush()); }        /* (an update begins) */
static void app_redraw(void) { gfx_forget(); }

/* the screen: 120 x 120 bytes to two strips of 240 x 120, 2 x 2 each */
static void una_blit(const uint8_t *fb)
{
    const uint16_t *pal = una_ink;
    uint32_t x, y, s;
    for (s = 0; s < 2u; s++) {
        cv_begin(240, 120, 0);
        for (y = 0; y < 60u; y++) {
            const uint8_t *src = fb + (s * 60u + y) * 120u;
            uint16_t *d = cv_px + y * 480u;
            for (x = 0; x < 120u; x++) d[2u * x] = d[2u * x + 1u] = d[240u + 2u * x] = d[241u + 2u * x] = pal[src[x] & 15u];
        }
        cv_blit(0, s * 120u);
    }
}
static void una_led(uint32_t id, uint32_t v)            /* 0 off, 1 dim, 2 lit */
{
    uint32_t p, r;
    for (p = 0; p < FM1_NCOL; p++)
        for (r = 1; r < 5u; r++)
            if (FM1_KEYMAP[r][p] == (int8_t)id) {
                const uint8_t m = (uint8_t)(1u << r);
                fm1_led[p] = v == 2u ? fm1_led[p] | m : fm1_led[p] & (uint8_t)~m;
                fm1_led_dim[0][p] = v == 1u ? fm1_led_dim[0][p] | m : fm1_led_dim[0][p] & (uint8_t)~m;
            }
}
static void app_frame(uint32_t m)
{
    static uint32_t shown, keys_were, btns_were;
    uint32_t i, press, down, keys, btns, up, dt;
    const uint8_t *fb, *led;
    /* the matrix ids of B_FX .. B_UP, and of SELECT, ALGORITHM, PRESETS, KNOB 1 .. 4 (panel_link.c PN_BTN_DEF, PN_ENC_DEF) */
    static const uint8_t BTN[14] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 0, 1};
    static const uint8_t ENC[7] = {0, 1, 6, 2, 3, 4, 5};
    if (!una_ready || dev_frame()) return;              /* the screen is dark, or waking */
    press = fm1_input_edges(0); down = fm1_input_note_edges(); keys = fm1_in.notes; btns = fm1_in.buttons;
    /* what is held first, then what is pressed with it: SAVE and OCT+ before the keys and the rest. A press is the edge the platform kept; a release, one that was down and is not
     * (a tap between two frames: both) */
    if (press >> BTN[7] & 1u) HANDS(un_btn(7, 1));
    if (press >> BTN[13] & 1u) HANDS(un_btn(13, 1));
    for (i = 0; i < 27u; i++) if (down >> i & 1u) HANDS(un_key_((int)i, 1));
    up = (keys_were | down) & ~keys; keys_were = keys;
    for (i = 0; i < 27u; i++) if (up >> i & 1u) HANDS(un_key_((int)i, 0));
    for (i = 0; i < 14u; i++) if (i != 7u && i != 13u && press >> BTN[i] & 1u) HANDS(un_btn((int)i, 1));
    for (i = 0; i < 7u; i++) { const int32_t d = fm1_enc_take(ENC[i]); if (d) { const int32_t fast = dev_spin(i, d), n = un_far_((int)i) ? d * fast : d; HANDS(un_enc((int)i, n)); } }
    up = (btns_were | press) & ~btns; btns_were = btns;
    for (i = 0; i < 14u; i++) if (up >> BTN[i] & 1u) HANDS(un_btn((int)i, 0));
    dt = m - shown;
    if (dt < 33u) return;
    shown = m;
    fb = un_panel(dt > 100u ? 0.1f : (float)dt * 0.001f);
    led = un_lights();
    una_inks();
    dev_lights();
    for (i = 0; i < 27u; i++) una_led(14u + i, led[14u + i]);
    for (i = 0; i < 14u; i++) una_led(BTN[i], led[i]);
    una_blit(fb);
    dev_shown();
}

/* ---- the audio interrupt ---- */
static void app_audio_half(void) {}
static void app_audio_block(int32_t *out, uint32_t n, uint32_t t_out)
{
    const float vol = (float)una_master * (32767.0f / 1024.0f);
    static float left[2];
    float top = 0, fade = una_fade;
    const float to = un_dip_ ? 0.0f : 1.0f, by = un_dip_ ? -1.0f / 3528.0f : 1.0f / 13230.0f;      /* 80 ms down, 0.3 s up */
    uint32_t i, c;
    (void)t_out;
    if (!una_ready || n != UNA_BLOCK) { memset(out, 0, n * 8u); return; }
    un_crow_here = uh_crow != 0;
    mi_r = mi_w;                                        /* (no MIDI in yet) */
    (void)un_mix((int)n);
    for (i = 0; i < n; i++) {                           /* what the rounding leaves over goes to the next sample: turned low, it stays smooth */
        if (fade != to) { fade += by; if (by < 0 ? fade < 0 : fade > 1.0f) fade = to; }
        for (c = 0; c < 2u; c++) { const float x = un_out_[c][i], y = x * vol * fade + left[c]; if (x > top) top = x; else if (-x > top) top = -x; const int32_t q = (int32_t)y; left[c] = y - (float)q; out[2u * i + c] = q; }
    }
    una_fade = fade;
    una_down = fade > 0 ? 0 : una_down + 1u;
    una_quiet = top > 1.0e-4f ? 0 : una_quiet < 1u << 30 ? una_quiet + 1u : una_quiet;
}
static const int32_t *app_audio_stems(void) { return 0; }
static uint32_t app_audio_usb_q12(void) { return 4096u; }
static void app_audio_post(int32_t *out, uint32_t n) { (void)out; (void)n; }
static uint32_t app_audio_done(uint32_t all)
{
    const uint32_t us = all / FM1_TICKS_PER_US, half = HALF_FRAMES * 1000000u / 44100u;
    if (una_ready) un_shed_((int)(us * 100u / half));
    return us * 256u / half;
}
#include "audio.c"
#include "fm1_flash.h"
#include "storage_hw.c"
static uint8_t flash_ok;
#include "ota.c"
#include "ota_hw.c"
#define UNA_AT 0xF9000u                                  /* the sector the family shares: its last 256 bytes stay erased, the update loader reads them */
int kp_read(uint8_t *b, uint32_t n) { return flash_ok && !st_read(UNA_AT, b, n); }
int kp_write(const uint8_t *b, uint32_t n)              /* erased (the sound stops, 0.05 - 0.3 s), written, read back; twice at most */
{
    uint8_t r[128];
    uint32_t tries, i, j;
    for (tries = 0; flash_ok && tries < 2u; tries++) {
        fm1_wdt_feed();
        if (st_erase(UNA_AT) || st_prog(UNA_AT, b, n)) continue;
        for (i = 0; i < n; i += sizeof r) {
            if (st_read(UNA_AT + i, r, sizeof r)) break;
            for (j = 0; j < sizeof r && r[j] == b[i + j]; j++) {}
            if (j < sizeof r) break;
        }
        if (i >= n) return 1;
    }
    return 0;
}
/* the backup of what SAVE keeps */
#define BK_1 'U'
#define BK_2 'N'
#define BK_AT UNA_AT
#define BK_LEN 2048u
#define BK_MAGIC 0x31414E55u
#define BK_CRC 4u
#define BK_BUSY() (una_quiet < 300u)                     /* (a drone sounds: not under it) */
#define BK_ALIEN() (un_kp_state == un_KS_OTHER)
#define BK_PUT(im) kp_write(im, BK_LEN)
#define BK_LOAD() (void)un_kp_open()
_Static_assert(sizeof un_kp_im == BK_LEN, "the whole image");
#include "backup.c"
static void app_boot_storage(void)                      /* only what an interrupted update left */
{
    uint32_t f = irq_save(), jid = FL_FAR(fl_jedec_ram)();
    flash_ok = jid == 0x856014u || jid == 0xB36014u;
    irq_restore(f);
    if (flash_ok) ota_boot_cleanup();
}
static int app_flash_ok(void) { return flash_ok; }
#include "main.c"
