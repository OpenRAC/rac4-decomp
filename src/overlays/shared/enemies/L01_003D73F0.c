/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Type2 {
    u8 pad0[0x138];
    s32 f138;
    u8 pad13C[0x324];
    u8 f460;
    u8 f461;
    u8 pad462[0x7A];
    u8 f4DC;
    u8 pad4DD[0x53];
    vu0_q f530;
} Type2;

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Type2 *fAC;
    u8 padB0[0x8];
    void *fB8;
    u8 padBC[0x34];
    f32 fF0[3];
} Type1;

typedef struct Type3 {
    u8 pad0[0x48];
    s32 f48;
} Type3;

typedef struct Type4 {
    u8 pad0[0x8];
    u8 *f8;
} Type4;

extern void *func_L01_00588BC0(s32 arg0);
extern f32 rand_range(f32 low, f32 high);
extern s32 func_004765F0(void *o);
extern void func_L01_003D67D8(Type1 *obj);
extern void *func_0045D090(void *arg0);
extern s32 moby_list_add(void *arg0, s32 arg1);
extern void func_L01_0056D280(u8 *m, s32 arg1, u8 *src, u8 *par, u8 *cfg);
extern void moby_set_state(void *object, u8 state, s32 type);

static inline void vec3_set(f32 *v, f32 x, f32 y, f32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

/* Creates a class 0x99C creature below pos with a random rotation, parented to owner, stores the
   target in its pvars and puts it in state 7; returns it or 0. */
Type1 *func_L01_003D73F0(void *owner, vu0_q *pos, vu0_q *target)
{
    Type1 *moby = func_L01_00588BC0(0x99C);
    Type2 *pvars;
    vu0_q one;
    vu0_q v;
    Type4 *par;

    if (moby == 0) {
        return 0;
    }
    moby->fB8 = owner;
    moby->f10 = *pos;
    pvars = moby->fAC;
    vec3_set(moby->fF0, rand_range(-3.1415927f, 3.1415927f), rand_range(-3.1415927f, 3.1415927f),
             rand_range(-3.1415927f, 3.1415927f));
    pvars->f530 = *target;
    pvars->f138 = ((Type3 *)func_004765F0(owner))->f48;
    pvars->f461 = 0;
    pvars->f460 = 0;
    pvars->f4DC = 0;
    func_L01_003D67D8(moby);
    __asm__("qmtc2 %1, %0" : "=j"(one) : "r"(0x3F800000)); /* 1.0f */
    __asm__("vsubx.z %0, %1, %2x" : "=j"(v) : "0"(moby->f10), "j"(one));
    moby->f10 = v;
    if (*(s32 *)func_0045D090(owner) != 0) {
        moby_list_add((u8 *)*(void **)func_0045D090(owner) + 0xD0, (s32)moby);
    }
    par = func_0045D090(owner);
    func_L01_0056D280((u8 *)moby, 0, 0, par->f8, *(u8 **)func_0045D090(owner));
    moby_set_state(moby, 7, -1);
    return moby;
}
