/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q velocity;
    vu0_q position;
    vu0_q previous_position;
    f32 damage;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x49];
    u16 state_frames;
    u8 pad6C[0xAC - 0x6C];
    Vars *pvars;
    u8 padB0[8];
    void *parent;
    s16 class_id;
} Moby;

typedef struct {
    u8 pad0[0x3F];
    u8 f3F;
} MobyClassInfo;

typedef struct {
    u8 pad0[0x1A];
    s16 f1A;
    u8 pad1C[0x14];
} Damage;

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
} Hit;

typedef struct {
    u8 pad0[0xD4];
    u8 *fD4;
} Sprites;

extern Hit D_L01_00242440;
extern vu0_q collision_hit_point;
extern vu0_q D_L01_00242480;
extern Sprites particle_texture_table;
extern s32 current_level;
extern s32 draw_callbacks;
extern void *moby_get_damage_vars_pal(void *);
extern void damage_record_init_pal(void *, void *, s32, f32, vu0_q);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void func_00474368(void *, s32, s32);
extern f32 math_atan2_pal(f32, f32);
extern f32 func_00476080(f32 *, f32, f32);
extern void moby_delete_pal(void *);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern void bolt_shot_draw_beam(void *);

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

static __inline__ s32 is_kind(Moby *o) {
    s32 r = 0;

    if (o != 0 && o->state != 0xFE && o->state != 0xFD && (o->class_id == 0x186D || o->class_id == 0x10A9)) {
        r = 1;
    }
    return r;
}

static __inline__ s32 is_open(Moby *o) {
    return o->state == 3;
}

static __inline__ s32 other_colour(Vars *vars) {
    s32 r = 0;

    if (vu0_lane_w(vars->velocity) != 0.0f) {
        r = current_level == 1;
    }
    return r;
}

static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 mask, void *skip, Damage *damage) {
    s32 found;

    player_mobys_restore_collision_except(-1);
    found = coll_test_line(from, to, mask, skip, damage);
    if (found) {
        u8 kind = is_kind(D_L01_00242440.f18);

        if (kind && is_open(D_L01_00242440.f18)) {
            func_00474368(D_L01_00242440.f18, 4, -1);
        }
    }
    player_mobys_clear_collision();
    return found;
}

/* Updates a flying shot: fades it in, then out after six frames, moves it, stops it at what it
   hits and throws sparks behind it. A hit on certain classes in state 3 switches them to state
   4. */
void bolt_shot_update(Moby *moby) {
    Damage damage;
    Vars *vars = moby->pvars;
    vu0_q dir, source, point;
    f32 width;
    s32 i;

    moby->state_frames++;
    if (moby->state_frames >= 5) {
        vars->position = vu0_sub_w(vars->position, vu0_const_x(0x3C75C28F));
        if (vec_w(vars->position) <= 0.0f) {
            func_00474368(moby, 1, -1);
        }
    } else {
        vars->position = vu0_add_w(vars->position, vu0_const_x(0x3C75C28F));
        vars->position = vu0_min_w(vars->position, vu0_const_x(0x3ECCCCCD));
    }
    width = vec_w(vars->position);
    switch (moby->state) {
    case 0: {
        MobyClassInfo *info;
        s32 flags;
        s32 found;

        point = vu0_add_xyz(vars->position, vars->velocity);
        flags = 1;
        info = moby_get_damage_vars_pal(moby->parent);
        if (info != 0 && info->f3F != 0) {
            flags = 0x800;
        }
        damage_record_init_pal(&damage, moby, flags, vars->damage, vars->velocity);
        damage.f1A = moby->class_id;
        found = trace(&vars->previous_position, &vars->position, 0x1000, moby->parent, &damage);
        if (found) {
            vu0_q end;
            f32 z;
            vu0_q normal = D_L01_00242480;

            if (math_atan2_pal(vec_z(normal), length_xy(normal)) < 0.43633232f) {
                z = vu0_lane_z(point);
                func_00476080(&z, vu0_lane_z(collision_hit_point), 0.5f);
                end = vu0_set_z(point, vu0_load_x(z));
            } else {
                end = collision_hit_point;
            }
            vars->position = end;
            vars->position = vu0_set_w(vars->position, vu0_w_float(width));
        } else {
            vars->position = point;
            vars->position = vu0_set_w(point, vu0_w_float(width));
        }
        break;
    }
    case 1:
        moby_delete_pal(moby);
        return;
    }
    source = vars->position;
    source = vu0_sub_z(source, vu0_float_x(vu0_load_f((f32 *)&vars->position + 3) * 0.5f));
    for (i = 0; i < 2; i++) {
        s32 inner = 0x202080;
        s32 outer = 0x2040DD;
        s32 life;
        u8 *p;
        u8 other = other_colour(vars);

        if (other) {
            inner = 0x208020;
            outer = 0x20DD40;
        }
        vector_random_speed_pal(&dir, 0.20000002f, 0.26000002f);
        if (vec_z(dir) < 0.0f) {
            dir = vu0_scale_z(dir, vu0_lit_x(-1.0f));
        }
        life = (s32)rand_range_signed_pal(2.0f, 5.0f);
        p = func_L00_0061AB40(&source, &dir, 8, inner, life, 0x7F, 0x7F, 6, rand_range_pal(0.6f, 1.0f) * 210000.0f, 2100.0f, 0.00584f);
        if (p != 0) {
            p[2] = *particle_texture_table.fD4;
        }
        life = (s32)rand_range_signed_pal(2.0f, 5.0f);
        p = func_L00_0061AB40(&source, &dir, 8, outer, life, 0x30, 0x30, 0, rand_range_pal(0.6f, 1.0f) * 210000.0f * 3.0f, 4200.0f, 0.00584f);
        if (p != 0) {
            p[2] = *particle_texture_table.fD4;
        }
    }
    callback_list_append_pal(&draw_callbacks, bolt_shot_draw_beam, moby);
}
