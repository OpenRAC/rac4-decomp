/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Type1;

s32 libc_memset(void *, s32, s32);

/* Fills the configuration with the default limits (0x10, 0x40, 0x1000, 0x10, 0x800). Returns
   0x17 for NULL. */
s32 func_01EC9288(Type1 *config)
{
    if (config == NULL) {
        return 0x17;
    }
    libc_memset(config, 0, 0x14);
    config->f0 = 0x10;
    config->f4 = 0x40;
    config->f8 = 0x1000;
    config->fC = 0x10;
    config->f10 = 0x800;
    return 0;
}
