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
s32 func_01ED8790__pal(Type3 *cursor, s32 buffer, u32 size) {
    Type1 req;
    Type4 *table;
    s32 id;

    req.f4 = buffer;
    if (buffer == 0) {
        return -0x15;
    }
    if (size == 0) {
        return -0x15;
    }
    if (cursor == NULL) {
        return -0x15;
    }
    table = cursor->f4;
    if (table == NULL) {
        return -0x15;
    }
    id = func_01ED8528(cursor);
    if (id == 0xFFFF) {
        return -0xC;
    }
    req.f0 = table->f8[id];
    if (req.f0->f4 == 0xB) {
        if (size < req.f0->f10) {
            return -0x15;
        }
    } else if (req.f0->f10 != size) {
        return -0x15;
    }
    if (func_01ED8790_run(&req, cursor) == 0) {
        return -0x15;
    }
    cursor->fC &= ~(1 << req.f0->f0);
    return 0;
}
