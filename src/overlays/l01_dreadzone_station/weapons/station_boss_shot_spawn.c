/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *moby_spawn(s32 classId, s32 privateSize);
extern f32 rand_angle(void);
extern void func_00452CB8(void *list, vu0_q pos, void *p, void *q, void *r, s32 count, u8 *flag);
extern void moby_set_state(u8 *moby, s32 state, s32 type);
extern s32 draw_camera;
extern u8 station_boss_shot_trail_style[];
s32 station_boss_shot_light = -1;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 owner_player;
    u8 padC[4];
    s32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    s32 unk20;
    s16 unk24;
    u8 pad26[0xA];
    vu0_q target_position;
    vu0_q direction;
    u8 unk50[0x400];
    u8 trail[0x10];
} BossShotVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x10];
    u8 unk30;
    u8 pad31[1];
    s16 unk32;
    u16 flags;
    u8 pad36[0x70 - 0x36];
    f32 unk70;
    u8 pad74[0xAC - 0x74];
    BossShotVars *vars;
    u8 padB0[8];
    u8 *owner;
    u8 padBC[4];
    vu0_q rows[3];
    f32 unkF0;
} Moby;

/* Builds the three rows of a matrix that faces along dir, with up as the upward axis. */
static __inline__ void make_rows(vu0_q *rows, vu0_q *dir, vu0_q *up) {
    vu0_q forward, side, right;

    forward = *dir;
    side = vu0_cross_xyz(forward, *up, forward);
    vu0_normalize(&side);
    {
        vu0_q s = side;
        rows[0] = forward;
        rows[1] = s;
        right = vu0_cross_xyz(s, forward, s);
    }
    rows[2] = right;
}

/* Spawns a shot (class 0x26C7) at a point facing along a direction, fills in its variables and
   returns it, or 0 if no moby slot is free. */
Moby *station_boss_shot_spawn(u8 *owner, s32 a1, vu0_q *pos, vu0_q *dir, vu0_q *target, s32 owner_player, s32 a6, f32 f12, f32 f13, f32 f14, f32 f15) {
    Moby *moby = (Moby *)moby_spawn(0x26C7, 0x4E0);
    BossShotVars *vars;
    vu0_q up[1];

    if (moby == 0) {
        return 0;
    }
    vars = moby->vars;
    moby->unk30 = 0xFF;
    moby->unk32 = 0xFF;
    moby->owner = owner;
    vars->owner_player = owner_player;
    vars->unk4 = a6;
    moby->unk70 = 0.05f;
    up[0] = vu0_rotated_axis();
    make_rows(moby->rows, dir, up);
    moby->flags |= 0x100;
    moby->unkF0 = rand_angle();
    vars->unk18 = f13;
    vars->unk1C = f12;
    vars->unk0 = 0;
    vars->target_position = *target;
    vars->unk10 = a1;
    vars->unk24 = -1;
    vars->unk20 = 0;
    station_boss_shot_light = -1;
    moby->pos = *pos;
    vars->direction = *dir;
    vars->unk14 = f15;
    func_00452CB8(&draw_camera, moby->pos, vars->trail, station_boss_shot_trail_style, vars->unk50, 0x40, 0);
    moby_set_state((u8 *)moby, 1, -1);
    return moby;
}
