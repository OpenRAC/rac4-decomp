/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
extern int camera_test_sphere(vu0_q, f32, f32 *);
extern void joint_layer_update(u8 *, u8 *, s32, f32, f32);
extern f32 angle_sub_pal(f32, f32);

/* Feeds the object's five joint records to the joint routine when its sphere is visible to the
   camera, turning them by the linked moby's yaw; probably poses the joints of a node marker. */
void node_marker_update_joints(u8 *moby)
{
    s32 i;
    u8 *pvars;
    vu0_q radius = vu0_w_const(0x4060);
    if (camera_test_sphere(vu0_set_w(*(vu0_q *)(moby+0x10), radius), 16.0f, NULL) == -1)
        return;
    pvars = *(u8 **)(moby+0xAC);
    if (*(u8 **)(pvars+12))
        *(f32 *)(pvars+0x90) = *(f32 *)(*(u8 **)(pvars+12)+0xF8);
    joint_layer_update(moby, pvars+0x30, 0, 1.0f, 1.0f);
    for (i=0; i<4; i++) {
        if (*(u8 **)(pvars+12))
            *(f32 *)(pvars+(i<<7)+0x110) = angle_sub_pal(6.28318548f, *(f32 *)(*(u8 **)(pvars+12)+0xF8));
        joint_layer_update(moby, pvars+((i<<7)+0xB0), i+1, 1.0f, 1.0f);
    }
    moby[0x55] = (moby[0x55] & 0x7F) | 0x20;
}
