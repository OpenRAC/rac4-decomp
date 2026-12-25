/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    char _p4[0x4];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
};

void libc_memset(void *, s32, s32);

/* Fills a voice configuration with mono 16-bit input and output at 8 kHz. Returns 0, or 0x17 for
   null. */
s32 dme_default_voice_config(Type1 *config) {
    if (config == NULL) {
        return 0x17;
    }
    libc_memset(config, 0, 0x70);
    config->f8 = 1;
    config->fC = 1;
    config->f10 = 0x9C4;
    config->f1C = 0;
    config->f14 = 0x2000;
    config->f20 = 1;
    config->f24 = 0x10;
    config->f28 = 0x1F40;
    config->f2C = 1;
    config->f18 = 0x2000;
    config->f30 = 0x10;
    config->f34 = 0x1F40;
    config->f0 = 1;
    return 0;
}
