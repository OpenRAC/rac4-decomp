/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
/* Regional port of the matching PAL L41_003E3A48.c, with its US bindings. */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
extern s32 team_base_can_accept(u8 *);
extern int camera_test_sphere(vu0_q, f32, f32 *);
extern f32 angle_add(f32, f32);
extern f32 angle_wrap_floor(f32);
extern void joint_layer_update(u8 *, u8 *, s32, f32, f32);
extern f32 angle_sub(f32, f32);

/* Updates a moby with four sub-parts: tells the linked moby whether it is inactive and, while
   the moby is visible to a camera, turns the whole assembly by 0.75 degrees per call when active
   and updates the part transforms. */
void team_base_update_assembly(u8 *moby)
{
    s32 active = team_base_can_accept(moby);
    u8 *pvars = *(u8 **)(moby + 0xAC);
    u8 *linked_moby = *(u8 **)(pvars + 0x10);
    f32 angle;
    s32 i;
    if (linked_moby) {
        u8 *linked_pvars = *(u8 **)(linked_moby + 0xAC);
        if (linked_pvars) {
            if (active) *(u16 *)(linked_pvars + 0x14) = 0;
            else *(u16 *)(linked_pvars + 0x14) = 1;
        }
    }
    if (camera_test_sphere(vu0_set_w(*(vu0_q *)(moby + 0x10), vu0_w_const(0x4060)), 16.0f, NULL) == -1)
        return;
    if (active)
        *(f32 *)(pvars + 0x18) = angle_wrap_floor(angle_add(*(f32 *)(pvars + 0x18), 0.01308997068554163f));
    *(f32 *)(pvars + 0x80) = *(f32 *)(pvars + 0x18);
    joint_layer_update(moby, pvars + 0x20, 0, 1.0f, 1.0f);
    angle = angle_sub(6.28318548f, *(f32 *)(pvars + 0x18));
    for (i = 0; i < 4; i++) {
        *(f32 *)(pvars + (i << 7) + 0x100) = angle;
        joint_layer_update(moby, pvars + ((i << 7) + 0xA0), i + 1, 1.0f, 1.0f);
    }
    moby[0x55] = (moby[0x55] & 0x7F) | 0x20;
}
