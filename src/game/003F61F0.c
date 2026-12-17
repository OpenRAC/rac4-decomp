/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef union {
    struct {
        unsigned int f0 : 8;
        unsigned int f8 : 8;
        unsigned int f10 : 8;
        unsigned int f18 : 8;
    } fields;
    u32 word;
} Type1;

extern s32 func_003F5440(u8 *output);
extern void func_003F6170(u32 seed);
extern s32 func_003F5440(u8 *output);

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

s32 func_003F61F0(void)
{
    u8 output[8];

    func_003F5440(output);
    func_003F6170(record_seed(output));
    return 0;
}
