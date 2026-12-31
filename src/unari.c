/* Unari: a drone you play by tuning it, for the M-VAVE FM-1. Portable C11 as Tessera's family wants it: no libm, no malloc, no double, no 64-bit
 * division. GPL-3.0-only.
 *
 * Six strings, A to F, each tuned to SA by a ratio. BEAT is how far a string is from pure, in beats a second: at 0 it is locked. Every sound is one
 * bank of 32 harmonics (strings.c), so any sound can turn into any other. The echo, reverb, chorus and tape are Reel's (delay.c, space.c), and the
 * screen is drawn as Reel's is (screen.c). One unit: this file takes in the rest. */
#include <stdint.h>
typedef uint8_t u8; typedef int16_t i16; typedef uint32_t u32;
#ifdef __wasm__
#define SW_DEVICE                                            /* (dsp.h: the maths inlined, no string.h) */
void *memcpy(void *d, const void *s, unsigned n) { u8 *a = d; const u8 *b = s; while (n--) *a++ = *b++; return d; }
void *memset(void *d, int c, unsigned n) { u8 *a = d; while (n--) *a++ = (u8)c; return d; }
#endif
#ifndef UN_DEVICE                                            /* the FM-1's app (app/app.c) has its own of these */
#define EXPORT(n) __attribute__((export_name(#n)))
#define UN_BUILD "BROWSER"
#define UN_MIXN 2048                                         /* the longest mix() */
#define UN_SUBMIT(f) 0                                       /* the second core: takes f, or 0; and waits for it, 0 if it never came */
#define UN_JOIN() 1
#endif
/* its own, no other FM-1 firmware's: what it calls itself to an installer, its USB bcdDevice, and the two letters after F0 7D */
#define UN_ID "FM-1_627"
#define UN_USB_BCD 0x0C01
#define UN_SYSEX "UN"
/* what it keeps on the FM-1 (keep.c, save.c) */
#define KP_LEN 2048u
#define KP_MAGIC 0x31414E55u                                  /* "UNA1" */
#define KP_POOL SW_POOL
#define kp_say(s) say(s)
static void say(const char *s);
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wsign-compare"
#pragma clang diagnostic ignored "-Wunused-function"
#include "delay.c"
#include "space.c"
#pragma clang diagnostic pop
static int lim(int v, int a, int b) { return v < a ? a : v > b ? b : v; }
static int iabs(int v) { return v < 0 ? -v : v; }
#include "params.c"
#include "strings.c"
#include "look.c"
#include "screen.c"
#include "help.c"
#include "jf.c"
#include "gear.c"
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-function"
#include "keep.c"
#pragma clang diagnostic pop
#include "panel.c"
#include "save.c"
#ifndef UN_DEVICE
int kp_read(uint8_t *b, uint32_t n) { (void)b; (void)n; return 0; }      /* (the browser keeps the drones its own way) */
int kp_write(const uint8_t *b, uint32_t n) { (void)b; (void)n; return 0; }
#endif
