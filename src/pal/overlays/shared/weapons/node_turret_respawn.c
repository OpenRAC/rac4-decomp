#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} MobyClassData;

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0x62];
    s32 f98;
} Sub;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Timer;

typedef struct {
    u8 pad0[0x50];
    f32 f50;
    s32 f54;
    u8 pad58[0x298];
    Timer t2F0;
    u8 pad2FC[0x14];
    s32 f310;
    s32 f314;
    u8 pad318[0x24];
    s32 f33C;
    u8 pad340[8];
    Sub *head_moby;
} NodeTurretVars;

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
    NodeTurretVars *pvars;
    u8 padB0[0xC];
    u16 class_id;
} Moby;

typedef struct {
    u8 pad0[0x218];
    s32 f218;
} Game;

extern void sound_stop_moby_voices(void *, s32);
extern s32 moby_is_class_0cbe(s32);
extern void moby_is_class_1a47(s32);
extern void node_turret_reset_aim(Moby *);
extern void moby_set_anim_frame_pal(void *, s32, f32);
extern void func_00474368(void *, s32, s32);
extern Game online_session_state_pal;
extern s32 D_002206E8;
extern s32 game_frame_count;
extern s32 moby_array;

/* Brings a turret back: restores visibility, collision, health and timers, hides its head,
   updates the linked object's state, restarts its animation and, for classes 0x2555 and 0x2556,
   resets its aim. */
void node_turret_respawn(Moby *moby) {
    MobyClassData *class_data;
    NodeTurretVars *pvars;
    Timer *timer;

    class_data = moby->class_data;
    pvars = moby->pvars;
    moby->mode_flags &= 0xFFBE;
    moby->mode_flags |= class_data->f44 & 0x1000;
    moby->collision = class_data->f10;
    timer = &pvars->t2F0;
    if (pvars->head_moby != 0) {
        pvars->head_moby->f34 |= 0x41;
        pvars->head_moby->f34 &= 0xEFFF;
        pvars->head_moby->f98 = 0;
        sound_stop_moby_voices(pvars->head_moby, 1);
    }
    moby->hit_slot = 0xFF;
    timer->f4 = 0;
    timer->f8 = online_session_state_pal.f218;
    *(s32 *)((u8 *)pvars + 0x2F0) = D_002206E8;
    *(s32 *)((u8 *)pvars + 0x310) = 0;
    *(f32 *)((u8 *)pvars + 0x50) = *(s32 *)((u8 *)pvars + 0x54);
    *(s32 *)((u8 *)pvars + 0x314) = game_frame_count + 0x32;
    if (pvars->f33C >= 0 && moby_is_class_0cbe(moby_array + (pvars->f33C << 8)) == 0) {
        moby_is_class_1a47(moby_array + (pvars->f33C << 8));
    }
    moby_set_anim_frame_pal(moby, 0, 0.0f);
    moby->anim_speed = 1.0f;
    if (moby->state != 0) {
        func_00474368(moby, 1, -1);
    }
    if (moby->class_id == 0x2555 || moby->class_id == 0x2556) {
        node_turret_reset_aim(moby);
    }
}
