/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef union {
    struct {
        unsigned int f0 : 8;
        unsigned int f8 : 8;
        unsigned int f10 : 8;
        unsigned int f18 : 8;
    } fields;
    u32 word;
} Type1;

extern s32 dnas_get_driver_clock(u8 *output);
extern void dnas_random_seed(u32 seed);
extern s32 dnas_get_driver_clock(u8 *output);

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

/* Seeds the random generator with four of the eight bytes that `dnas_get_driver_clock` reads (probably the
   clock). Returns 0. */
s32 dnas_seed_from_clock(void)
{
    u8 clock_bytes[8];

    dnas_get_driver_clock(clock_bytes);
    dnas_random_seed(record_seed(clock_bytes));
    return 0;
}
