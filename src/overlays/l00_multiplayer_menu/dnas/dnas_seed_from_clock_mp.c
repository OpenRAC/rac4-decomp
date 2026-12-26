/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

/* US donor: src/overlays/l00_multiplayer_menu/dnas/dnas_seed_from_clock_menu.c (685e3d9f). */
typedef union {
    struct {
        u32 f0 : 8;
        u32 f8 : 8;
        u32 f10 : 8;
        u32 f18 : 8;
    } fields;
    u32 word;
} SeedWord;

extern s32 dnas_get_driver_clock(u8 *output);
extern void dnas_random_seed_mp(u32 seed);

/* Seeds the random generator from four bytes of the record `dnas_get_driver_clock` fills (probably the
   clock). Returns 0. */
s32 dnas_seed_from_clock_mp(void) {
    u8 clock[8];
    SeedWord seed;
    dnas_get_driver_clock(clock);
    seed.fields.f0 = clock[5];
    seed.fields.f8 = clock[3];
    seed.fields.f10 = clock[2];
    seed.fields.f18 = clock[1];
    dnas_random_seed_mp(seed.word);
    return 0;
}
