/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Class;

typedef struct Moby Moby;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    Class *class_data;
    u8 pad28[8];
    u8 f30;
    u8 pad31;
    u16 f32;
    u16 mode_flags;
    u8 pad36[0x64 - 0x36];
    u8 f64;
    u8 pad65[0x70 - 0x65];
    f32 scale;
    u8 pad74[0x98 - 0x74];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    struct LessonTargetVars *pvars;
    u8 padB0[8];
    Moby *parent;
    s16 class_id;
    u8 padBE[2];
    vu0_q rows[3];
    vu0_q fF0;
};

typedef struct LessonTargetVars {
    u8 pad0[0x74];
    f32 f74;
    u8 pad78[0xC8 - 0x78];
    f32 fC8;
    u8 padCC[0x200 - 0xCC];
    f32 f200;
    s32 f204;
    u8 pad208[0x214 - 0x208];
    f32 f214;
    u8 pad218[0x230 - 0x218];
    u8 f230;
    u8 pad231;
    u8 f232;
    u8 pad233[3];
    u8 f236;
    u8 pad237[0x290 - 0x237];
    Moby *shield;
    f32 shield_scale;
    f32 f298;
} LessonTargetVars;

extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern u8 lesson_target_anim_sets[];
extern void func_00484098(Moby *);
extern void moby_motion_set_collision_size(Moby *, f32, f32, f32, f32);
extern void moby_motion_set_speed_params(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern void moby_motion_set_turn_rates(Moby *, f32, f32, f32);
extern void moby_motion_set_anim_sets(Moby *, void *, s32);
extern void moby_set_rgb_packed(Moby *, u32);
extern Moby *moby_spawn(s32, s32);
extern void moby_update_bounds(Moby *);
extern void sound_stop_moby_voices(Moby *, s32);
extern void moby_set_state(Moby *, s32, s32);

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z, f32 w) {
    return vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

/* The three basis rows of a moby from its Euler angles. */
static __inline__ void set_rows(Moby *moby) {
    f32 *rot = (f32 *)&moby->fF0;
    f32 t[2];
    f32 sa, ca, sb, cb, sc, cc, ss, cs;
    s32 vf15;
    vu0_q q;

    q = vu0_call_c60(rot[0], vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sa = t[0];
    ca = t[1];
    q = vu0_call_c60(rot[1], vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sb = t[0];
    cb = t[1];
    q = vu0_call_c60(rot[2], vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sc = t[0];
    cc = t[1];
    ss = sa * sb;
    cs = ca * sb;
    moby->rows[0] = make_row(cb * cc, cb * sc, -sb, 0.0f);
    moby->rows[1] = make_row(cc * ss - ca * sc, ca * cc + ss * sc, cb * sa, 0.0f);
    moby->rows[2] = make_row(cs * cc + sa * sc, -cc * sa + cs * sc, ca * cb, 0.0f);
}

/* On its first frame, sets up the moby's motion and its attached part; returns 1 in state 0, else 0. */
s32 lesson_target_init(Moby *moby) {
    LessonTargetVars *vars;
    Moby *link;
    Moby *shield;

    if (moby->state != 0) {
        return 0;
    }
    vars = moby->pvars;
    if (multiplayer_match_mode == 0 && coop_campaign_active == 1) {
        moby->f64 = 0;
    }
    link = moby->parent;
    if (link != 0 && link->class_id == moby->class_id) {
        return 1;
    }
    func_00484098(moby);
    moby_motion_set_collision_size(moby, 0.7f, 0.1f, 0.8f, 1.5f);
    moby_motion_set_speed_params(moby, 0.0044444446f, 0.0044444446f, 0.058333337f, 0.09166667f, 0.0f, 0.0f, 0.0f);
    moby_motion_set_turn_rates(moby, 0.0069813174f, 0.0069813174f, 0.20943953f);
    moby_motion_set_anim_sets(moby, lesson_target_anim_sets, 0);
    vars->f74 = 15.0f;
    vars->f230 = 0x14;
    vars->f232 = 0xE;
    vars->f236 = 1;
    vars->f214 = 1.75f;
    vars->f204 = 1;
    vars->fC8 = 1.0f;
    vars->f200 = 1.0f;
    moby_set_rgb_packed(moby, 0x8000DF00);
    moby->alpha = 0;
    moby->mode_flags |= 0x2000;
    vars->f298 = 0.0f;
    shield = moby_spawn(0x2129, 0x2B0);
    vars->shield = shield;
    if (shield != 0) {
        shield->parent = moby;
        vars->shield->f30 = moby->f30;
        vars->shield->f32 = moby->f32;
        vars->shield->position = moby->position;
        vars->shield->fF0 = moby->fF0;
        set_rows(vars->shield);
        vars->shield->mode_flags |= 2;
        vars->shield->collision = 0;
        moby_set_rgb_packed(vars->shield, 0x807F7F7F);
        vars->shield->mode_flags |= 0xA00;
        vars->shield->alpha = 0;
        vars->shield_scale = 0.0f;
        vars->shield->scale = moby->class_data->scale * 0.0f;
        moby_update_bounds(moby);
    }
    moby->collision = 0;
    moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
    sound_stop_moby_voices(moby, 1);
    moby->collision = 0;
    moby->mode_flags |= 2;
    moby_set_state(moby, 1, -1);
    return 1;
}
