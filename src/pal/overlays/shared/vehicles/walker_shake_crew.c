#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Ent {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    f32 f30;
    u8 pad34[4];
    s32 f38;
    u8 pad3C[4];
    f32 f40;
    u8 pad44[4];
    s32 f48;
    u8 pad4C[0x470 - 0x4C];
} Ent;

typedef struct Obj Obj;
typedef struct VT {
    u8 pad0[0x4C];
    s32 (*f4C)(Obj *);
} VT;
struct Obj {
    u8 pad0[0x14];
    VT *vt;
};

extern Ent cameras[];

extern void rumble_start_id(s32, s32);
extern s16 sound_play_moby_pal(s32, s32, u8 *);

static inline Ent *ent(u8 *o) {
    return &cameras[((Obj *)o)->vt->f4C((Obj *)o)];
}

static inline void setup(s32 i) {
    Ent *e = &cameras[i];
    e->f20 = 0.3f;
    e->f28 = 20;
    e->f2C = 0;
    e->f30 = 0.1f;
    e->f38 = 20;
    e->f2C = 0;
    e->f40 = 0.01f;
    e->f48 = 20;
    e->f2C = 0;
}

void walker_shake_crew(u8 *moby) {
    u8 *vars;
    u8 *o;
    s32 j;

    vars = *(u8 **)(moby + 0xAC);
    o = *(u8 **)(*(u8 **)(vars + 0x2E0) + 0x2B8);
    sound_play_moby_pal(3, 0, moby);
    if (o != NULL && o[0x266D] != 0) {
        rumble_start_id(0x12, *(s32 *)(o + 0x2F00));
        ent(o)->f20 = 0.3f;
        ent(o)->f28 = 20;
        ent(o)->f2C = 0;
        ent(o)->f30 = 0.1f;
        ent(o)->f38 = 20;
        ent(o)->f2C = 0;
        ent(o)->f40 = 0.01f;
        ent(o)->f48 = 20;
        ent(o)->f2C = 0;
    }
    j = -1;
    o = *(u8 **)(*(u8 **)(vars + 0x2E0) + 0x2BC);
    if (o != NULL && o[0x266D] != 0) {
        rumble_start_id(0x12, *(s32 *)(o + 0x2F00));
        j = ((Obj *)o)->vt->f4C((Obj *)o);
    }
    if (j >= 0) {
        setup(j);
    }
}
