/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004E4578 (src/levels/39_multiplayer_menu/L39_004E3B68.c, GPL-3.0), the same code in both games. */

extern void *crypto_malloc(s32);
extern void crypto_free(void *);
extern void libc_memcpy(void *, void *, s32);
typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    void *fC;
    s32 f10;
    s32 f14;
} Type1;
/* Sets an attribute's group, id, data and length. With flag 2 the data is copied and owned by
   the record, otherwise only the pointer is kept; any previously owned data is freed. Returns 1
   on allocation failure. */
s32 crypto_attr_set(Type1 *attr, s32 group, s32 id, void *data, s32 length, s32 flags) {
    void *copy;
    if ((flags & 2) && data != 0 && length != 0) {
        copy = crypto_malloc(length);
        if (copy == 0) {
            return 1;
        }
        libc_memcpy(copy, data, length);
        if (attr->fC != 0 && (attr->f14 & 2)) {
            crypto_free(attr->fC);
        }
        attr->fC = copy;
        attr->f14 |= 2;
    } else {
        if (attr->fC != 0 && (attr->f14 & 2)) {
            crypto_free(attr->fC);
        }
        attr->fC = data;
        attr->f14 &= ~2;
    }
    attr->f0 = group;
    attr->f4 = id;
    attr->f10 = length;
    attr->f8 = 0;
    return 0;
}
