/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005208E8(s32, s32, s32, s32, void *, s32);

/* Returns the byte length of the DH prime, not counting a leading zero byte, or 0 if it is not
   set. */
s32 dh_size(s32 *dh) {
    struct Item { s32 pad0; s32 pad4; s32 pad8; u8 *text; s32 count; } *item;
    struct { struct Item *item; } result;
    s32 length = 0;
    if (func_L00_005208E8(dh[1], 0x12, 1, 0, &result, 0) == 0) {
        item = result.item;
        length = item->count;
        if (length > 0 && *item->text == 0) length--;
    }
    return length;
}
