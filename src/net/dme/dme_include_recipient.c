/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct DmeRecipientMask DmeRecipientMask;
struct DmeRecipientMask {
    u32 bits[8];
    s32 first_client;
    s32 end_client;
};

/* Sets the bit for a client slot in the recipient mask. Returns 0, or 0x17 for a null mask or a
   slot out of range. */
s32 dme_include_recipient(DmeRecipientMask *mask, s32 client) {
    u32 i;

    if (mask == NULL) {
        return 0x17;
    }
    if (client < mask->first_client || client >= mask->end_client) {
        return 0x17;
    }
    i = client - mask->first_client;
    mask->bits[i >> 5] |= 1 << (i & 0x1F);
    return 0;
}
