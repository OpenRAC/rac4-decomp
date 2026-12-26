/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u32 w0;
    u32 w1;
    u32 w2;
    u32 w3;
} Tag;

typedef struct {
    s32 count;
    s32 closed;
} Caster;

typedef struct {
    u8 pad0[0x150];
    u16 width;
    u16 height;
} Display;

extern u32 *display_list_cursor;
extern u64 shadow_volume_gif_packet[];
extern u8 shadow_volume_setup_packet[];
extern u8 display_settings[];
extern s32 shadow_volume_screen_offset[2];
extern u8 screen_mirror_enabled;
extern u8 shadow_volume_points[8];
s32 shadow_volume_front_color = 0x7F8080FF;
extern s32 shadow_volume_back_color;

extern void gs_draw_screen_columns(void);
extern void screen_fill_color_blended(s32, s32);
extern void shadow_setup_matrices(void);
extern void shadow_setup_caster(Caster *);
extern s32 shadow_capsule_outline(u8 *);
extern vu0_q shadow_points_project_to_plane(u8 *, s32);
extern void shadow_points_plane_distances(u8 *, s32);
extern s32 view_classify_sphere(vu0_q *, f32);
extern s32 shadow_corners_clip_test(s32);
extern void shadow_corners_project_scaled(s32);
extern void shadow_corners_project(s32);
extern void shadow_volume_get_point_sides(s32);
extern void shadow_volume_get_cap_facing(void);
extern void shadow_volume_draw_prism(s32, s32, s32, s32);
extern void shadow_volume_draw_near_cap(s32, s32, s32);
extern void shadow_volume_add_shape(s32, s32, void *, s32);

/* Writes the size of the packet into its opening tag, or drops the tag when nothing followed it. */
static __inline__ void end_packet(u32 *start) {
    s32 n = ((display_list_cursor - start) >> 2) - 1;

    if (n > 0) {
        start[0] = 0x10000000 | n;
        start[2] = 0;
        start[3] = n | 0x50000000;
    } else {
        display_list_cursor = start;
    }
}

/* Draws the shadow volumes of each caster's shapes into the packet, after setting up the draw
   area and the screen offset. */
void shadow_volumes_draw(u8 *next, s32 a1, s32 a2, s32 first, s32 last) {
    u32 *tag;
    s32 front, back;
    Caster *caster;
    s32 i;
    s32 n;
    s32 closed;
    f32 x, y;

    if (first != 0) {
        gs_draw_screen_columns();
    }
    caster = (Caster *)next;
    display_list_cursor[0] = 0x30000007;
    display_list_cursor[1] = (u32)shadow_volume_gif_packet;
    display_list_cursor[2] = 0x13000000;
    display_list_cursor[3] = 0x50000007;
    display_list_cursor += 4;
    display_list_cursor[0] = 0x30000003;
    display_list_cursor[1] = (u32)shadow_volume_setup_packet;
    display_list_cursor[2] = 0x13000000;
    display_list_cursor[3] = 0x50000003;
    x = ((s16)((Display *)display_settings)->width >> 1) - 2047.5f;
    y = ((s16)((Display *)display_settings)->height >> 1) - 2047.5f;
    display_list_cursor += 4;
    tag = display_list_cursor;
    *(vu0_q *)shadow_volume_screen_offset = vu0_set_xy(*(vu0_q *)shadow_volume_screen_offset, vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0)));
    display_list_cursor += 4;
    if (screen_mirror_enabled != 0) {
        front = 0;
        back = 1;
    } else {
        front = 1;
        back = 0;
    }
    shadow_setup_matrices();
    while (caster->count != 0) {
        next += 0x30;
        shadow_setup_caster(caster);
        for (i = 0; i < caster->count; i++) {
            closed = caster->closed;
            n = shadow_capsule_outline(next);
            next += 0x30;
            if (n < 4) {
                continue;
            }
            if (closed != 0) {
                vu0_q point = shadow_points_project_to_plane(shadow_volume_points, n);
                s32 side = view_classify_sphere(&point, 1.0e20f);

                if (side == -1) {
                    continue;
                }
                if (side == 1) {
                    closed = 0;
                }
            } else {
                shadow_points_plane_distances(shadow_volume_points, n);
            }
            if (closed != 0) {
                s32 mask = shadow_corners_clip_test(n);

                if (mask & 0xC00) {
                    continue;
                }
                if ((mask & 0x3C0) && !(mask & 0x20)) {
                    continue;
                }
                closed = mask & 0x3F;
                if (closed == 0) {
                    shadow_corners_project_scaled(n);
                }
            } else {
                shadow_corners_project(n);
            }
            if (closed != 0) {
                s32 flag;

                n--;
                flag = last == 0;
                shadow_volume_get_point_sides(n);
                shadow_volume_draw_prism(front, n, shadow_volume_front_color, flag);
                if (closed & 0x20) {
                    shadow_volume_draw_near_cap(shadow_volume_front_color, n, flag);
                }
                shadow_volume_draw_prism(back, n, shadow_volume_back_color, flag);
            } else {
                shadow_volume_get_cap_facing();
                n--;
                shadow_volume_add_shape(front, n, shadow_volume_front_color, last == 0);
                shadow_volume_add_shape(back, n, shadow_volume_back_color, last == 0);
            }
        }
        caster = (Caster *)next;
    }
    end_packet(tag);
    screen_fill_color_blended(a1, a2);
}
