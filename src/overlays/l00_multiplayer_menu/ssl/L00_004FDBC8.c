/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
/* C adapted from rac3-decomp func_L39_004C1DC8 */

typedef struct {
    s32 f00;
    char *f04;
    u64 f08;
    u8 pad10[0x28 - 0x10];
} Type1;

typedef struct {
    u8 pad00[0x28];
} Type2;

typedef s32 (*CmpFn)(void *, void *);

extern s32 D_004990C4 __attribute__((section(".data")));
extern Type2 D_00498F28[];
extern Type1 *D_00466B30[];
extern s32 func_L00_004FFF30(void *, void *);
extern void libc_qsort(void *a, u32 n, u32 es, CmpFn cmp);
extern void *func_L00_0051CB60(void *key, u8 *base, s32 n, s32 size, s32 (*cmp)(void *, void *));

/* Looks up an enabled entry by its three-byte identifier. */
Type1 *func_L00_004FDBC8(const u8 *p) {
    Type1 c, *cp = &c, **cpp;
    u64 id;
    s32 i;

    if (D_004990C4) {
        D_004990C4 = 0;
        for (i = 0; i < 8; i++) {
            D_00466B30[i] = (Type1 *)&D_00498F28[i];
        }
        libc_qsort(D_00466B30, 8, 4, func_L00_004FFF30);
    }
    id = 0x02000000L | ((u64)p[0] << 16) | ((u64)p[1] << 8) | (u64)p[2];
    c.f08 = id;
    cpp = func_L00_0051CB60(&cp, (u8 *)D_00466B30, 8, 4, func_L00_004FFF30);
    if (cpp == 0 || !(*cpp)->f00) {
        return 0;
    }
    return *cpp;
}
