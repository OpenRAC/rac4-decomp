#include "common.h"
#include "vu0.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x30];
    vu0_q f30;
    u8 pad40[0x24];
    f32 f64[3];
    u8 pad70[0x1C];
    s16 type;
    u8 pad8E[0x22];
} Obj;

typedef struct {
    u8 pad0[0xC];
    void (*fC)(Obj *);
    void (*f10)(Obj *);
} TypeInfo;

typedef struct {
    u8 pad0[0x50];
    Obj *f50;
    u8 pad54[0x470 - 0x54];
} Slot;

extern Slot cameras[];
extern Obj D_0022B5D0[][0x30];
extern u8 D_00235910[][0x30];
extern TypeInfo D_003F0F00[];
extern void func_0043AEF8(Obj *o);
extern s32 func_0043B2F8(s32 idx, Obj *cand, Obj *cur);
extern void func_0043AFC8(Obj *o, s32 arg1);
extern void func_0043A908(s32 arg0, void *arg1);
extern void func_0043A470(s32 a);

/* Lets func_0043B2F8 pick the best flagged object of slot idx, runs its type's +0xC handler, copies its +0x30 xyz to +0x64. */
s32 func_0043B538(s32 idx)
{
    Obj *best = ((Slot *)((u32)idx * 0x470 + (u32)cameras))->f50;
    void (*fn)(Obj *);
    s32 changed;
    s32 i;

    changed = 0;
    func_0043AEF8(best);
    for (i = 0; i < 0x30; i++) {
        if (D_00235910[idx][i] != 0) {
            Obj *obj = &D_0022B5D0[idx][i];

            if (obj != best && func_0043B2F8(idx, obj, best) != 0) {
                best = obj;
                changed = 1;
            }
        }
    }
    if (changed) {
        func_0043AFC8(best, 0);
    }
    fn = D_003F0F00[best->type].fC;
    func_0043A908(idx, best);
    if (fn != 0) {
        fn(best);
    }
    vec_unpack(best->f64, best->f30);
    func_0043A470(idx);
    return -1;
}
