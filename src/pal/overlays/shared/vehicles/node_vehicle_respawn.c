#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} MobyClassData;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Timer;

typedef struct {
    u8 pad0[0x50];
    f32 f50;
    s32 f54;
    u8 pad58[0x200 - 0x58];
    s32 f200;
    u8 pad204[8];
    s32 f20C;
    s32 f210;
    s32 f214;
    f32 f218;
    s32 f21C;
    u8 pad220[8];
    f32 f228;
    f32 f22C;
    f32 f230;
    s32 f234;
    s32 f238;
} NodeVehicleVars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[3];
    MobyClassData *class_data;
    u8 pad28[4];
    u8 hit_slot;
    u8 pad2D[7];
    u16 mode_flags;
    u8 pad36[0x12];
    f32 anim_speed;
    u8 pad4C[0x4C];
    s32 collision;
    u8 pad9C[0x10];
    NodeVehicleVars *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[0x32];
    u128 fF0;
} Moby;

typedef struct {
    u8 pad0[0x218];
    s32 f218;
} Game;

extern Game online_session_state_pal;
extern const s32 guber_uid_none;
extern s32 game_frame_count;
extern void moby_set_anim_frame_pal(void *, s32, f32);
extern void func_00474368(void *, s32, s32);

/* Resets the object for a new life: flags, timer, colour and speed values, then its first animation. */
void node_vehicle_respawn(Moby *moby) {
    MobyClassData *class_data = moby->class_data;
    NodeVehicleVars *pvars = moby->pvars;
    Timer *timer;

    moby->mode_flags &= 0xFFBE;
    moby->mode_flags |= class_data->f44 & 0x1000;
    moby->collision = class_data->f10;
    timer = (Timer *)&pvars->f200;
    moby->hit_slot = 0xFF;
    timer->f4 = 0;
    timer->f8 = online_session_state_pal.f218;
    *(s32 *)((u8 *)pvars + 0x200) = guber_uid_none;
    *(s32 *)((u8 *)pvars + 0x20C) = 0;
    *(f32 *)((u8 *)pvars + 0x50) = pvars->f54;
    pvars->f210 = game_frame_count + 0x32;
    pvars->f22C = 0.0f;
    pvars->f214 = 0;
    pvars->f230 = 1.0f;
    pvars->f218 = 15.0f;
    pvars->f234 = 540;
    pvars->f238 = 90;
    pvars->f21C = -2;
    moby_set_anim_frame_pal(moby, 0, pvars->f22C);
    moby->anim_speed = 1.0f;
    if (moby->state != 0) {
        func_00474368(moby, 1, -1);
    }
    if (moby->class_id == 0x2557) {
        moby->fF0 = 0;
        *(f32 *)((u8 *)moby + 0xF8) = pvars->f228;
    }
}
