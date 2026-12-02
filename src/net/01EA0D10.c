/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct Id {
    s32 a;
    s32 b;
} Id;

typedef struct Ent {
    void *p;
    s32 len;
} Ent;

typedef struct Q {
    Ent ent[8];
    u32 f40;
    s32 f44;
} Q;

typedef struct Ctx {
    u8 pad0[0x14];
    s32 f14;
} Ctx;

typedef struct Vt {
    u8 pad0[0x4C];
    s32 (*f4C)(s32, Id, s32, Q *);
} Vt;

extern s32 func_01EA8BA0(Id value);
extern Ctx *D_00167EFC[];
extern Vt *D_00167F40[];

// Queues a two-byte record in the request list, calls the handler and unqueues it again.
s32 func_01EA0D10(Id id, s32 arg, u32 kind, u32 val, Q *q) {
    u8 rec[2];
    s32 r;
    s32 n;
    s32 k;
    s32 i;

    if (kind >= 6) {
        return 0x17;
    }
    if (val >= 0x100) {
        return 0x17;
    }
    if (q == NULL) {
        return 0x17;
    }
    if (q->f40 == 0) {
        return 0x17;
    }
    if (q->f40 >= 0x1FF) {
        return 0x1F;
    }
    if (func_01EA8BA0(id) != 0) {
        return 0x17;
    }
    rec[0] = kind;
    rec[1] = val;
    i = q->f44;
    if (i < 8) {
        q->ent[i].len = 2;
        q->ent[i].p = rec;
        q->f40 = q->f40 + 2;
        q->f44 = q->f44 + 1;
    }
    n = D_00167F40[0]->f4C(D_00167EFC[0]->f14, id, arg, q);
    k = q->f44 - 1;
    r = n == 0 ? 0 : 0x25;
    q->f44 = k;
    q->f40 = q->f40 - q->ent[k].len;
    return r;
}
