/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 route_trooper_is_released_corpse(u8 *);
extern void moby_joint_modifier_drive(void *, void *, s32, f32, f32);
extern s32 moby_motion_update(u8 *);
extern s32 draw_callback_queue_add(s32, s32, s32);
extern void route_trooper_paint_tactical_map(void);
extern void int_move_toward(void *, s32, s32);
extern void moby_pack_render_fields_pal(void *, u32, s32, s32, s32);
extern void moby_apply_neutral_light(u8 *);

/* Per-frame finish for a trooper that is not destroyed: updates its three joints and movement,
   and while the spawn counter at vars+0x686 is below 255 scales its axes by it, so it grows in
   with a tint. */
void route_trooper_post_update(u8 *moby) {
    u8 *vars;
    s32 fade;

    if (route_trooper_is_released_corpse(moby) == 0) {
        vars = *(u8 **)(moby + 0xAC);
        moby_joint_modifier_drive(moby, vars + 0x490, 0, 0.0432f, 0.43200004f);
        moby_joint_modifier_drive(moby, vars + 0x510, 1, 0.0432f, 0.43200004f);
        moby_joint_modifier_drive(moby, vars + 0x590, 3, 0.0432f, 0.43200004f);
        moby_motion_update(moby);
        if (vars[0x482] == 0) {
            draw_callback_queue_add((s32)route_trooper_paint_tactical_map, (s32)moby, 0);
        }
        if (vars[0x686] != 0) {
            fade = vars[0x686];
            int_move_toward(&fade, 0xFF, 4);

            if ((vars[0x686] = *(u8 *)&fade) < 0xFF) {
                vu0_q axis_x = *(vu0_q *)(moby + 0xC0);
                vu0_q axis_y = *(vu0_q *)(moby + 0xD0);
                vu0_q scale = vu0_float_x((f32)fade / 255.0f);
                axis_x = vu0_scale_xyz(axis_x, scale);
                axis_y = vu0_scale_xyz(axis_y, scale);
                *(vu0_q *)(moby + 0xC0) = axis_x;
                *(vu0_q *)(moby + 0xD0) = axis_y;
            }
            moby_pack_render_fields_pal(moby, 0xFF209010, 0xF, 0xF, 0);
            moby[0x23] = 0x46 - (fade >> 3);
            *(u16 *)(moby + 0x36) |= 8;
        }
        if (*(s16 *)(moby + 0xBC) == 0x2468) {
            moby_apply_neutral_light(moby);
        }
    }
}
