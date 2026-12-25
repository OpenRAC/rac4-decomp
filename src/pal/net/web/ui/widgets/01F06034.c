/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

typedef struct Type1 {
    u8 pad0[0xC0];
    void *fC0[100];
    s32 f250;
    s32 f254;
    s32 f258;
} Type1;

extern void assert_fail(char *arg0, s32 arg1);
extern char D_0019E280[];


/* Removes the item at the index by shifting the later ones down. Returns 0 when there is no such
   item. */
s32 func_01F06034__pal(Type1 *list, s32 index) {
    s32 i;
    s32 valid;
    s32 n;
    s32 m;
    void **p;

    if (list->f250 >= 0x65) {
        assert_fail(D_0019E280, 0x273);
    }
    n = list->f258;
    valid = index < n;
    if (!valid) {
        return 0;
    }
    valid = (s32)list->fC0[index];
    if (!valid) {
        return 0;
    }
    i = index;
    if (i < n - 1) {
        p = (void **)(i * 4 + (u32)list + 0xC0);
    loop:
        p[0] = p[1];
        i++;
        p++;
        if (i < n - 1) {
            goto loop;
        }
    }
    m = list->f258;
    list->f258 = m - 1;
    list->fC0[m] = NULL;
    return 1;
}
