/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_key_store;
s32 libc_memcpy(s32, s32, s32);
s32 libc_memset(s32, s32, s32);

/* Copies 0x80 bytes from arg1 into the slot of `dme_key_store` chosen by arg0, or clears it when arg1 is 0. */
void dme_set_key(s32 arg0, s32 arg1) {
    if (arg0 == -1) {
        if (arg1 != 0) {
            libc_memcpy(dme_key_store + 0x104, arg1, 0x80);
        } else {
            libc_memset(dme_key_store + 0x104, 0, 0x80);
        }
    } else if (arg0 == 0x80000000) {
        if (arg1 != 0) {
            libc_memcpy(dme_key_store + 4, arg1, 0x80);
        } else {
            libc_memset(dme_key_store + 4, 0, 0x80);
        }
    } else {
        if (arg1 != 0) {
            libc_memcpy(dme_key_store + 0x84, arg1, 0x80);
        } else {
            libc_memset(dme_key_store + 0x84, 0, 0x80);
        }
    }
}
