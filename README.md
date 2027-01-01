<img src="web/img/logo.svg" width="96" height="96" alt="">

# Unari

A drone you play by tuning it, for the M-VAVE FM-1. **[Its page](https://rastapopolix.github.io/unari/), [play it in the browser](https://rastapopolix.github.io/unari/try/), [the manual](https://rastapopolix.github.io/unari/manual/).**

*Unari* (うなり) is Japanese for the beating of two notes that are nearly in tune, and for a hum, a groan, a drone.

**An early test build for the FM-1**, and a browser version of the same code. [Install it](https://rastapopolix.github.io/unari/install/) from Chrome or Edge. The drones you save stay on the FM-1. Its identity is `FM-1_627`, USB 12.01, SysEx `F0 7D 'U' 'N'`: no other firmware has them.

- **Six strings**, each tuned to SA by a pure ratio. BEAT pulls one out of tune, in beats a second. Turn it until the beating stops, or press LOCK.
- **The screen is the tuning.** A string is a chain of petals: it turns while it beats and stands still when it is locked. Alone, it shows the lace of its overtones.
- **Eighteen sounds**, all one bank of 32 harmonics, so any can turn into any other: tanpura, reed (a harmonium or shruti box), bow, voice, sine, bowl, metal, and sketches of a sitar, sarod, veena, santoor, sarangi, bansuri and shehnai; a deep Tibetan chant and long horns, a voice for shomyo and a sho. The voices, the horns and the sho breathe (BREATH, on ENV).
- **Scales** in pure ratios: the ten thaats, fourteen ragas more, and four from Japan. One sets the white keys, RATIO, AUTO and the tanpura's first string. For a raga that is its notes; the way it moves is the player's.
- **Play over the drone**: MODE on PLAY, a sound for the keys, and MEEND, the slide from one held key to the next.
- **Twenty-two drones in five kinds**: India, ambient, industrial, Tibet, Japan. SAVE held and SELECT goes from one to the next. GRIND puts all the strings through one drive: in tune it is thick and calm, out of tune it growls at the beat.
- **A landscape** (GLO), after Tessera's: a figure under a tree by still water. The strings lie on the water, run in waves as they beat, ripple when plucked and go flat in tune. When all are pure the morning star opens; by day the mist lifts and the sun fills.
- **Other gear follows its tuning**: MIDI out with a channel and a pitch bend for each string, and through a monome crow, Just Friends and crow's own outputs: a string's pitch, its beat as a slow wave, its plucks.
- No sequencer, no loops, no steps. PLAY only plucks the strings that are plucked.

OCT+ held explains anything you touch.

## Building

`make` (clang and lld) builds the instrument as WebAssembly, the browser version `docs/try/index.html` (one file) and the site's pages from `web/pages/`. `tools/site_art.py` draws the icons, `tools/about_qr.py` ABOUT's code. `make test` runs its tests (Node). `src/` is portable C, written for the FM-1: no libm, no malloc.

`app/` is the FM-1's: Tessera's platform (a checkout of it in `tessera/`, the commit is in `.github/workflows/build.yml`) and thin hooks. `python3 tessera/tools/build.py --app .` makes the package; GitHub does it on every push. `tests/app_host.py` boots the whole firmware on a PC. Run `tools/names.py` after adding a name to `src/`. The odd strings and the reverb run on the FM-1's second core. If a drone asks too much, its highest harmonics fade out until there is time again; ABOUT shows the load, the harmonics and the cores.

## Credits

By Theo Dainis, made with Claude. GPL-3.0-only. The echo, reverb, chorus and tape are [Reel](https://github.com/Rastapopolix/reel)'s, and so is the screen's frame; the typeface, the
maths and the palettes are [Tessera](https://github.com/Rastapopolix/tessera)'s, which grew from [Melodee](https://github.com/keremimo/melodee) by keremimo and Felucca by Leo Kuroshita (Hügelton Instruments).

Ideas, no code: the norns scripts dronecaster, sines and eggs, SOMA's Lyra-8, the Dream House of La Monte Young and Marian Zazeela, and Jung Hee Choi's Tonecycle. The jivari's falling band of overtones is described by
van Walstijn, Bridges and Mehes (DAFx-16). M-VAVE and FM-1 are trademarks of their owners, who have no part in this.
