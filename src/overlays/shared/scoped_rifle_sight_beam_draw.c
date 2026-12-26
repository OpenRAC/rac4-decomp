/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x14];
    struct Class *class_;
    u8 pad18[0x25B4];
    s32 state;
    u8 pad25D0[0x9D];
    u8 is_local;
} Player;

struct Class {
    u8 pad00[0x4C];
    s32 (*kind)(Player *);
};

typedef struct {
    u8 pad00[0x40];
    Player *player;
    u8 pad44[0x1C];
    u8 active;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern s32 current_view;
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    f32 (*texcoords)[2];
} quad_colors;
extern u8 strip_texcoord_sets[];
extern vu0_q camera_position;
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern void moby_draw_joint_arcs(Moby *);

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Puts the four corners of a flat streak between two points that faces the camera, and draws it. */
static __inline__ void draw_corners(const vu0_q *from_, const vu0_q *to_, f32 width, f32 height) {
    vu0_q saved[2];
    vu0_q eye = vu0_sub_xyz(camera_position, *from_);
    vu0_q along = vu0_sub_xyz(*to_, *from_);
    vu0_q lift, side, near_side, far_side, t;

    t = vu0_cross_xyz(along, eye, along);
    t = vu0_resize_in(t, width, saved);
    side = t;
    set_vec(&t, &eye);
    lift = vu0_resize_copy_in(t, -height, saved);
    t = side;
    t = vu0_add_xyz(t, lift);
    near_side = t;
    far_side = vu0_sub_xyz(lift, side);
    quad_corners[0] = vu0_add_xyz(*from_, near_side);
    quad_corners[1] = vu0_add_xyz(*from_, far_side);
    quad_corners[2] = vu0_add_xyz(*to_, near_side);
    quad_corners[3] = vu0_add_xyz(*to_, far_side);
    draw_buffers_submit_quad(&quad_corners, 1);
}

/* Draws a flat streak of one colour between two points that faces the camera. */
static __inline__ void draw_plain(vu0_q from, vu0_q to, s32 color, s32 texture, f32 width) {
    if (color >> 24 == 0) {
        return;
    }
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
    gs_set_texture(&quad_corners, texture);
    gs_set_blend_mode(&quad_corners, 2, 1, 1);
    copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
    draw_corners(&from, &to, width, 0.0f);
}

/* Whether a player is in the state that hides the band. */
static __inline__ s32 in_state(Player *player) {
    return player != 0 && player->state == 0x1D;
}

/* Draws a camera-facing band between two points of a moby, unless its player is in a state that hides it. */
void scoped_rifle_sight_beam_draw(Moby *moby) {
    Vars *vars = moby->vars;
    Player *player = vars->player;
    vu0_q from, to;

    if (vars->active) {
        if ((u8)in_state(player) && player->is_local != 0 && player->class_->kind(player) == current_view) {
            return;
        }
        moby_joint_world_position(moby, 0, &from);
        moby_joint_world_position(moby, 1, &to);
        draw_plain(from, to, 0x4F005DFF, 0x10, 0.1f);
        moby_draw_joint_arcs(moby);
    }
}
