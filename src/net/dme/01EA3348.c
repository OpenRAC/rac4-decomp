/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    char _p4[0x28];
    s32 f2C;
    char _p30[0x78];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
};

s32 libc_memset(void *, s32, s32);
s32 dme_default_voice_config(void *);

/* Clears the 0xC0-byte host options and fills the defaults: capacity 8, both buffer sizes
   0x2000, default voice settings and version 1. Returns 0x17 for a null pointer. */
s32 func_01EA3348(Type1 *options) {
    if (options == NULL) {
        return 0x17;
    }
    libc_memset(options, 0, 0xC0);
    options->f2C = 8;
    options->fA8 = 0;
    options->fAC = 0;
    options->fB4 = 1;
    options->fB0 = 0;
    options->fB8 = 0x2000;
    options->fBC = 0x2000;
    dme_default_voice_config((u8 *)options + 0x30);
    options->f0 = 1;
    return 0;
}
