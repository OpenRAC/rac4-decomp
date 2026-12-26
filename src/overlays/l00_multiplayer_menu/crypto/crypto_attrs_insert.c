/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004E4970 (src/levels/39_multiplayer_menu/L39_004E4970.c, GPL-3.0), the same code in both games. */

extern s32 crypto_attrs_insert(s32, s32 *, s32);
typedef struct AttributeList { s32 f0; s32 count; s32 cap; s32 *items; } AttributeList;
extern s32 crypto_attrs_remove(s32, s32, s32, s32);
extern s32 crypto_attrs_reserve(AttributeList *, s32);
extern s32 *crypto_attr_new(void);
extern s32 crypto_attr_copy_with_flags(s32 *, s32 *, s32);
/* Appends a record to an attribute list. Flag 0x10 first removes the same group and id; without
   flag 8 a copy of the record is stored. Returns 0 or an error. */
s32 crypto_attrs_insert(s32 attrs, s32 *record, s32 flags) {
    AttributeList *v = (AttributeList *)attrs;
    s32 *copy;
    s32 r;
    if (flags & 0x10) {
        crypto_attrs_remove(attrs, record[0], record[1], 0);
    }
    if (v->cap <= v->count) {
        r = crypto_attrs_reserve(v, v->count + 4);
        if (r != 0) {
            return r;
        }
    }
    if ((flags & 8) == 0) {
        copy = crypto_attr_new();
        if (copy == 0) {
            return 1;
        }
        r = crypto_attr_copy_with_flags(copy, record, flags);
        if (r != 0) {
            return r;
        }
        record = copy;
    }
    v->items[v->count++] = (s32)record;
    return 0;
}
