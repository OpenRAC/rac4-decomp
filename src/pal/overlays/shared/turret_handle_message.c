#include "common.h"

#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q pos;
    vu0_q rot;
} MsgSpawn;

typedef struct {
    f32 x;
    f32 y;
    u8 pad8[4];
    s32 c;
} MsgMove;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x14];
    u16 flags;
    u8 pad36[0xBA];
    vu0_q rot;
} Moby;

typedef struct {
    u8 pad0[0x9C];
    s32 x9C;
    u8 padA0[0x500];
    vu0_q x5A0;
    u8 pad5B0[0x6F];
    u8 x61F;
} VarsT;

extern void bot_respawn(Moby *);
extern void bot_start_spawn_effect(Moby *);
extern void moby_launch_forward(Moby *, f32, f32);
extern s32 moby_start_action_pal(Moby *, s32, void *, s32, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void moby_reaction_vars_setup(Moby *, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 turret_jump_action(Moby *, s32);
extern s32 moby_jump_to(Moby *, vu0_q, f32);
extern void func_L01_005530A0(void *, Moby *, void *, void *, s32, s32);
extern void bot_choose_next_state(Moby *);
extern s32 D_221280[2];

void turret_handle_message(Moby *moby, u32 msg, void *data) {
    VarsT *v = *(VarsT **)((u8 *)moby + 0xAC);

    bot_respawn(moby);
    switch (msg) {
    case 1:
        if (((u8 *)data)[0xC] != 0) {
            bot_start_spawn_effect(moby);
        }
        if (((u8 *)data)[0xD]) {
            vu0_q rot = ((MsgSpawn *)data)->rot;

            moby_jump_to(moby, rot, ((f32 *)data)[2] + vec_z(rot) - vu0_lane_z(moby->pos));
        } else {
            moby_launch_forward(moby, ((MsgMove *)data)->x * 0.020000001f, ((MsgMove *)data)->y * 0.020000001f);
        }
        moby_start_action_pal(moby, 9, turret_jump_action, 0, 0, 0, 14.0f);
        func_00474368(moby, 1, 1);
        break;
    case 0:
        moby_launch_forward(moby, ((MsgMove *)data)->x * 0.020000001f, ((MsgMove *)data)->y * 0.020000001f);
        moby_start_action_pal(moby, 9, turret_jump_action, 0, 0, 0, 14.0f);
        v->x9C = ((MsgMove *)data)->c;
        func_00474368(moby, 1, 1);
        break;
    case 2:
        v->x5A0 = ((MsgSpawn *)data)->pos;
        func_00474368(moby, 0xA, 4);
        break;
    case 4:
        func_L01_005530A0(D_221280, moby, &moby->pos, &moby->rot, 0, 0);
        bot_choose_next_state(moby);
        break;
    case 5:
        moby->pos = ((MsgSpawn *)data)->pos;
        moby->rot = ((MsgSpawn *)data)->rot;
        moby->flags = (moby->flags & 0xFF7F) | 0x800;
        v->x61F = 1;
        moby_reaction_vars_setup(moby, 0x1C, 8, 4, 4, 0xFFFF, 0xFFFF, -1, 9);
        func_00474368(moby, 2, 2);
        break;
    }
}
