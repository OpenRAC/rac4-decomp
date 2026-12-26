/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x104];
    Moby *head;
    u8 pad108[0x1BC - 0x108];
    s32 view;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
};

typedef struct {
    u8 pad0[0xF0];
    vu0_q eye;
    u8 pad100[0x22F0 - 0x100];
    Moby *weapon_moby;
    u8 pad22F4[0x2340 - 0x22F4];
    Moby *f2340;
    u8 pad2344[0x2EF0 - 0x2344];
    Moby *moby;
} Player;

extern u8 *D_00222418;
extern Player *hero_list[];

extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void moby_preview_reset(void);
extern void font_set_color_codes_level(s8);
extern void func_L00_005C8448(s32);
extern void memcard_screen_set_reply_level(s32);
extern void extra_view_set_camera(f32 *, f32 *);
extern s32 extra_view_add_moby(Moby *, s32);
extern void control_boss_beam_draw(Moby *);

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

static __inline__ void set_point(f32 *point, vu0_q at) {
    point[0] = vec_x(at);
    point[1] = vec_y(at);
    point[2] = vec_z(at);
    point[3] = 1.0f;
}

static __inline__ vu0_q in_front_of(Player **who, const vu0_q *way, f32 distance) {
    vu0_q step = vu0_resize_at(way, distance);

    return vu0_sub_xyz((*who)->eye, step);
}

/* Sets an extra camera shot of the boss, from beside the head it holds or from in front of the
   player, chosen by pvars+0x1BC, then queues the beam drawing. */
void control_boss_closeup_camera(Moby *moby) {
    Vars *vars = moby->vars;
    f32 point[4];
    vu0_q place;

    if (moby->state == 12 || vars->view == 0) {
        return;
    }
    if (vars->view == 3) {
        vu0_q at;

        moby_preview_reset();
        font_set_color_codes_level(1);
        extra_view_add_moby(vars->head, 1);
        func_L00_005C8448(0x404040);
        memcard_screen_set_reply_level(0);
        place = vars->head->pos;
        at = vu0_add_xyz(vu0_add_xyz(place, vu0_scale_xyz(vars->head->basis[0], vu0_const_x(0x40333333))),
                         vu0_scale_xyz(vars->head->basis[2], vu0_const_x(0x3F99999A)));
        {
            f32 angles[4];
            vu0_q way;

            set_point(point, at);
            angles[0] = 0.0f;
            angles[1] = 0.0f;
            way = vars->head->basis[0];
            angles[2] = angle_add(3.1415927f, math_atan2(vec_x(way), vec_y(way)));
            angles[3] = 1.0f;
            extra_view_set_camera(point, angles);
        }
    } else if (vars->view == 2) {
        vu0_q at;
        vu0_q step;
        f32 distance;

        moby_preview_reset();
        font_set_color_codes_level(1);
        extra_view_add_moby(hero_list[0]->moby, 1);
        extra_view_add_moby(hero_list[0]->weapon_moby, 1);
        extra_view_add_moby(hero_list[0]->f2340, 1);
        func_L00_005C8448(0x404040);
        memcard_screen_set_reply_level(0);
        place = moby->pos;
        step = vu0_sub_xyz(hero_list[0]->eye, place);
        distance = length_of(step) * 0.5f;
        at = in_front_of(hero_list, &step, distance < 2.5f ? distance : 2.5f);
        {
            f32 angles[4];
            vu0_q to;

            set_point(point, at);
            angles[0] = 0.0f;
            angles[1] = -math_atan2(length_xy(vu0_sub_xyz(at, hero_list[0]->eye)), vu0_lane_z(hero_list[0]->eye) - vec_z(at));
            to = hero_list[0]->eye;
            angles[2] = math_atan2(vec_x(to) - vec_x(at), vec_y(to) - vec_y(at));
            angles[3] = 1.0f;
            extra_view_set_camera(point, angles);
        }
    }
    callback_list_append(&D_00222418, control_boss_beam_draw, moby);
}
