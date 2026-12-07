/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u32 lo;
    u32 hi;
} Pair;

extern s32 D_001994A8[];
extern s32 func_01ED8950(void *, Pair *);

/* For each of the arg1 entries whose bit is set in mask, fetches its pair through the handler table and adds it with func_01ED8950; -0x15 on bad arguments. */
s32 func_01ED8AB0(s32 *arg0, s32 arg1, u32 mask, s32 arg3) {
    s32 *tbl;
    u32 n;
    u16 i;
    s32 (*bitOf)(s32, s32);
    Pair p;

    tbl = D_001994A8;
    n = ((u32 (*)(s32))tbl[7])(arg1);
    if (arg0 == NULL) {
        return -0x15;
    }
    if (arg1 == 0) {
        return -0x15;
    }
    if (arg3 == 0) {
        return -0x15;
    }
    if (arg0[1] != ((s32 (*)(s32))tbl[13])(arg1)) {
        return -0x15;
    }
    i = 0;
    if (n != 0) {
        bitOf = (s32 (*)(s32, s32))tbl[5];
        do {
            if (mask & (1 << bitOf(arg1, i))) {
                p = ((Pair (*)(s32, s32, s32))tbl[2])(arg1, i, arg3);
                func_01ED8950(arg0, &p);
            }
            i++;
        } while (i < n);
    }
    return 0;
}
