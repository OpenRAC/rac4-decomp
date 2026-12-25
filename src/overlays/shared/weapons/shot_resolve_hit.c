#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Type1 {
    u8 pad0[0x10];
    u128 f10;
    u8 pad20[0x98];
    struct Type1 *fB8;
} Type1;

typedef struct Type2 {
    u8 pad0[0x10];
    Type1 *f10;
    u8 pad14[0x1C];
    u128 f30;
} Type2;

typedef struct Type3 {
    u8 pad0[0x18];
    Type1 *f18;
    u8 pad1C[4];
    u128 f20;
} Type3;

extern Type3 D_0023F280[];

void func_L01_0050F848(Type1 *, Type2 *);
static inline Type1 *func_root(Type1 *p) {
    while (p->fB8 != NULL) {
        p = p->fB8;
    }
    return p;
}

/* Moves the shot to what the last trace hit, or to the hit point, and returns 1. Returns 0 when
   the hit object belongs to the shot's own root parent. */
s32 shot_resolve_hit(Type1 *shot, Type2 *vars) {
    u128 point;

    if (D_0023F280->f18 != NULL) {
        if (shot->fB8 != NULL && func_root(shot->fB8) == func_root(D_0023F280->f18)) {
            return 0;
        }
        vars->f10 = D_0023F280->f18;
        func_L01_0050F848(shot, vars);
        point = vars->f30;
    } else {
        point = D_0023F280->f20;
    }
    shot->f10 = point;
    return 1;
}
