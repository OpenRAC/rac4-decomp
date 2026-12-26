#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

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
    s32 (*get_view_index)(Obj *);
} VT;
struct Obj {
    u8 pad0[0x14];
    VT *vt;
};

extern Ent view_cameras[];
extern s32 is_multiplayer;
extern s32 local_play_mode;
extern s32 current_level;
extern s32 current_challenge_id;

extern void rumble_start_id(s32, s32);
extern s16 sound_play_moby_pal(s32, s32, u8 *);
extern void mission_hint_request(s32, s32, s32);

static inline Ent *ent(Obj *o) {
    return &view_cameras[o->vt->get_view_index(o)];
}

static inline void setup(s32 i) {
    Ent *e = &view_cameras[i];
    e->f20 = 0.5f;
    e->f28 = 25;
    e->f2C = 0;
    e->f30 = 0.2f;
    e->f38 = 25;
    e->f2C = 0;
    e->f40 = 0.02f;
    e->f48 = 25;
    e->f2C = 0;
}

/* Rumbles and shakes the camera of the local players in the vehicle's two seats and plays sound
   6. In one level and mission state it also shows a message that depends on how low the
   vehicle's health is. */
void vehicle_damage_feedback(u8 *moby) {
    u8 *vars;
    u8 *hero;
    u8 *body;
    s32 view;
    f32 max_health;
    f32 health;

    vars = *(u8 **)(moby + 0xAC);
    hero = *(u8 **)(*(u8 **)(vars + 0x170) + 0x2B8);
    if (hero != NULL && hero[0x266D] != 0) {
        rumble_start_id(0x12, *(s32 *)(hero + 0x2F00));
        ent((Obj *)hero)->f20 = 0.5f;
        ent((Obj *)hero)->f28 = 25;
        ent((Obj *)hero)->f2C = 0;
        ent((Obj *)hero)->f30 = 0.2f;
        ent((Obj *)hero)->f38 = 25;
        ent((Obj *)hero)->f2C = 0;
        ent((Obj *)hero)->f40 = 0.02f;
        ent((Obj *)hero)->f48 = 25;
        ent((Obj *)hero)->f2C = 0;
    }
    view = -1;
    hero = *(u8 **)(*(u8 **)(vars + 0x170) + 0x2BC);
    if (hero != NULL && hero[0x266D] != 0) {
        rumble_start_id(0x12, *(s32 *)(hero + 0x2F00));
        view = ((Obj *)hero)->vt->get_view_index((Obj *)hero);
    }
    if (view >= 0) {
        setup(view);
    }
    sound_play_moby_pal(6, 0, moby);
    if (is_multiplayer == 0 && local_play_mode == 0 && current_level == 7 && current_challenge_id == 1) {
        body = *(u8 **)(vars + 0x170);
        max_health = *(f32 *)(body + 0x2EC);
        health = *(f32 *)(body + 0x2E8);
        if (health < max_health * 0.3f) {
            mission_hint_request(0x2734, 0xDC, 2);
        } else if (health < max_health * 0.6f) {
            mission_hint_request(0x2733, 0xDB, 2);
        } else if (health < max_health * 0.95f) {
            mission_hint_request(0x272C, 0xD4, 2);
        }
    }
}
