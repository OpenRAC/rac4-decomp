/* Ported from func_L01_003F2B58 in OpenRAC rac3-decomp (src/levels/shared/L01_003F29F8.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 camera_volume_slots[];
extern void func_0059B0F0(void *, s32, s32, f32, f32, f32, f32);

typedef struct {
    f32 distance;       /* each float is -1 while unset */
    f32 height;
    f32 look_height;
    f32 tilt;
    f32 fov;
    f32 drag;
    u8 stiff_look;
    u8 stiff_look2;
    s16 stick_lock;     /* 1 both axes, 2 the yaw, 3 the pitch */
    u8 priority;
    u8 in_use;
    u8 steer;
    u8 steer_when_idle;
    f32 direction[4];
    s16 idle_count;
    s16 idle_frames;
    s32 steer_speed;    /* degrees a frame */
    s32 lifetime;       /* frames, -1 for ever */
    s32 no_mode4;
} CameraVolume;

typedef struct {
    u8 pad[0x100];
    f32 right_x;
    f32 right_y;
} PadState;

extern s32 active_camera_volumes[2];
extern PadState *first_player_pad;
extern void camera_follow_override_distance(s32 player, s32 both, f32 distance, f32 gain);
extern void camera_follow_disable_approach(s32 player);
extern void camera_follow_override_height(s32 player, f32 height, f32 gain);
extern void camera_follow_override_tilt(s32 player, f32 tilt);
extern void func_L00_0058E040(s32 player, s32 flag, f32 look_height, f32 gain);
extern void camera_set_arm_blend(s32 player, f32 drag);
extern void func_L00_0058E2F8(s32 player, s32 axes);
extern void camera_block_look(s32 player);
extern void func_L00_0058E0E8(s32 player, s32 a);
extern void camera_follow_enable_look_blend(s32 player);
extern void camera_follow_set_look_rise_spring(s32 player, f32 spring, f32 damping);
extern void camera_follow_set_look_spring(s32 player, f32 spring, f32 damping);
extern void camera_follow_steer_to_direction(s32 player, f32 *direction, f32 speed, f32 a);
extern s32 func_005BC9B8(s16 *count);

/* func_L01_003F2B58: picks the player's active camera volume (the in-use slot with the
   highest priority, counting down lifetimes) and applies its overrides. */
s32 camera_volumes_update(s32 player) {
    CameraVolume *v;
    s32 best_priority = -1;
    s32 best = -1;
    s32 i;
    s32 old;

    for (i = 0; i < 32; i++) {
        if (((CameraVolume *)(camera_volume_slots + (player << 11)))[i].in_use) {
            v = &((CameraVolume *)(camera_volume_slots + (player << 11)))[i];
            if (v->lifetime != 0 && --v->lifetime == 0) {
                camera_volume_remove((void *)player, (u8 *)v);
            } else if (best_priority < v->priority) {
                best_priority = v->priority;
                best = i;
            }
        }
    }
    if (best >= 0) {
        old = active_camera_volumes[player];
        /* leaving a slot that set the field of view for one that doesn't: back to 1.11 */
        if (old >= 0 && best != old &&
            ((CameraVolume *)(camera_volume_slots + (player << 11)))[old].fov >= 0.0f &&
            ((CameraVolume *)(camera_volume_slots + (player << 11)))[best].fov < 0.0f) {
            func_0059B0F0((void *)player, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
        }
    }
    active_camera_volumes[player] = best;
    if (best >= 0) {
        v = &((CameraVolume *)(camera_volume_slots + (player << 11)))[best];
        if (v->distance >= 0.0f) {
            camera_follow_override_distance(player, 0, v->distance, 0.001f);
            /* outside 4.64-6 u the push-back is off */
            if (v->distance < 4.64f || v->distance > 6.0f) {
                camera_follow_disable_approach(player);
            }
        }
        if (v->height >= 0.0f) {
            camera_follow_override_height(player, v->height, 0.001f);
        }
        if (__builtin_fabsf(v->tilt + 1.0f) > 0.001f) { /* set: not -1 */
            camera_follow_override_tilt(player, v->tilt);
        }
        if (v->look_height >= 0.0f) {
            func_L00_0058E040(player, 0, v->look_height, 0.005f);
        }
        if (v->drag >= 0.0f) {
            camera_set_arm_blend(player, v->drag);
        }
        if (v->stick_lock != 0) {
            if (v->stick_lock == 1) {
                func_L00_0058E2F8(player, -1);
            } else if (v->stick_lock == 2) {
                func_L00_0058E2F8(player, 1);
            } else if (v->stick_lock == 3) {
                func_L00_0058E2F8(player, 2);
            }
        }
        if (v->no_mode4) {
            camera_block_look(player);
        }
        if (v->stiff_look) {
            camera_follow_disable_approach(player);
            func_L00_0058E0E8(player, 0);
            camera_follow_enable_look_blend(player);
            camera_follow_set_look_rise_spring(player, 0.01f, 0.2f);
            camera_follow_set_look_spring(player, 0.03f, 0.2f);
        }
        if (v->stiff_look2) {
            camera_follow_enable_look_blend(player);
            camera_follow_set_look_spring(player, 0.03f, 0.2f);
            camera_follow_set_look_rise_spring(player, 0.0075f, 0.2f);
        }
        if (v->fov >= 0.0f) {
            func_0059B0F0((void *)player, 0, 3, v->fov, 0.005f, 0.2f, 0.0f);
        }
        if (v->steer > 0.0f) {
            camera_follow_steer_to_direction(player, v->direction, v->steer_speed * 0.017453292f /* degrees to radians */, 0.0f);
        }
        if (v->steer_when_idle > 0.0f) {
            if (func_005BC9B8(&v->idle_count)) {
                camera_follow_steer_to_direction(player, v->direction, v->steer_speed * 0.017453292f, 0.0f);
            }
            if (__builtin_fabsf(first_player_pad->right_x) > 0.01f || __builtin_fabsf(first_player_pad->right_y) > 0.01f) {
                /* the right stick moved: restart the rest count */
            v->idle_count = v->idle_frames;
            }
        }
    return best;
    }
    return -1;
}
