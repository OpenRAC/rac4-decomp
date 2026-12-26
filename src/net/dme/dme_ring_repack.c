/* cflags: @ee296 -Os -G0 -fno-gcse */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 dme_ring_used_bytes(void *object, s32 *out);
extern s32 dme_ring_read_span(void *arg0, s32 *arg1);

/* Copies arg2 bytes from the buffer at arg1 into arg0, splitting the copy when it wraps. */
s32 dme_ring_peek(u8 *arg0, void *arg1, u32 arg2) {
    s32 var_v0;
    u32 sp0;
    u32 sp4;

    var_v0 = 2;
    sp0 = 0;
    sp4 = 0;
    if (arg0 != 0 && arg1 != 0 && arg2 != 0) {
        var_v0 = dme_ring_used_bytes(arg1, (s32 *)&sp0);
        if (var_v0 == 0) {
            if (sp0 >= arg2) {
                var_v0 = dme_ring_read_span(arg1, (s32 *)&sp4);
                if (var_v0 == 0) {
                    if (sp4 >= arg2) {
                        libc_memcpy(arg0, (u8 *)(*(s32 *)((u8 *)arg1 + 0x10) + *(s32 *)arg1), arg2);
                    } else {
                        libc_memcpy(arg0, (u8 *)(*(s32 *)((u8 *)arg1 + 0x10) + *(s32 *)arg1), sp4);
                        libc_memcpy(arg0 + sp4, (u8 *)(*(s32 *)((u8 *)arg1 + 0x10)), arg2 - sp4);
                    }
                    var_v0 = 0;
                }
                return var_v0;
            }
            return 0xC8;
        }
    }
    return var_v0;
}

extern s32 dme_ring_reset(void *);
extern s32 dme_ring_append(void *, void *, u32);

/* Resets the cursors of an empty ring; when compact is 1, moves the unread bytes to the start
   through scratch. Returns 0, 2 for bad input or the failing step's error. */
s32 dme_ring_repack(u32 *ring, s32 compact, u8 *scratch) {
    s32 result;
    u32 used;

    result = 2;
    used = 0;
    if (ring != 0) {
        if (compact != 0 && scratch == 0) {
            return result;
        }
        if (ring[0] != 0) {
            result = dme_ring_used_bytes(ring, (s32 *)&used);
            if (result != 0) {
                return result;
            }
            if (used == 0) {
                ring[0] = 0;
                ring[1] = 0;
            } else if (compact == 1) {
                result = dme_ring_peek(scratch, ring, used);
                if (result != 0) {
                    return result;
                }
                result = dme_ring_reset(ring);
                if (result != 0) {
                    return result;
                }
                result = dme_ring_append(ring, scratch, used);
                if (result != 0) {
                    return result;
                }
            }
        }
        return 0;
    }
    return result;
}
