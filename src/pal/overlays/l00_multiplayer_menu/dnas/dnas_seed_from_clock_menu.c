/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef union {
    struct {
        unsigned int f0 : 8;
        unsigned int f8 : 8;
        unsigned int f10 : 8;
        unsigned int f18 : 8;
    } fields;
    u32 word;
} Type1;

extern s32 dnas_get_clock(u8 *output);
extern void dnas_set_random_seed(u32 seed);
extern s32 dnas_get_driver_clock(u8 *output);
extern void dnas_random_seed_mp(u32 seed);

/* Pack the four seed bytes returned by the record routines. */
static inline u32 record_seed(const u8 *output)
{
    Type1 seed;

    seed.fields.f0 = output[5];
    seed.fields.f8 = output[3];
    seed.fields.f10 = output[2];
    seed.fields.f18 = output[1];
    return seed.word;
}

/* Reads the clock and seeds the random generator from four of its bytes. Returns 0. */
s32 dnas_seed_from_clock_menu(void)
{
    u8 clock[8];

    dnas_get_clock(clock);
    dnas_set_random_seed(record_seed(clock));
    return 0;
}

/* Seeds the random generator from four bytes of the record `dnas_get_driver_clock` fills (probably the
   clock). Returns 0. */
s32 dnas_seed_from_clock_mp(void)
{
    u8 output[8];

    dnas_get_driver_clock(output);
    dnas_random_seed_mp(record_seed(output));
    return 0;
}
