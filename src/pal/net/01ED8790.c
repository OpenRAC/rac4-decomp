/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Type1 Type1;
typedef struct Type2 {
    u16 f0;
    u8 pad2[2];
    s32 f4;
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
typedef struct Type4 {
    u8 pad0[8];
    Type2 **f8;
} Type4;
typedef struct Type3 {
    s32 f0;
    Type4 *f4;
    u8 pad8[4];
    u32 fC;
} Type3;

extern s32 func_01ED8528(void *);
extern void (*D_00199030[])(Type1 *);

/* Runs the request's per-block callbacks cnt times, stepping the block offset by step; 1 when all succeed. */
static inline s32 func_01ED8790_run(Type1 *req, Type3 *obj) {
    Type1 loc;
    s32 i;
    s32 cnt;
    s32 w;
    u32 step;

    w = obj->f0;
    cnt = req->f0->f18;
    step = req->f0->f10;
    if (cnt >= 2) {
        step = step / cnt;
    }
    loc = *req;
    for (i = 0; i < cnt; i++) {
        if (req->f0->f14(2, w, loc.f4) == 0) {
            return 0;
        }
        if (req->f0->fC(req->f4, req->f0->f8) == 0) {
            D_00199030[0](req);
            return 0;
        }
        loc.f4 += step;
    }
    return 1;
}

/* Looks up the object's current entry, checks the size against it, runs its callbacks and clears its bit. */
s32 func_01ED8790__pal(Type3 *arg0, s32 arg1, u32 arg2) {
    Type1 req;
    Type4 *tbl;
    s32 id;

    req.f4 = arg1;
    if (arg1 == 0) {
        return -0x15;
    }
    if (arg2 == 0) {
        return -0x15;
    }
    if (arg0 == NULL) {
        return -0x15;
    }
    tbl = arg0->f4;
    if (tbl == NULL) {
        return -0x15;
    }
    id = func_01ED8528(arg0);
    if (id == 0xFFFF) {
        return -0xC;
    }
    req.f0 = tbl->f8[id];
    if (req.f0->f4 == 0xB) {
        if (arg2 < req.f0->f10) {
            return -0x15;
        }
    } else if (req.f0->f10 != arg2) {
        return -0x15;
    }
    if (func_01ED8790_run(&req, arg0) == 0) {
        return -0x15;
    }
    arg0->fC &= ~(1 << req.f0->f0);
    return 0;
}
