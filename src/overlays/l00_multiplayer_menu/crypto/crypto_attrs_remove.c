/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void crypto_attr_free(u8 *arg0);
extern s32 crypto_attrs_find(s32, s32, s32, s32, void *, s32);

/* Finds the entry with the given group and id, frees it and closes the gap in the list. Returns
   the lookup error if it is missing. */
s32 crypto_attrs_remove(s32 *attrs, s32 group, s32 id) {
    s32 position;
    s32 entry;
    s32 i;
    s32 n;

    position = 0;
    i = crypto_attrs_find((s32)attrs, group, id, (s32)&position, &entry, 0);
    if (i != 0) {
        return i;
    }
    crypto_attr_free((u8 *)entry);
    n = attrs[1] - 1;
    for (i = position - 1; i < n; i++) {
        ((s32 *)attrs[3])[i] = ((s32 *)attrs[3])[i + 1];
    }
    attrs[1]--;
    return 0;
}
