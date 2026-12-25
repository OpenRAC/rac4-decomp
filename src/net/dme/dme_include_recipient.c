/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    u32 f0[8];
    s32 f20;
    s32 f24;
};

/* Sets the bit for a client slot in the recipient mask. Returns 0, or 0x17 for a null mask or a
   slot out of range. */
s32 dme_include_recipient(Type1 *mask, s32 client) {
    u32 i;

    if (mask == NULL) {
        return 0x17;
    }
    if (client < mask->f20 || client >= mask->f24) {
        return 0x17;
    }
    i = client - mask->f20;
    mask->f0[i >> 5] |= 1 << (i & 0x1F);
    return 0;
}
