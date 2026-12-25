/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_004FAD28(void *);
extern void *crypto_malloc();
extern void *evp_md_ctx_new(void);
extern void func_L00_0051A7B8(void *);
extern s32 crypto_random_add(void *arg0, void *arg1, s32 arg2);
extern s64 ssl_read_clock(void);
extern s32 crypto_random_default_generator[];

/* Random generator callback: 1 creates the state by copying the default one, 2 releases it, 3
   returns its reseed count, 16 reseeds it from the clock. */
s32 crypto_random_control(s32 *generator, s32 command, void *arg) {
    u8 *state;
    s64 clock;

    switch (command) {
    case 1:
        if (generator == 0) {
            generator = crypto_random_default_generator;
        }
        state = crypto_malloc(0x38);
        if (state == 0) {
            return 1;
        }
        {
            u8 *o = (u8 *)generator[3];
            *(s32 *)(state + 0x18) = *(s32 *)(o + 0x18);
            *(s64 *)(state + 0) = *(s64 *)(o + 0);
            *(s64 *)(state + 8) = *(s64 *)(o + 8);
            *(s64 *)(state + 0x10) = *(s64 *)(o + 0x10);
            *(s64 *)(state + 0x28) = *(s64 *)(o + 0x28);
            *(s32 *)(state + 0x1C) = 0;
            *(s32 *)(state + 0x20) = *(s32 *)(o + 0x20);
            *(void **)(state + 0x24) = evp_md_ctx_new();
            *(s32 *)(state + 0x30) = command;
            *(void **)((u8 *)arg + 0xC) = state;
        }
        return 0;
    case 2:
        if (generator == 0) {
            generator = crypto_random_default_generator;
        }
        state = (u8 *)generator[3];
        if (state != 0) {
            if (*(void **)(state + 0x24) != 0) {
                func_L00_0051A7B8(*(void **)(state + 0x24));
                *(s32 *)(state + 0x24) = 0;
            }
            if (*(s32 *)(state + 0x30) & 1) {
                func_004FAD28((void *)generator[3]);
            }
        }
        return 0;
    case 3:
        state = (u8 *)generator[3];
        if (arg != 0) {
            *(s64 *)arg = *(s64 *)(state + 0x28);
            return 0;
        }
        return 0;
    case 16:
        state = (u8 *)generator[3];
        clock = ssl_read_clock();
        crypto_random_add(generator, &clock, 8);
        *(s64 *)(state + 0x28) = *(s64 *)(state + 0x28) + 1;
        return 0;
    default:
        return 0;
    }
}
