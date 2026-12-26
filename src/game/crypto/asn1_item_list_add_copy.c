/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

s32 item_alloc_copy_register(s32 a0, s32 a1, s32 a2, s32 *a3);
s32 typed_entry_list_append(s32 *, s32, s32, s32, s32);
/* Adds an item to an encoder's list, first copying its bytes when length (the length) is not zero.
   Returns 0x803 when the copy fails. */
s32 asn1_item_list_add_copy(s32 *list, s32 tag, s32 descriptor, s32 payload, s32 length) {
    s32 stored;
    if (length == 0) {
        stored = payload;
    } else if (item_alloc_copy_register(*list, length, payload, &stored) != 0) {
        return 0x803;
    }
    return typed_entry_list_append(list, tag, descriptor, stored, length);
}
