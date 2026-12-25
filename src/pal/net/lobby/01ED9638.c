/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"

extern s32 func_01ED92C8(void);
extern s32 (*D_0019955C)(s32);
extern u8 D_001B0000[];
extern u8 D_001B79B0[];
extern s32 func_01ED94F0(u8 *, s32);
extern void libc_memset(u8 *, s32, s32);

/* Claims a free slot, checks the arguments and the schema id for the kind (0 or 1), fills the
   slot and announces it with func_01ED94F0. Returns 0, -21 for bad arguments or -23 when all 32
   slots are used. */
s32 func_01ED9638__pal(u8 *out_slot, s32 out_id, s32 kind, s32 arg3, s32 arg4, s32 schema, s32 mode, s32 callback, s32 *user_data) {
    s32 index;
    u8 *slot;
    s32 flags;
    s32 result;

    index = func_01ED92C8();
    if (!callback)
        return -21;
    if (!out_slot)
        return -21;
    if (!schema)
        return -21;
    if (arg4)
        return -21;
    if ((u32)mode >= 5)
        return -21;
    if ((u32)kind >= 2)
        return -21;
    if ((u32)index >= 32)
        return -23;
    if (D_0019955C(schema) != *(s32 *)(D_001B0000 + (kind << 2) + 0x7990))
        return -21;
    slot = D_001B79B0 + (((index << 1) + index) << 4);
    flags = *(s32 *)(slot + 0x24);
    *(s32 *)(slot + 0xC) = index;
    *(s32 *)(slot + 0x18) = callback;
    *(s32 * *)(slot + 0x1C) = user_data;
    *(s32 *)(slot + 0x20) = schema;
    *(s32 *)(slot + 0x24) = (flags & -16) | (mode & 15);
    *(s32 *)slot = kind;
    *(s32 *)(slot + 0x10) = arg3;
    *(s32 *)(slot + 0x14) = 0;
    *(s32 *)(slot + 0x28) = 0;
    result = func_01ED94F0(slot, out_id);
    if (result != 0) {
        libc_memset(slot, 0, 48);
        return result;
    }
    *(u8 **)out_slot = slot;
    *(s32 *)(slot + 4) = 1;
    return 0;
}
