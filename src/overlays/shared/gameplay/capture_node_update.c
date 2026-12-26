/* cflags: -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 glow_alpha;
    s32 glow_step;
    s32 glow_level;
    f32 capture_fraction;
    u8 pad10[4];
    s16 f14;
    s16 hidden;
    f32 f18;
    f32 flash;
    s32 f20;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x6A - 0x36];
    u16 timer;
    u8 pad6C[0xAC - 0x6C];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    u8 pad00[0xA];
    s8 fA;
    u8 padB[0x23 - 0xB];
    s8 f23;
} Rules;

extern s32 game_frame_count;
extern Rules *match_rules;
extern s32 multiplayer_match_mode[1];
extern s32 draw_callbacks;
extern s32 draw_camera[2];
extern s32 current_zone_index[];

extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern s32 rand_int(s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern void capture_node_draw(Moby *);
extern s32 camera_test_segment_in_view(void *, vu0_q, vu0_q, f32, f32);

f32 capture_node_flash_fade_step = 0.01f;
s32 capture_node_counted_frame = 0xffffffff;
s32 capture_node_queued_count = 0;
s32 capture_node_always_draw = 0;

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ vu0_q up_axis(void) {
    vu0_q v[1];

    v[0] = vu0_rotated_axis();
    return v[0];
}

typedef struct {
    u8 set;
} Flag;

static __inline__ u8 in_sight(Vars *vars, vu0_q from, vu0_q to) {
    Flag seen;

    seen.set = 0;
    if (camera_test_segment_in_view(draw_camera, from, to, 128.0f, 2.25f) != -1) {
        seen.set = vars->hidden == 0;
    }
    return seen.set;
}

/* Runs a marker whose glow pulses: sets it up, lets its strength rise and fall, and queues its drawing when it is in sight. */
void capture_node_update(Moby *moby) {
    Vars *vars = moby->vars;

    if (multiplayer_match_mode[0] != 1 && current_zone_index[0] != 0) {
        return;
    }
    switch (moby->state) {
        case 0: {
            s32 level;

            moby->f30 = 0xFF;
            moby_set_state(moby, 1, -1);
            level = rand_int(1, 30);
            vars->glow_level = level;
            vars->glow_alpha = level << 24;
            vars->f20 = -1;
            vars->glow_step = 1;
            vars->capture_fraction = 0.0f;
            vars->f18 = 0.0f;
            vars->flash = 0.0f;
            vars->f14 = 0;
            euler_basis(moby, moby->angle);
            moby->flags |= 0x100;
            if (multiplayer_match_mode[0] == 1 && (match_rules->f23 != 0 || match_rules->fA != 0)) {
                vars->hidden = 1;
            } else {
                vars->hidden = 0;
            }
            break;
        }
        case 1: {
            vu0_q from;
            vu0_q to;

            if (vars->capture_fraction < 1.0f || multiplayer_match_mode[0] == 1) {
                if (moby->timer >= 45 || vars->glow_level >= 46) {
                    moby->timer = 0;
                    vars->glow_step = -vars->glow_step;
                }
            } else {
                if (vars->glow_level >= 16) {
                    vars->glow_step = -1;
                    moby->timer = 0;
                } else if (moby->timer >= 15) {
                    moby->timer = 0;
                    vars->glow_step = -vars->glow_step;
                }
                vars->glow_step = 0;
                vars->glow_level = 1;
            }
            vars->glow_level += vars->glow_step;
            if (vars->glow_level <= 0) {
                vars->glow_level = 1;
            }
            vars->glow_alpha = vars->glow_level << 24;
            if (vars->flash > 0.0f) {
                vars->flash = vars->flash - capture_node_flash_fade_step > 0.0f ? vars->flash - capture_node_flash_fade_step : 0.0f;
            } else if (vars->flash < 0.0f) {
                vars->flash = fmin_asm(vars->flash + capture_node_flash_fade_step, 0.0f);
            }
            if (game_frame_count != capture_node_counted_frame) {
                capture_node_counted_frame = game_frame_count;
                capture_node_queued_count = 0;
            }
            from = moby->position;
            to = vu0_add_xyz(from, vu0_scale_xyz(up_axis(), vu0_const_x(0x42700000)));
            if (capture_node_always_draw || (u8)in_sight(vars, from, to)) {
                capture_node_queued_count++;
                callback_list_append(&draw_callbacks, capture_node_draw, moby);
            }
            break;
        }
    }
    if (moby->timer < 0xFFFF) {
        moby->timer++;
    }
}
