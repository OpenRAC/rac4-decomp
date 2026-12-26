/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern void moby_joint_world_matrix(u8 *, s32, vu0_q *);
extern void moby_update_bounds(u8 *);
extern void moby_get_rgb(u8 *, s32 *, s32 *, s32 *);
extern void moby_set_rgb(u8 *, s32, s32, s32);
extern void matrix_normalize_columns(u8 *);
extern void moby_recenter_bounds(u8 *);

static inline void copy3(vu0_q *d, vu0_q *s) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; }

/* Put a held object on a joint of its owner: position and axes, with flags 1, 2 and 4 negating an axis. */
void moby_attach_to_joint(u8 *owner, u8 *held, s32 joint, s32 flags) {
    vu0_q joint_matrix[4];
    s32 red;
    s32 green;
    s32 blue;

    moby_joint_world_matrix(owner, joint, joint_matrix);
    *(vu0_q *)(held + 0x10) = joint_matrix[3];
    if (flags & 1) {
        joint_matrix[0] = vu0_scale_xyz(joint_matrix[0], vu0_const_x(0xBF800000));
    }
    if (flags & 2) {
        joint_matrix[1] = vu0_scale_xyz(joint_matrix[1], vu0_const_x(0xBF800000));
    }
    if (flags & 4) {
        joint_matrix[2] = vu0_scale_xyz(joint_matrix[2], vu0_const_x(0xBF800000));
    }
    if (!(*(u16 *)(held + 0x34) & 4)) {
        moby_update_bounds(held);
    }
    copy3(((vu0_q *)(held + 0xC0)), joint_matrix); moby_get_rgb(owner, &red, &green, &blue);
    moby_set_rgb(held, red, green, blue);
    matrix_normalize_columns(held + 0xC0);
    moby_recenter_bounds(held);
    if (*(u16 *)(owner + 0x34) & 1) {
        *(u16 *)(held + 0x34) |= 0x41;
    } else {
        *(u16 *)(held + 0x34) &= ~0x41;
    }
    *(u16 *)(held + 0x34) |= 6;
}
