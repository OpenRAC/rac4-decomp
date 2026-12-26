#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x7E];
    s16 f7E;
    u8 pad80[4];
    s16 f84;
    u8 pad86[0x94 - 0x86];
    s32 f94;
} Moby;

typedef struct {
    u8 pad0[0x20];
    s32 f20[4];
} Type2;

typedef struct {
    u8 pad0[0x1C];
    Type2 *f1C;
} Type1;

typedef struct {
    u8 pad0[0x24C];
    s32 f24C;
    u8 pad250[0x2B3 - 0x250];
    u8 f2B3;
    u8 pad2B4[0x2C8 - 0x2B4];
    f32 f2C8;
    u8 pad2CC[0x2D8 - 0x2CC];
    f32 f2D8;
    u8 pad2DC[0x470 - 0x2DC];
} Ent;

typedef struct {
    u8 pad0[0x2DDC];
    s32 f2DDC;
    u8 pad2DE0[0x2EF4 - 0x2DE0];
    s32 f2EF4;
    u8 pad2EF8[0x2F18 - 0x2EF8];
    s32 f2F18;
} Player;

extern Type1 *D_00222490;
extern Ent D_0022CE80[];

extern void *local_hero_get(s32 player);
extern void camera_set_fov(s32, s32, s32, f32, f32, f32, f32);

// Unless the player of moby->f94 has 0x2EF4 set and 0x2F18 == 5, clears fields of its D_0022CE80 entry and slot, then calls `camera_set_fov`(idx, 0x1E, 3, ...).
void func_L04_004DFCC8(Moby *moby)
{
    s32 idx;
    Player *player;
    Type2 *slots;
    Ent *e;

    idx = moby->f94;
    player = local_hero_get(idx);
    slots = D_00222490[moby->f84].f1C;
    if (player->f2EF4 != 0 && player->f2F18 == 5) {
        return;
    }
    e = &D_0022CE80[idx];
    e->f2B3 = 0;
    moby->f7E = 2;
    e->f24C = 0;
    e->f2D8 = 0.018f;
    e->f2C8 = 0.018f;
    player->f2DDC = 0;
    slots->f20[idx] = 0;
    camera_set_fov(idx, 0x1E, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
}
