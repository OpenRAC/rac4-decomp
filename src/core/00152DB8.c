/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    void *x0;
    s32 x4;
} Type2;

extern s32 func_0012A918(Type2 *p);
extern s32 D_0016F8E4[];
extern Type2 D_1B9300;
extern s32 D_001B94B8;

/* Polls request completion: mode 0 waits until it is done, otherwise checks once; on completion stores the result word in *out when out is given. */
s32 func_00152DB8(s32 mode, s32 *out) {
    s32 r;

    if (D_0016F8E4[0] == -1) {
        return 0x8000000A;
    }
    if (mode == 0) {
        while (func_0012A918(&D_1B9300) != 0) {
        }
        if (out != 0) {
            *out = D_001B94B8;
        }
        return 0;
    }
    r = func_0012A918(&D_1B9300);
    if (r == 0) {
        if (out != 0) {
            *out = D_001B94B8;
        }
    }
    return r;
}
