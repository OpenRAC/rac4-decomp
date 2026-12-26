/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Angles;

typedef struct {
    u8 pad0[8];
    void *(*pick_target)(void *, f32 *);
    u8 padC[4];
    Angles (*get_aim_angles)(void *, f32 *);
    s32 (*should_fire)(void *);
    Angles (*get_missile_angles)(void *, f32 *);
} Info;

typedef struct {
    u8 pad0[0x22C];
    f32 heading;
    f32 pitch;
    f32 heading_speed;
    f32 pitch_speed;
    u8 pad23C[0x254 - 0x23C];
    void *owner;
    f32 missile_yaw;
    f32 missile_pitch;
    f32 missile_yaw_speed;
    f32 missile_pitch_speed;
} Aim;

typedef struct {
    u8 pad0[0x20];
} Moby;

extern f32 math_atan2(f32, f32);
extern void moby_get_aim_point(void *, vu0_q *, s32);
extern Info *turret_get_target_interface(Moby *);
extern void turret_approach_aim(Moby *, Aim *, Angles *, f32 *, f32 *, f32 *, f32 *, s32, f32);
extern vu0_q turret_get_mount_point(Moby *);

/* The length of v seen from above. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Lets the class behind a weapon mount aim it: at the target that the class picks or by its own angles, then its second
   set of angles, which follows the first when the class has none. Returns what the class's fire test says. */
s32 turret_aim_mount(Moby *self, Aim *aim) {
    Info *info;
    void *target;
    Angles angles;
    f32 scale;
    s32 result = 0;

    if (aim->owner == NULL) {
        return 0;
    }
    info = turret_get_target_interface(self);
    scale = 1.0f;
    target = NULL;
    if (info->pick_target != NULL) {
        target = info->pick_target(aim->owner, &scale);
    }
    if (target != NULL) {
        vu0_q flat;
        vu0_q way;

        moby_get_aim_point(target, &flat, 0);
        way = turret_get_mount_point(self);
        angles.f[0] = 0.0f;
        way = vu0_sub_xyz(flat, way);
        angles.f[1] = -math_atan2(flat_length(way), vec_z(way));
        angles.f[2] = math_atan2(vec_x(way), vec_y(way));
        turret_approach_aim(self, aim, &angles, &aim->heading, &aim->heading_speed, &aim->pitch, &aim->pitch_speed, 1, scale);
    } else if (info->get_aim_angles != NULL) {
        scale = 1.0f;
        angles.q = info->get_aim_angles(aim->owner, &scale).q;
        turret_approach_aim(self, aim, &angles, &aim->heading, &aim->heading_speed, &aim->pitch, &aim->pitch_speed, 1, scale);
    }
    if (info->get_missile_angles != NULL) {
        scale = 1.0f;
        angles.q = info->get_missile_angles(aim->owner, &scale).q;
        turret_approach_aim(self, aim, &angles, &aim->missile_yaw, &aim->missile_yaw_speed, &aim->missile_pitch, &aim->missile_pitch_speed, 0, scale);
    } else {
        aim->missile_yaw = aim->heading;
        aim->missile_pitch = aim->pitch;
        aim->missile_yaw_speed = aim->heading_speed;
        aim->missile_pitch_speed = aim->pitch_speed;
    }
    if (info->should_fire != NULL) {
        result = info->should_fire(aim->owner);
    }
    return result;
}
