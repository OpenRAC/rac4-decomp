/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x46];
    u8 f46;
} Kind;

typedef struct {
    u8 pad00[0x24];
    Kind *f24;
    u8 pad28[0x54 - 0x28];
    u8 f54;
} Moby;

typedef struct {
    u8 pad00[0x18];
    Moby *f18;
    u8 pad1C[4];
    vu0_q f20;
} Hit;

typedef struct {
    u8 pad0000[0xA0];
    vu0_q fA0;
    u8 pad00B0[0x204 - 0xB0];
    f32 f204;
    u8 pad0208[0x3E0 - 0x208];
    s16 f3E0;
    u8 pad03E2[0x7E8 - 0x3E2];
    s32 f7E8;
    u8 pad07EC[0x12D0 - 0x7EC];
    f32 f12D0;
    f32 f12D4;
    u8 pad12D8[0x1314 - 0x12D8];
    f32 f1314;
    f32 f1318;
    u8 pad131C[0x19D0 - 0x131C];
    f32 f19D0;
    u8 pad19D4[0x1AE0 - 0x19D4];
    s32 f1AE0;
    u8 pad1AE4[0x2318 - 0x1AE4];
    s32 f2318;
    u8 pad231C[0x25C4 - 0x231C];
    f32 f25C4;
    u8 pad25C8[0x25D4 - 0x25C8];
    s32 f25D4;
    u8 pad25D8[0x2658 - 0x25D8];
    u8 f2658;
    u8 pad2659;
    u8 f265A;
    u8 pad265B[0x2660 - 0x265B];
    u8 f2660;
    u8 pad2661[2];
    u8 f2663;
    u8 pad2664[0x2671 - 0x2664];
    u8 f2671;
    u8 pad2672[0x2E20 - 0x2672];
    f32 f2E20;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Moby *f2EF0;
} Hero;

typedef struct {
    f32 rate;
} Rate;

extern Rate D_0021DDEC;
extern Hit collision_hit;

extern f32 angle_add(f32, f32);
extern s32 func_004776D8(Moby *);
extern s32 hero_check_obstacle_ahead(Hero *, f32 *, f32, f32);
extern void func_L00_005F4638(void);
extern void func_L00_005F4640(void);
extern s32 func_L00_006B6F88(Hero *, s32, f32 *);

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
    hero->f1314 = D_0021DDEC.rate * slow * hero->f25C4;
    hero->f1318 = D_0021DDEC.rate * fast * hero->f25C4;
}

/* Sets the pitch at which the player holds his weapon: lowered in front of a wall, else his own pitch within limits
 * with a small turn for some weapons. */
void hero_update_weapon_pitch(Hero *hero) {
    f32 forced, pitch, reach, height;
    s32 weapon;

    hero->f2660 = 0;
    if (hero->f2671 == 0 || hero->f3E0 != 0 || hero->f2E20 <= 0.0f || hero->f2663 != 0) {
        return;
    }
    forced = 0.0f;
    func_L00_006B6F88(hero, hero->f2EF0->f54, &forced);
    if (forced != 0.0f) {
        return;
    }
    reach = hero->f2660 != 0 ? 1.5999999f : 1.3f;
    height = hero->f265A != 0 ? 0.7f : 0.57f;
    if (hero->f1AE0 == 2) {
        pitch = angle_add(hero->f19D0, 0.17453292f);
        pitch = smaller(0.34906584f, pitch);
        pitch = larger(-1.3962634f, pitch);
        if (hero->f2658 != 0) {
            pitch = angle_add(pitch, -0.15707964f);
        }
    } else {
        pitch = 0.0f;
        func_L00_005F4640();
        if (hero_check_obstacle_ahead(hero, 0, height, reach)) {
            if (hero->f265A == 0 || collision_hit.f18 == 0 || !func_004776D8(collision_hit.f18) ||
                (collision_hit.f18 != 0 && collision_hit.f18->f24 != 0 && collision_hit.f18->f24->f46 == 5)) {
                if (hero->f2318 == 5) {
                    pitch = wall_pitch(distance(&hero->fA0, &collision_hit.f20) - hero->f204, 1.3f, 1.25f, -0.5235988f);
                    pitch = smaller(-0.0f, pitch);
                    pitch = larger(-0.5235988f, pitch);
                } else if (hero->f2318 == 2) {
                    pitch = wall_pitch(distance(&hero->fA0, &collision_hit.f20) - hero->f204, 1.3f, 1.25f, -0.43633232f);
                    pitch = smaller(-0.0f, pitch);
                    pitch = larger(-0.43633232f, pitch);
                } else if (hero->f2318 == 9) {
                    pitch = wall_pitch(distance(&hero->fA0, &collision_hit.f20) - hero->f204, 1.3f, 1.25f, -0.7853982f);
                    pitch = smaller(-0.0f, pitch);
                    pitch = larger(-0.7853982f, pitch);
                } else {
                    pitch = wall_pitch(distance(&hero->fA0, &collision_hit.f20) - hero->f204, 1.3f, 1.25f, -0.6981317f);
                    pitch = smaller(-0.5235988f, pitch);
                    pitch = larger(-0.6981317f, pitch);
                }
            }
            hero->f2660 = 1;
        }
        func_L00_005F4638();
        if (hero->f1AE0 == 1) {
            f32 low = -1.3962634f;
            f32 high = 0.34906584f;

            if (hero->f2660 == 0 || hero->f19D0 < pitch) {
                pitch = hero->f19D0;
                if (hero->f2318 == 2 && hero->f7E8 != 0 && (hero->f2EF0->f54 == 7 || hero->f2EF0->f54 == 0x56)) {
                    pitch = angle_add(pitch, -0.40142572f);
                }
                if (hero->f2318 == 3 && (hero->f2EF0->f54 == 7 || hero->f2EF0->f54 == 0x56)) {
                    pitch = angle_add(pitch, -0.4886922f);
                }
                pitch = smaller(high, pitch);
                pitch = larger(low, pitch);
                hero->f2660 = 0;
                weapon = hero->f2318;
                if (hero->f2658 != 0) {
                    pitch = angle_add(pitch, -0.1134464f);
                } else if (hero->f25D4 == 0 && (weapon == 4 || weapon == 5)) {
                    pitch = angle_add(pitch, 0.14835298f);
                }
            }
        } else if ((hero->f2318 == 2 || hero->f2318 == 3) && hero->f7E8 != 0 && (hero->f2EF0->f54 == 7 || hero->f2EF0->f54 == 0x56)) {
            pitch = smaller(0.34906584f, pitch);
            pitch = larger(-1.3962634f, pitch);
        }
    }
    if (pitch == 0.0f) {
        return;
    }
    if (hero->f1AE0 == 2) {
        set_rates(hero, 0.3f, 0.9f);
    } else {
        set_rates(hero, 0.05f, 0.3f);
    }
    hero->f12D4 = pitch;
    hero->f12D0 = 0.0f;
}
