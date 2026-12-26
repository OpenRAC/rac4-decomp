/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x46];
    u8 f46;
} MobyClass;

typedef struct {
    u8 pad00[0x24];
    MobyClass *class_data;
    u8 pad28[0x54 - 0x28];
    u8 anim_id;
} Moby;

typedef struct {
    u8 pad00[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q position;
} CollisionHit;

typedef struct {
    u8 pad0000[0xA0];
    vu0_q position;
    u8 pad00B0[0x204 - 0xB0];
    f32 radius;
    u8 pad0208[0x3E0 - 0x208];
    s16 f3E0;
    u8 pad03E2[0x7E8 - 0x3E2];
    s32 f7E8;
    u8 pad07EC[0x12D0 - 0x7EC];
    f32 f12D0;
    f32 weapon_joint_pitch;
    u8 pad12D8[0x1314 - 0x12D8];
    f32 weapon_joint_stiffness;
    f32 weapon_joint_damping;
    u8 pad131C[0x19D0 - 0x131C];
    f32 camera_pitch;
    u8 pad19D4[0x1AE0 - 0x19D4];
    s32 view_mode;
    u8 pad1AE4[0x2318 - 0x1AE4];
    s32 weapon_id;
    u8 pad231C[0x25C4 - 0x231C];
    f32 time_scale;
    u8 pad25C8[0x25D4 - 0x25C8];
    s32 state_type;
    u8 pad25D8[0x2658 - 0x25D8];
    u8 f2658;
    u8 pad2659;
    u8 is_firing;
    u8 pad265B[0x2660 - 0x265B];
    u8 weapon_lowered;
    u8 pad2661[2];
    u8 weapons_disabled;
    u8 pad2664[0x2671 - 0x2664];
    u8 f2671;
    u8 pad2672[0x2E20 - 0x2672];
    f32 health;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Moby *moby;
} Hero;

typedef struct {
    f32 rate;
} Rate;

extern Rate hero_motion_rate_scale;
extern CollisionHit collision_hit;

extern f32 angle_add(f32, f32);
extern s32 moby_is_crate(Moby *);
extern s32 hero_check_obstacle_ahead(Hero *, f32 *, f32, f32);
extern void func_L00_005F4638(void);
extern void func_L00_005F4640(void);
extern s32 hero_anim_item_pitch(Hero *, s32, f32 *);

/* The distance between two points. */
static __inline__ f32 distance(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(*a, *b);

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(d, d), vu0_ones()), saved));
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return a < b ? a : b;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a > b ? a : b;
}

/* How far to lower the weapon in front of a wall: the nearer the wall, the closer to low. */
static __inline__ f32 wall_pitch(f32 gap, f32 full, f32 scale, f32 low) {
    return (full - gap) / full * scale * low;
}

/* Sets the two rates at which the pitch follows. */
static __inline__ void set_rates(Hero *hero, f32 slow, f32 fast) {
    hero->weapon_joint_stiffness = hero_motion_rate_scale.rate * slow * hero->time_scale;
    hero->weapon_joint_damping = hero_motion_rate_scale.rate * fast * hero->time_scale;
}

/* Sets the pitch at which the player holds his weapon: lowered in front of a wall, else his own pitch within limits
 * with a small turn for some weapons. */
void hero_update_weapon_pitch(Hero *hero) {
    f32 forced, pitch, reach, height;
    s32 weapon;

    hero->weapon_lowered = 0;
    if (hero->f2671 == 0 || hero->f3E0 != 0 || hero->health <= 0.0f || hero->weapons_disabled != 0) {
        return;
    }
    forced = 0.0f;
    hero_anim_item_pitch(hero, hero->moby->anim_id, &forced);
    if (forced != 0.0f) {
        return;
    }
    reach = hero->weapon_lowered != 0 ? 1.5999999f : 1.3f;
    height = hero->is_firing != 0 ? 0.7f : 0.57f;
    if (hero->view_mode == 2) {
        pitch = angle_add(hero->camera_pitch, 0.17453292f);
        pitch = smaller(0.34906584f, pitch);
        pitch = larger(-1.3962634f, pitch);
        if (hero->f2658 != 0) {
            pitch = angle_add(pitch, -0.15707964f);
        }
    } else {
        pitch = 0.0f;
        func_L00_005F4640();
        if (hero_check_obstacle_ahead(hero, 0, height, reach)) {
            if (hero->is_firing == 0 || collision_hit.moby == 0 || !moby_is_crate(collision_hit.moby) ||
                (collision_hit.moby != 0 && collision_hit.moby->class_data != 0 && collision_hit.moby->class_data->f46 == 5)) {
                if (hero->weapon_id == 5) {
                    pitch = wall_pitch(distance(&hero->position, &collision_hit.position) - hero->radius, 1.3f, 1.25f, -0.5235988f);
                    pitch = smaller(-0.0f, pitch);
                    pitch = larger(-0.5235988f, pitch);
                } else if (hero->weapon_id == 2) {
                    pitch = wall_pitch(distance(&hero->position, &collision_hit.position) - hero->radius, 1.3f, 1.25f, -0.43633232f);
                    pitch = smaller(-0.0f, pitch);
                    pitch = larger(-0.43633232f, pitch);
                } else if (hero->weapon_id == 9) {
                    pitch = wall_pitch(distance(&hero->position, &collision_hit.position) - hero->radius, 1.3f, 1.25f, -0.7853982f);
                    pitch = smaller(-0.0f, pitch);
                    pitch = larger(-0.7853982f, pitch);
                } else {
                    pitch = wall_pitch(distance(&hero->position, &collision_hit.position) - hero->radius, 1.3f, 1.25f, -0.6981317f);
                    pitch = smaller(-0.5235988f, pitch);
                    pitch = larger(-0.6981317f, pitch);
                }
            }
            hero->weapon_lowered = 1;
        }
        func_L00_005F4638();
        if (hero->view_mode == 1) {
            f32 low = -1.3962634f;
            f32 high = 0.34906584f;

            if (hero->weapon_lowered == 0 || hero->camera_pitch < pitch) {
                pitch = hero->camera_pitch;
                if (hero->weapon_id == 2 && hero->f7E8 != 0 && (hero->moby->anim_id == 7 || hero->moby->anim_id == 0x56)) {
                    pitch = angle_add(pitch, -0.40142572f);
                }
                if (hero->weapon_id == 3 && (hero->moby->anim_id == 7 || hero->moby->anim_id == 0x56)) {
                    pitch = angle_add(pitch, -0.4886922f);
                }
                pitch = smaller(high, pitch);
                pitch = larger(low, pitch);
                hero->weapon_lowered = 0;
                weapon = hero->weapon_id;
                if (hero->f2658 != 0) {
                    pitch = angle_add(pitch, -0.1134464f);
                } else if (hero->state_type == 0 && (weapon == 4 || weapon == 5)) {
                    pitch = angle_add(pitch, 0.14835298f);
                }
            }
        } else if ((hero->weapon_id == 2 || hero->weapon_id == 3) && hero->f7E8 != 0 && (hero->moby->anim_id == 7 || hero->moby->anim_id == 0x56)) {
            pitch = smaller(0.34906584f, pitch);
            pitch = larger(-1.3962634f, pitch);
        }
    }
    if (pitch == 0.0f) {
        return;
    }
    if (hero->view_mode == 2) {
        set_rates(hero, 0.3f, 0.9f);
    } else {
        set_rates(hero, 0.05f, 0.3f);
    }
    hero->weapon_joint_pitch = pitch;
    hero->f12D0 = 0.0f;
}
