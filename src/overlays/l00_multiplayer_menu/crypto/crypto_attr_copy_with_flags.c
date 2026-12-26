/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 crypto_attr_set(void *, s32, s32, s32, s32, s32); /* extern */

/* Copies an attribute record into another, keeping it flagged as borrowed (2) if the source or
   the caller asks for it. */
s32 crypto_attr_copy_with_flags(void *dest, void *source, s32 flags) {
    s32 result;
    s32 copy_flags;

    if (((*(s32 *)((u8 *)(source) + 0x14)) & 2) || (copy_flags = 0, ((flags & 2) != 0))) {
        copy_flags = 2;
    }
    result = crypto_attr_set(dest, (*(s32 *)((u8 *)(source) + 0)), (*(s32 *)((u8 *)(source) + 4)), (*(s32 *)((u8 *)(source) + 0xC)), (*(s32 *)((u8 *)(source) + 0x10)), copy_flags);
    (*(s32 *)((u8 *)(dest) + 8)) = (s32) (*(s32 *)((u8 *)(source) + 8));
    return result;
}
