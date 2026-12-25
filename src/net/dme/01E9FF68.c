/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    u32 f0[8];
    s32 f20;
    s32 f24;
};

/* Reads the bit for a client slot from a 256-bit mask with a slot range. Returns 0, or 0x17 for
   a null mask or a slot out of range. */
s32 func_01E9FF68(Type1 *mask, s32 client, s32 *out) {
    u32 i;

    if (mask == NULL) {
        return 0x17;
    }
    if (client < mask->f20 || client >= mask->f24) {
        return 0x17;
    }
    i = client - mask->f20;
    *out = (mask->f0[i >> 5] & (1 << (i & 0x1F))) != 0;
    return 0;
}
