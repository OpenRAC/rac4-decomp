/* cflags: @ee296 -O2 -G0 -mcheck-zero-division */
#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 {
    u16 f0;
    u8 pad2[6];
    s32 f8;
    s32 (*fC)(s32, s32);
    u32 f10;
    s32 (*f14)(s32, s32, s32);
    s32 f18;
} Type2;
struct Type1 {
    Type2 *f0;
    s32 f4;
};
typedef struct Type3 {
    s32 f0;
} Type3;
typedef struct Ops {
    s32 f0;
    s32 f4;
    s32 (*f8)(Type1 *);
    s32 fC[3];
    void (*f18)(Type1 *);
} Ops;

extern const Ops D_00199018;

/* Calls the two callbacks for each block; gives up at the first that fails. */
static __inline__ s32 run(Type1 *p, s32 w) {
    Type1 loc;
    s32 cnt;
    s32 i;
    u32 step;

    cnt = p->f0->f18;
    step = p->f0->f10;
    if (cnt >= 2) {
        step = step / cnt;
    }
    loc = *p;
    for (i = 0; i < cnt; i++) {
        if (p->f0->f14(2, w, loc.f4) == 0) {
            return 0;
        }
        if (p->f0->fC(p->f4, p->f0->f8) == 0) {
            D_00199018.f18(p);
            return 0;
        }
        loc.f4 += step;
    }
    return 1;
}

/* Runs the request's per-block callbacks over each block on a stack buffer; returns nonzero on success. */
s32 func_01ED8BF0(Type3 *arg0, Type1 arg1) {
    arg1.f4 = (s32)__builtin_alloca(D_00199018.f8(&arg1));
    if (arg0 == NULL) {
        return 0;
    }
    if (!run(&arg1, arg0->f0)) {
        return 0;
    }
    return 1;
}
