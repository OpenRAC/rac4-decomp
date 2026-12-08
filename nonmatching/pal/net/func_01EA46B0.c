/* cflags: @ee296 -O2 -G0 -fno-schedule-insns */
/*
 * PAL near match. BYTES 51/160 (26 words differ).
 *
 * Saved-register assignment differs, as do the two paths that compute the table address.
 * The mapped allocator wrapper has a historical eight-word declaration. The PAL wrapper itself supplies a fixed size and consumes no input argument.
 * 3/3 checked references match at their offsets; 0 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EA46B0 nonmatching/pal/net/func_01EA46B0.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[0x46C];
    u32 index;
} NetObject;

extern NetObject *D_001AF998[4];
extern s32 func_01EA4668();

/* Returns or allocates one of four indexed objects. */
s32 func_01EA46B0(u32 index, NetObject **out)
{
    s32 result = 0x17;
    NetObject **slot; u32 byte_offset;
    NetObject *object;

    if (out != NULL) {
        *out = NULL;
        if (index < 4) {
            byte_offset = index << 2; slot = (NetObject **)((u8 *)D_001AF998 + byte_offset);
            if (*slot == NULL) {
                object = (NetObject *)func_01EA4668();
                result = 0x16;
                *slot = object;
                if (object == NULL) {
                    return result;
                }
                object->index = index;
            }
            result = 0;
            *out = *(NetObject **)((u8 *)D_001AF998 + byte_offset);
        }
    }
    return result;
}
