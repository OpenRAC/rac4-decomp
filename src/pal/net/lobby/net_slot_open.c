/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern s32 net_slot_find_free(void);
extern s32 (*net_schema_view_id_getter)(s32);
extern u8 D_001B0000[];
extern u8 net_slot_table[];
extern s32 net_slot_send_open(u8 *, s32);
extern void libc_memset(u8 *, s32, s32);

/* Claims a free slot, checks the arguments and the schema id for the kind (0 or 1), fills the
   slot and announces it with `net_slot_send_open`. Returns 0, -21 for bad arguments or -23 when all 32
   slots are used. */
s32 net_slot_open(u8 *out_slot, s32 out_id, s32 kind, s32 arg3, s32 arg4, s32 schema, s32 mode, s32 callback, s32 *user_data) {
    s32 index;
    u8 *slot;
    s32 flags;
    s32 result;

    index = net_slot_find_free();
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
    if (net_schema_view_id_getter(schema) != *(s32 *)(D_001B0000 + (kind << 2) + 0x7990))
        return -21;
    slot = net_slot_table + (((index << 1) + index) << 4);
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
    result = net_slot_send_open(slot, out_id);
    if (result != 0) {
        libc_memset(slot, 0, 48);
        return result;
    }
    *(u8 **)out_slot = slot;
    *(s32 *)(slot + 4) = 1;
    return 0;
}
