#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0xA0];
    u8 xA0[0x10];
    u8 xB0[0x10];
    u8 padC0[0x25CC - 0xC0];
    s32 x25CC;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 x25D4;
} Player;

typedef struct {
    u8 pad0[0x140];
    Player *x140;
    u8 pad144[0x268 - 0x144];
    f32 x268;
    u8 pad26C[0x270 - 0x26C];
    s16 x270;
    u8 pad272[0x27C - 0x272];
    s32 x27C;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *pvars;
} Moby;

extern void camera_set_fov(s32, s32, s32, f32, f32, f32, f32);
extern void camera_end_scripted_mode(s32, s32);
extern void hero_teleport(Player *, u8 *, u8 *, s32, s32, s32, s32, s32);

/* Clears the turret's pending values, stops what is running for its linked object and, if a hero
   is stored at vars+0x140, restores that hero's state and forgets it. */
void turret_release_occupant(Moby *moby) {
    Vars *v = moby->pvars;
    Player *p;

    v->x268 = 0.0f;
    if (v->x270 != 0) {
        v->x270 = 0;
        camera_set_fov(v->x27C, 0, 0, 1.1100293f, 0.005f, 0.2f, v->x268);
    }
    camera_end_scripted_mode(v->x27C, 0);
    p = v->x140;
    if (p != NULL) {
        if (p->x25D4 != 0x14) {
            hero_teleport(p, p->xA0, p->xB0, p->x25CC, 0, 1, 0, 1);
        }
        v->x140 = NULL;
    }
}
