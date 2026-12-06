/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Obj Obj;
s32 func_003FD5F8(Obj *);
s32 func_L00_00532E18(Obj *);
s32 func_L00_00543508(Obj *, Obj *, s32, s32);
s32 func_L00_00532880(Obj *a, Obj *b, s32 c, s32 d) {
    s32 r = func_003FD5F8(a);
    if (r != 0) {
        return r;
    }
    r = func_L00_00532E18(b);
    if (r != 0) {
        return r;
    }
    return func_L00_00543508(a, b, c, d);
}
