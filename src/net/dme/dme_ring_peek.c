/* cflags: @ee296 -Os -G0 -fno-gcse */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 dme_ring_used_bytes(void *object, s32 *out);
extern s32 dme_ring_read_span(void *arg0, s32 *arg1);

/* Copies length bytes from the ring into arg0 without consuming them, in two parts when they wrap.
   Returns 0, 2 for bad input or 0xC8 when fewer bytes are stored. */
s32 dme_ring_peek(u8 *destination, void *ring, u32 length) {
    s32 result;
    u32 used;
    u32 span;

    result = 2;
    used = 0;
    span = 0;
    if (destination != 0 && ring != 0 && length != 0) {
        result = dme_ring_used_bytes(ring, (s32 *)&used);
        if (result == 0) {
            if (used >= length) {
                result = dme_ring_read_span(ring, (s32 *)&span);
                if (result == 0) {
                    if (span >= length) {
                        libc_memcpy(destination, (u8 *)(*(s32 *)((u8 *)ring + 0x10) + *(s32 *)ring), length);
                    } else {
                        libc_memcpy(destination, (u8 *)(*(s32 *)((u8 *)ring + 0x10) + *(s32 *)ring), span);
                        libc_memcpy(destination + span, (u8 *)(*(s32 *)((u8 *)ring + 0x10)), length - span);
                    }
                    result = 0;
                }
                return result;
            }
            return 0xC8;
        }
    }
    return result;
}
