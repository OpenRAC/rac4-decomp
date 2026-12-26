/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_zero.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q velocity;
    vu0_q f10;
    vu0_q f20;
    vu0_q f30;
    s32 life_frames;
    s32 f44;
    s32 f48;
    s16 f4C;
    s8 f4E;
    s8 f4F;
    s32 f50;
    u8 pad54[4];
    f32 f58;
    u8 pad5C[4];
    s32 f60;
    s32 f64;
    u8 pad68[8];
    s32 f70;
    u8 pad74[0x1E];
    s16 f92;
    u8 pad94[0xC];
    u8 *owner;
    s32 fA4;
} LobShotVars;

extern u8 *moby_spawn_pal(s32, s32);
extern void func_00474368(u8 *, s32, s32);
extern void object_set_random_heading(u8 *);
extern s32 weapon_get_level_pal(void *, s32);
extern void weapon_set_upgraded_appearance(void *, s32, s32);
extern s32 joint_modifier_slot_acquire(u8 *, s32);
extern s32 projectile_path_alloc(u8 *, vu0_q *, u8 *, f32, f32, f32);
extern void moby_update_bounds(u8 *);
extern void moby_delete_pal(u8 *);
s32 weapon9_lob_shot_life_frames = 1600;

u8 *weapon9_lob_shot_spawn(u8 *owner, vu0_q *position, vu0_q *velocity, u8 *hero)
{
    u8 *moby = moby_spawn_pal(0x24F8, 0xB0);
    LobShotVars *vars;

    if (moby != NULL && hero != NULL) {
        vars = *(LobShotVars **)(moby + 0xAC);
        moby[0x20] = 0;
        *(u16 *)(moby + 0x34) |= 0x100;
        moby[0x30] = *(s16 *)(moby + 0x32) = 0xFF;
        func_00474368(moby, 0, -1);
        vars->owner = hero;
        *(vu0_q *)(moby + 0x10) = *position;
        vars->velocity = *velocity;
        object_set_random_heading(moby);
        weapon_set_upgraded_appearance(moby, 9, weapon_get_level_pal(*(void **)(vars->owner + 0x26E4), 9));
        if (weapon_get_level_pal(*(void **)(vars->owner + 0x26E4), 9) >= 0x62) {
            vars->fA4 = 2;
        } else if (weapon_get_level_pal(*(void **)(vars->owner + 0x26E4), 9) >= 9) {
            vars->fA4 = 1;
        }
        *(s32 *)((u8 *)vars + 0x60) = 30;
        *(s16 *)((u8 *)vars + 0x4C) = 1;
        *(s32 *)((u8 *)vars + 0x64) = 0;
        *(s32 *)((u8 *)vars + 0x50) = 0;
        *(s32 *)((u8 *)vars + 0x44) = 0;
        vars->f92 = 0;
        vars->f10 = vu0_zero_kept();
        vars->f10 = vu0_set_x(vars->f10, vu0_const_x(0x3F800000));
        vars->f30 = vars->f10;
        vars->f20 = vars->f10;
        vars->f58 = 0.031415927f;
        vars->life_frames = (weapon9_lob_shot_life_frames * 5 + 2) / 6;
        *(u8 **)(moby + 0xB8) = owner;
        vars->f48 = joint_modifier_slot_acquire(moby, 0);
        if (vars->f48 != -1) {
            vars->f4F = projectile_path_alloc(moby, (vu0_q *)(moby + 0x10), vars->owner, 1.0f, 1.0f, 1.0f);
            vars->f4E = -1;
            vars->f70 = 0;
            moby_update_bounds(moby);
            return moby;
        }
        moby_delete_pal(moby);
    }
    return NULL;
}
