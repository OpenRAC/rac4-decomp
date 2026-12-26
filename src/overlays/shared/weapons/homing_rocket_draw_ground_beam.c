/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x26E4];
    s32 inventory;
} Hero;
typedef struct {
    u8 pad0[0x20];
    vu0_q end;
    u8 pad30[0x98 - 0x30];
    Hero *hero;
} Vars;
typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    void *texcoords;
} quad_colors;
extern vu0_q camera_position;
extern u8 strip_texcoord_sets[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 weapon_get_level(s32, s32);

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws the beam of an object as a camera-facing quad from its joint 1 to the end point in its
   pvars. The colors change once the owner's value for item 10 (probably the weapon level) is 9
   or more. */
void homing_rocket_draw_ground_beam(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q point;

    if (vars) {
        u32 near, far;
        vu0_q from, end, side, wide;
        vu0_q saved[2];

        moby_joint_world_position(moby, 1, &point);
        near = 0xFF0000FF;
        if (weapon_get_level(vars->hero->inventory, 10) >= 9) {
            near = 0xFFAF0000;
        }
        far = 0xFF002FFF;
        if (weapon_get_level(vars->hero->inventory, 10) >= 9) {
            far = 0xFFFF2F00;
        }
        gs_set_texture(&quad_corners, 0x16);
        gs_set_blend_mode(&quad_corners, 1, 1, 1);
        quad_colors.colors[0] = near;
        quad_colors.colors[1] = near;
        quad_colors.colors[2] = far;
        quad_colors.colors[3] = far;
        copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
        end = vars->end;
        from = point;
        {
            vu0_q view = vu0_sub_xyz(camera_position, from);
            vu0_q along = vu0_sub_xyz(end, from);
            side = vu0_cross_xyz(along, view, along);
        }
        wide = vu0_resize_in(side, 0.05f, saved);
        set_vec(&side, &wide);
        quad_corners[0] = vu0_add_xyz(from, side);
        wide = vu0_scale_xyz(wide, vu0_const_x(0x40000000));
        quad_corners[1] = vu0_sub_xyz(from, side);
        quad_corners[2] = vu0_add_xyz(end, wide);
        quad_corners[3] = vu0_sub_xyz(end, wide);
        draw_buffers_submit_quad(&quad_corners, 1);
    }
}
