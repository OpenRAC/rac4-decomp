/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Type1 {
    s32 f0;
    u8 pad4[0x18];
    s32 f1C;
} Type1;

s32 libc_memset(void *, s32, s32);

/* Clears the join options and sets version 1 and type 2. Returns 0, or 0x17 for null. */
s32 dme_default_join_options(Type1 *options)
{
    if (options == NULL) {
        return 0x17;
    }
    libc_memset(options, 0, 0x48);
    options->f1C = 2;
    options->f0 = 1;
    return 0;
}
