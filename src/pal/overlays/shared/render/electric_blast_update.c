/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct ElectricBlastVars ElectricBlastVars;

typedef struct Moby {
    u8 pad0[0xC];
    f32 bounding_radius;
    vu0_q position;
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 mode_flags;
    u8 pad36[0x6A - 0x36];
    u16 state_frames;
    u8 pad6C[0xAC - 0x6C];
    ElectricBlastVars *pvars;
    u8 padB0[8];
    struct Moby *parent;
} Moby;

typedef struct {
    u8 pad0[0x26E4];
    s32 inventory;
} Hero;

struct ElectricBlastVars {
    u8 pad0[0x30];
    Moby *anchor_moby;
    u8 pad34[0xC];
    Hero *owner_hero;
    s32 f44;
    s32 light_index;
    u8 f4C;
    u8 f4D;
    u8 f4E;
    u8 f4F;
    Moby *targets[16];
};

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    s32 f0[14];
} Entry;

extern s32 blast_shell_draw_callbacks[2];
extern s32 draw_callbacks[2];
extern s32 D_221280[2];
extern vu0_q collision_hit_point[];
extern Moby *sphere_hit_mobys[];
extern u8 electric_blast_lightning_params[];
extern void moby_timed_attachment_update(Moby *, ElectricBlastVars *, s16, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern s32 ribbon_moby_request_spawn(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, Moby *, u32);
extern s32 timer_tick_pal(s32 *);
extern s32 timer_tick_byte(void *);
extern void point_light_remove(s32);
extern void moby_delete_pal(Moby *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern s32 moby_is_dead_or_excluded_pal(Moby *);
extern void moby_damage_queue_hit_pal(Moby *, Moby *, s32, vu0_q, vu0_q, f32);
extern vu0_q moby_get_random_surface_point(Moby *, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, void *);
extern Entry *func_L00_00705200(s32);
extern void camera_overlay_quad_draw(Moby *);
extern void blast_shells_draw(Moby *);
extern void moby_ground_lightning_update(void *, Moby *, void *, void *, s32, s32, u32, s32);
extern void effect_spawn_streak_burst(void *, vu0_q *, vu0_q *, vu0_q *, s32, f32, f32, f32, f32, s32, s32, f32);
extern void effect_spawn_spinning_sprites(void *, vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 point_light_add_dynamic_pal(vu0_q *, f32, u32, f32);

/* A flat vector of a length at an angle. */
static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(sc[1] * length, sc[0] * length), vu0_pair_const_q(0, 0));
}

/* Lifts a point. */
static __inline__ void raise(vu0_q *point, f32 height) {
    *point = vu0_add_z(*point, vu0_float_x(height));
}

/* Runs an electric blast: it waits, picks up to 16 objects around it, then sends an arc to each of them that hurts it, and
 * arcs without a target to the ground round the object it hangs on. place is read before it is set, as on the disc: only
 * its w is left. The disc copies the weapon's entry and does not use it. */
void electric_blast_update(Moby *moby) {
    ElectricBlastVars *vars = moby->pvars;
    s32 i;

    callback_list_append_pal(blast_shell_draw_callbacks, blast_shells_draw, moby);
    if (vars->f4C) {
        moby_timed_attachment_update(moby, vars, -1, moby->state, 0);
    }
    if (timer_tick_pal(&vars->f44)) {
        if (vars->light_index >= 0) {
            point_light_remove(vars->light_index);
            vars->light_index = -1;
        }
        moby_delete_pal(moby);
        return;
    }
    switch (moby->state) {
    case 1: {
        f32 range;
        s32 extra;
        s32 n;
        s32 count;

        if (vars->f4C) {
            vars->light_index = point_light_add_dynamic_pal(&moby->position, 12.0f, 0x80804020, 1.0f);
            sound_play_moby_pal(1, 0, moby);
        }
        range = 12.0f;
        extra = alpha_mod_installed_count(vars->owner_hero->inventory, vars->f4F, 5);
        if (extra > 0) {
            range += extra;
        }
        n = coll_test_sphere(&moby->position, range, 1, moby, 0);
        count = 0;
        for (i = 0; i < n; i++) {
            if (sphere_hit_mobys[i]->mode_flags & 0x4000) {
                if (count < 16) {
                    vars->targets[count] = sphere_hit_mobys[i];
                    count++;
                } else {
                    vars->targets[rand_int_pal(0, 15)] = sphere_hit_mobys[i];
                }
            }
        }
        moby->state++;
        break;
    }
    case 2:
        if (vars->f4C) {
            Entry entry = *func_L00_00705200(2);
            f32 damage = weapon_get_level_value(vars->owner_hero->inventory, vars->f4F, 0, 1) * 0.5f;
            Vector from;
            Vector still;
            vu0_q xy, way;

            xy = vu0_xy_const(0, 0);
            still.q = vu0_join(xy, vu0_z_const(0));
            for (i = 0; i < 16; i++) {
                if (vars->targets[i]) {
                    Vector to;

                    from.q = vars->anchor_moby ? moby_get_random_surface_point(vars->anchor_moby, -1) : moby->position;
                    to.q = moby_get_random_surface_point(vars->targets[i], -1);
                    effect_spawn_streak_burst(D_221280, &from.q, &still.q, 0, 4, 5.0f, 15.0f, 5.0f, 15.0f, 20, 30, 20.0f);
                    effect_spawn_streak_burst(D_221280, &to.q, &still.q, 0, 4, 5.0f, 15.0f, 5.0f, 15.0f, 20, 30, 20.0f);
                    ribbon_moby_request_spawn(D_221280, &from.q, &to.q, vars->f44, 4, 1, electric_blast_lightning_params, 0, vars->targets[i], 0x80804020);
                    way = vu0_resize_copy_own(0.20000002f, vu0_sub_xyz(to.q, from.q));
                    moby_damage_queue_hit_pal(vars->targets[i], moby->parent, 0x20800, vars->targets[i]->position, way, damage);
                } else if (!moby_is_dead_or_excluded_pal(vars->anchor_moby)) {
                    Vector point;
                    Vector place;
                    f32 angle;

                    point.q = vars->anchor_moby->position;
                    raise(&point.q, vars->anchor_moby->bounding_radius * 0.001953125f);
                    angle = rand_angle_pal();
                    way = at_angle(angle, rand_range_pal(6.0f, 12.0f));
                    place.q = vu0_set_xyz(place.q, way);
                    place.q = vu0_set_z(place.q, vu0_float_x(-vars->anchor_moby->bounding_radius * 0.001953125f));
                    place.q = vu0_scale_xyz(place.q, vu0_lit_x(2.0f));
                    place.q = vu0_add_xyz(place.q, point.q);
                    if (coll_test_line(&point.q, &place.q, 2, 0, 0)) {
                        Vector start;
                        Vector end;

                        start.q = moby_get_random_surface_point(vars->anchor_moby, -1);
                        end.q = collision_hit_point[0];
                        effect_spawn_streak_burst(D_221280, &start.q, &still.q, 0, 4, 5.0f, 15.0f, 5.0f, 15.0f, 20, 30, 20.0f);
                        effect_spawn_spinning_sprites(D_221280, &end.q, 0, 0, 2, 50, 80, 5.0f, 7.5f, 5.0f, 7.5f, 0.06f, 0.22f, 15.6f);
                        ribbon_moby_request_spawn(D_221280, &start.q, &end.q, vars->f44 * 0.5f, 2, 1, electric_blast_lightning_params, 0, 0, 0x80804020);
                    }
                }
            }
        } else {
            moby_ground_lightning_update(D_221280, moby, &vars->f4D, electric_blast_lightning_params, vars->f44, vars->f44, 0x80804020, 0);
        }
        moby->state++;
        break;
    case 3:
        if (moby->state_frames >= 5) {
            if (vars->f4C) {
                vars->f4E = 8;
            }
            moby->state++;
        }
        break;
    }
    if (vars->f4E) {
        callback_list_append_pal(draw_callbacks, camera_overlay_quad_draw, moby);
    }
    timer_tick_byte(&vars->f4E);
    moby->state_frames++;
}
