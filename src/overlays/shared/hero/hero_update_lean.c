/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x60];
    vu0_q f60[4];
    vu0_q position;
    u8 padB0[0x23C];
    s32 f2EC;
    u8 pad2F0[8];
    s16 f2F8;
    u8 pad2FA[0x636];
    f32 f930;
    f32 waist_pitch;
    u8 pad938[0x3C];
    f32 waist_stiffness;
    f32 waist_damping;
    u8 pad97C[0x114];
    f32 fA90;
    f32 neck_pitch;
    u8 padA98[0x36C];
    f32 fE04;
    u8 padE08[0x3C];
    f32 fE44;
    f32 fE48;
    u8 padE4C[0x68];
    f32 fEB4;
    u8 padEB8[0x3C];
    f32 fEF4;
    f32 fEF8;
    u8 padEFC[0x16C8];
    f32 time_scale;
    u8 pad25C8[4];
    s32 state;
    u8 pad25D0[0x88];
    u8 f2658;
    u8 gravity_mode;
    u8 pad265A[6];
    u8 weapon_lowered;
    u8 pad2661[0x10];
    u8 f2671;
} Hero;

typedef struct {
    f32 rate;
} Rate;

extern Rate hero_motion_rate_scale;
#define RATE D_0021DDEC.rate

/* Returns the smaller of two values. */
static __inline__ f32 least(f32 a, f32 b) {
    return b < a ? b : a;
}

/* Returns the larger of two values. */
static __inline__ f32 most(f32 a, f32 b) {
    return b > a ? b : a;
}

/* Returns a vector turned by a matrix. */
static __inline__ vu0_q transform(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* Sets two joint spring rates, scaled by the frame rate and the hero's time step. */
static __inline__ void set_rates(Hero *hero, f32 slow, f32 fast) {
    f32 rate = RATE;

    hero->waist_stiffness = rate * slow * hero->time_scale;
    hero->waist_damping = rate * fast * hero->time_scale;
}

/* Sets the spring rates of the parts that sway and tilts two of them by -13 degrees. */
static __inline__ void sway(Hero *hero, f32 slow, f32 fast) {
    f32 first = RATE * slow * hero->time_scale;
    f32 second;

    hero->fEF4 = first;
    second = RATE * fast * hero->time_scale;
    hero->fEF8 = second;
    hero->fE48 = second;
    hero->fE44 = first;
    hero->fEB4 = -0.2268928f;
    hero->fE04 = -0.2268928f;
}

/* Returns the length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Turns the head and the body of the hero towards the way he leans, and sways the parts near one place of the menu. */
void hero_update_lean(Hero *hero) {
    if (hero->f2F8 != 0 && hero->f2658 == 0) {
        vu0_q lean;
        f32 limit, low, x, y;
        /* FAKEMATCH: a pin; local-alloc gives a constant of one block the first free register, $f1, where the disc has $f3. */
        register f32 scale __asm__("$f3");
        /* FAKEMATCH: a pin; as above, $f2 for the disc's $f4. */
        register f32 part __asm__("$f4");

        lean = vu0_to_quad(transform(vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0xBF800000, 0)), hero->f60));
        set_rates(hero, 0.013f, 0.3f);
        limit = 0.36651915f;
        if (hero->state == 0x6F) {
            limit = 0.08726646f;
        } else if (hero->state == 0x70 || hero->state == 4) {
            limit = 0.19198622f;
        }
        if (hero->f2671 != 0) {
            limit = least(limit, 0.12217305f);
        }
        if (hero->f2EC != 0) {
            limit = least(limit, 0.15707964f);
        }
        low = -limit;
        if (hero->weapon_lowered == 0) {
            x = vec_x(lean) * 0.6981317f;
            x = least(x, limit);
            x = most(x, low);
            hero->waist_pitch = x;
            hero->neck_pitch = -x * 0.5f;
            if (hero->f2671 != 0) {
                hero->fE04 = -x;
                hero->fEB4 = -x;
            }
        }

        y = vec_y(lean);
        scale = 0.6981317f;
        part = 0.25f;
        y = -y;
        y = y * scale;
        y = least(y, limit);
        y = most(y, low);
        hero->f930 = y;
        hero->fA90 = -y * part;
    }
    if (hero->gravity_mode == 1) {
        s32 near = 0;

        if (length(vu0_sub_xyz(hero->position, vu0_pack(vu0_pair_const(0x43A50000, 0x43750000), vu0_pair_const(0x430A0000, 0)))) < 35.0f) {
            near = 1;
        }
        if (hero->f2671 != 0 && near) {
            sway(hero, 0.05f, 0.3f);
        }
    }
}
