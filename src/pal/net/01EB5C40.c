/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00161BC8. */
#include "common.h"

typedef struct {
    u32 seconds;
    u32 microseconds;
} DmeTime;

extern s32 D_00169588;
extern s32 D_001B26C0__pal[];
extern u8 D_001B2740[];
extern u8 D_001B2780[];
extern s32 func_01E9BDE0(void *, s32 *, void *, s32);
extern s32 func_01E9BE70(void *, void *, s32, s32, void *, u32);
extern s32 func_01EAB270(DmeTime *);
extern s32 func_01EAB2A0(DmeTime *, u32 *);
extern s32 func_01EAB360(u32);

s32 func_01EB5C40__pal(void) {
    DmeTime timer;
    s32 flags;
    u32 elapsed;
    s32 count;
    s32 i;
    s32 found;
    s32 id;
    s32 ret;

    found = 0;
    elapsed = 0;
    count = func_01E9BDE0(D_001B2740, (s32 *)D_001B2780, D_001B26C0__pal, 0x20);
    ret = 50000;
    if (count > 0) {
        func_01EAB270(&timer);
    retry:
        for (i = 0; i < count; i++) {
            id = D_001B26C0__pal[i];
            if (func_01E9BE70(D_001B2740, D_001B2780, id, 8, &flags, 4) != 0) {
                return 50000;
            }
            if ((flags & 3) == 3) {
                found = 1;
                D_00169588 = id;
                break;
            }
        }
        if (!found) {
            func_01EAB2A0(&timer, &elapsed);
            if (elapsed > 0x17318) {
                return 50000;
            }
            func_01EAB360(2);
            goto retry;
        }
        ret = 0;
    }
    return ret;
}
