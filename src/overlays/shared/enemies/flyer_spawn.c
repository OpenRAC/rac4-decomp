/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct FlyerSpawnVars {
    u8 pad0[0x138];
    s32 f138;
    u8 pad13C[0x324];
    u8 f460;
    u8 f461;
    u8 pad462[0x7A];
    u8 f4DC;
    u8 pad4DD[0x53];
    vu0_q target_position;
} FlyerSpawnVars;

typedef struct FlyerSpawnMoby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    FlyerSpawnVars *vars;
    u8 padB0[0x8];
    void *owner;
    u8 padBC[0x34];
    f32 rotation[3];
} FlyerSpawnMoby;

typedef struct Type3 {
    u8 pad0[0x48];
    s32 f48;
} Type3;

typedef struct Type4 {
    u8 pad0[0x8];
    u8 *f8;
} Type4;

extern void *moby_list_take_stored(s32 arg0);
extern f32 rand_range(f32 low, f32 high);
extern s32 moby_get_motion_vars(void *o);
extern void flyer_reset(FlyerSpawnMoby *obj);
extern void *func_0045D090(void *arg0);
extern s32 moby_list_add(void *arg0, s32 arg1);
extern void encounter_member_setup(u8 *m, s32 arg1, u8 *src, u8 *par, u8 *cfg);
extern void moby_set_state(void *object, u8 state, s32 type);

static inline void vec3_set(f32 *v, f32 x, f32 y, f32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

/* Creates a class 0x99C creature below pos with a random rotation, parented to owner, stores the
   target in its pvars and puts it in state 7; returns it or 0. */
FlyerSpawnMoby *flyer_spawn(void *owner, vu0_q *pos, vu0_q *target)
{
    FlyerSpawnMoby *moby = moby_list_take_stored(0x99C);
    FlyerSpawnVars *pvars;
    vu0_q one;
    vu0_q v;
    Type4 *par;

    if (moby == 0) {
        return 0;
    }
    moby->owner = owner;
    moby->position = *pos;
    pvars = moby->vars;
    vec3_set(moby->rotation, rand_range(-3.1415927f, 3.1415927f), rand_range(-3.1415927f, 3.1415927f),
             rand_range(-3.1415927f, 3.1415927f));
    pvars->target_position = *target;
    pvars->f138 = ((Type3 *)moby_get_motion_vars(owner))->f48;
    pvars->f461 = 0;
    pvars->f460 = 0;
    pvars->f4DC = 0;
    flyer_reset(moby);
    __asm__("qmtc2 %1, %0" : "=j"(one) : "r"(0x3F800000)); /* 1.0f */
    __asm__("vsubx.z %0, %1, %2x" : "=j"(v) : "0"(moby->position), "j"(one));
    moby->position = v;
    if (*(s32 *)func_0045D090(owner) != 0) {
        moby_list_add((u8 *)*(void **)func_0045D090(owner) + 0xD0, (s32)moby);
    }
    par = func_0045D090(owner);
    encounter_member_setup((u8 *)moby, 0, 0, par->f8, *(u8 **)func_0045D090(owner));
    moby_set_state(moby, 7, -1);
    return moby;
}
