/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x114];
    f32 f114;
    u8 pad118[0x20];
    s32 f138;
    u8 pad13C[0xD4];
    vu0_q velocity;
    u8 pad220[0x84];
    s32 start_frame;
    u8 pad2A8[0xC];
    u8 f2B4;
    u8 pad2B5[0x1F];
    f32 f2D4;
    f32 f2D8;
    u8 pad2DC[0x14];
    f32 f2F0;
    f32 f2F4;
    s32 f2F8;
    u16 f2FC;
    u16 pad2FE;
    u16 table[16];
    void *encounter;
    u8 pad324[0x18];
    s32 f33C;
    u8 pad340[0x120];
    u8 f460;
    u8 f461;
} Vars;

typedef struct {
    u8 pad0[0x10];
    u128 position;
    u8 pad20[0x14];
    u16 mode_flags;
    u8 pad36[0x3E];
    u16 f74;
    u8 pad76[0x36];
    Vars *vars;
    u8 padB0[0x10];
    u128 fC0;
    u8 padD0[0x20];
    u128 fF0;
} Moby;

typedef struct { s32 n; } Count;
extern Count game_frame_count;
extern void home_wanderer_enable_copy(Moby *);
extern s32 moby_raise_reaction_level(Moby *, s32);
extern f32 math_atan2_pal(f32, f32);
extern void moby_list_add(void *, Moby *);
extern void encounter_member_setup(Moby *, s32, void *, void *, void *);
extern void func_00474368(Moby *, s32, s32);


/* Copies the object's state from the source into it, aims its velocity along the source's facing and sets state 1. */
void home_wanderer_handle_message(Moby *moby, s32 arg1, Moby *src) {
    Vars *vars;
    Vars *srcVars;
    s32 i;

    srcVars = src->vars;
    moby->position = src->position;
    vars = moby->vars;
    moby->fF0 = src->fF0;
    moby->mode_flags |= src->mode_flags & 0x8000;
    vars->f138 = srcVars->f138;
    vars->f114 = srcVars->f114;
    vars->f33C = 3;
    vars->f461 = 0;
    vars->f460 = 0;
    moby->f74 = 0;
    home_wanderer_enable_copy(moby);
    if (moby_raise_reaction_level(moby, 3)) {
        f32 angle = math_atan2_pal(vec_x(src->fC0), vec_y(src->fC0));
        f32 pair[2];
        s32 vf15;

        vu0_sin_cos(angle, pair, vf15);
        vars->velocity = vu0_set_xyz(vars->velocity, vu0_join(vu0_quad_floats(pair[1] * -0.020000001f, pair[0] * -0.020000001f), vu0_pair_const_q(0, 0)));
        vars->velocity = vu0_set_z(vars->velocity, vu0_lit_x(0.002f));
        vars->f2F0 = 5.0f;
        vars->f2F4 = 7.0f;
        vars->f2D8 = vars->f2D4 = 0.0012f;
        vars->f2F8 = 0;
        vars->start_frame = game_frame_count.n;
        vars->f2B4 = 0;
    }
    vars->f2FC = srcVars->f2FC;
    for (i = 0; i < 16; i++) {
        vars->table[i] = srcVars->table[i];
    }
    moby_list_add((u8 *)srcVars->encounter + 0xD0, moby);
    encounter_member_setup(moby, 0, 0, 0, srcVars->encounter);
    func_00474368(moby, 1, -1);
}
