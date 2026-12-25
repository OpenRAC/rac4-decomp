/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 dme_key_empty(s32);
extern s32 dme_key_store;

/* Copies the 64-byte key selected by index (0x80000000 and -1 pick two special slots) to out.
   Returns 0, or -3 and a cleared buffer when the slot is empty. */
s32 dme_get_key(s32 index, u8 *out) {
    s32 status;
    s32 result;

    if (index == 0x80000000) {
        status = (dme_key_empty(dme_key_store + 4) != 0) ? -3 : 0;
        if (out != NULL) {
            libc_memcpy(out, dme_key_store + 4, 0x40);
            goto block_8;
        }
        goto block_11;
    }
    if (index == -1) {
        status = (dme_key_empty(dme_key_store + 0x104) != 0) ? -3 : 0;
        if (out != NULL) {
            libc_memcpy(out, dme_key_store + 0x104, 0x40);
            goto block_8;
        }
        goto block_11;
    }
    status = (dme_key_empty(dme_key_store + 0x84) != 0) ? -3 : 0;
    if (out != NULL) {
        libc_memcpy(out, dme_key_store + 0x84, 0x40);
block_8:
        result = status;
        if ((out != NULL) && (status != 0)) {
            libc_memset(out, 0, 0x40);
            goto block_11;
        }
    } else {
block_11:
        result = status;
    }
    return result;
}
