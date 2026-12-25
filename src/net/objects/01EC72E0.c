/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_heap_calloc(s32 *arg0, s64 arg1);
extern s32 dme_heap_free(s32 *);
extern s32 D_0016954C[];
extern u32 D_00169550[];

/* Stores arg0 in D_00169550 once `dme_heap_calloc` accepts it, after clearing the slot at D_0016954C through `dme_heap_free`. */
s32 func_01EC72E0(u32 arg0) {
    s32 r;

    if (arg0 == 0) {
        return 2;
    }
    if (D_00169550[0] < arg0) {
        if (D_0016954C[0] != 0) {
            dme_heap_free(D_0016954C);
        }
        r = dme_heap_calloc(D_0016954C, arg0);
        if (r != 0) {
            return r;
        }
        D_00169550[0] = arg0;
    }
    return 0;
}
