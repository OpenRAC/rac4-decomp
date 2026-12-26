#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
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

extern Ent view_cameras[];

extern void rumble_start_id(s32, s32);
extern s16 sound_play_moby_pal(s32, s32, u8 *);

static inline Ent *ent(Obj *o) {
    return &view_cameras[o->vt->f4C(o)];
}

// Same as `hover_vehicle_shake_occupant_cameras` for the object at vars+0x278 -> +0x2B8 only, but every table field
// is written through a fresh vt->f4C() index lookup; then `sound_play_moby_pal`(5, 0, moby).
void turret_shake_occupant_camera_l05(u8 *moby) {
    Obj *o;

    o = *(Obj **)(*(u8 **)(*(u8 **)(moby + 0xAC) + 0x278) + 0x2B8);
    if (o != NULL && ((u8 *)o)[0x266D] != 0) {
        rumble_start_id(0x12, *(s32 *)((u8 *)o + 0x2F00));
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
    sound_play_moby_pal(5, 0, moby);
}
