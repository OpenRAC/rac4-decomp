#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u128 pos;
    u128 rot;
} MsgSpawn;

typedef struct {
    f32 x;
    f32 y;
    u8 pad8[4];
    s32 c;
} MsgMove;

typedef struct {
    u8 pad0[0x10];
    u128 pos;
    u8 pad20[0x14];
    u16 flags;
    u8 pad36[0xBA];
    u128 rot;
} Moby;

typedef struct {
    u8 pad0[0x9C];
    s32 x9C;
    u8 padA0[0x400];
    u128 x4A0;
    u8 pad4B0[0x55];
    u8 x505;
} VarsT;

extern void jumping_bot_respawn(Moby *);
extern void jumping_bot_start_spawn_effect(Moby *);
extern void moby_launch_forward(Moby *, f32, f32);
extern s32 moby_start_action_pal(Moby *, s32, void *, s32, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void moby_reaction_vars_setup(Moby *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void jumping_bot_jump_action_callback();

void jumping_bot_handle_message(Moby *moby, s32 msg, void *data) {
    VarsT *v = *(VarsT **)((u8 *)moby + 0xAC);

    jumping_bot_respawn(moby);
    switch (msg) {
    case 1:
        if (((u8 *)data)[0xC] != 0) {
            jumping_bot_start_spawn_effect(moby);
        }
        moby_launch_forward(moby, ((MsgMove *)data)->x * 0.020000001f, ((MsgMove *)data)->y * 0.020000001f);
        moby_start_action_pal(moby, 0xD, jumping_bot_jump_action_callback, 0, 0, 0, 8.5f);
        func_00474368(moby, 1, 1);
        break;
    case 0:
        moby_launch_forward(moby, ((MsgMove *)data)->x * 0.020000001f, ((MsgMove *)data)->y * 0.020000001f);
        moby_start_action_pal(moby, 0xD, jumping_bot_jump_action_callback, 0, 0, 0, 8.5f);
        v->x9C = ((MsgMove *)data)->c;
        func_00474368(moby, 1, 1);
        break;
    case 2:
        v->x4A0 = ((MsgSpawn *)data)->pos;
        func_00474368(moby, 0xA, 4);
        break;
    case 5:
        moby->pos = ((MsgSpawn *)data)->pos;
        moby->rot = ((MsgSpawn *)data)->rot;
        moby->flags = (moby->flags & 0xFF7F) | 0x800;
        v->x505 = 1;
        moby_reaction_vars_setup(moby, 0x1A, 7, 4, -1, 0xFFFF, 0xFFFF, -1, -1);
        func_00474368(moby, 2, -1);
        break;
    }
}
