#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x20];
    f32 x20;
    u8 pad24[4];
    s32 x28;
    s32 x2C;
    f32 x30;
    u8 pad34[4];
    s32 x38;
    u8 pad3C[4];
    f32 x40;
    u8 pad44[4];
    s32 x48;
    u8 pad4C[0x470 - 0x4C];
} Cam;

struct Obj;
typedef struct {
    u8 pad0[0x4C];
    s32 (*x4C)(struct Obj *);
} VT;

typedef struct Obj {
    u8 pad0[0x14];
    VT *x14;
    u8 pad18[0x266D - 0x18];
    u8 x266D;
    u8 pad266E[0x2F00 - 0x266E];
    s32 x2F00;
} Obj;

extern Cam D_0022CF00[];
extern void sound_play_moby_pal(s32, s32, void *);
extern void rumble_start_id(s32, s32);

void hoverbike_set_rider_view(u8 *arg0) {
    Obj *o = *(Obj **)(*(u8 **)(*(u8 **)(arg0 + 0xAC) + 0x170) + 0x2B8);

    sound_play_moby_pal(9, 0, arg0);
    if (o != NULL && o->x266D != 0) {
        rumble_start_id(0x12, o->x2F00);
        ((Cam *)(o->x14->x4C(o) * 0x470 + (u32)D_0022CF00))->x20 = 0.3f;
        ((Cam *)(o->x14->x4C(o) * 0x470 + (u32)D_0022CF00))->x28 = 0x14;
        ((Cam *)(o->x14->x4C(o) * 0x470 + (u32)D_0022CF00))->x2C = 0;
        ((Cam *)(o->x14->x4C(o) * 0x470 + (u32)D_0022CF00))->x30 = 0.1f;
        ((Cam *)(o->x14->x4C(o) * 0x470 + (u32)D_0022CF00))->x38 = 0x14;
        ((Cam *)(o->x14->x4C(o) * 0x470 + (u32)D_0022CF00))->x2C = 0;
        ((Cam *)(o->x14->x4C(o) * 0x470 + (u32)D_0022CF00))->x40 = 0.01f;
        ((Cam *)(o->x14->x4C(o) * 0x470 + (u32)D_0022CF00))->x48 = 0x14;
        ((Cam *)(o->x14->x4C(o) * 0x470 + (u32)D_0022CF00))->x2C = 0;
    }
}
