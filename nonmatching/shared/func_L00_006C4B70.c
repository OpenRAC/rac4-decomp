/* Not matching yet: BYTES 23/688 (16 words differ) (tools/try_func.py func_L00_006C4B70 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x60];
    vu0_q f60[4];
    vu0_q fA0;
    u8 padB0[0x23C];
    s32 f2EC;
    u8 pad2F0[8];
    s16 f2F8;
    u8 pad2FA[0x636];
    f32 f930;
    f32 f934;
    u8 pad938[0x3C];
    f32 f974;
    f32 f978;
    u8 pad97C[0x114];
    f32 fA90;
    f32 fA94;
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
    f32 f25C4;
    u8 pad25C8[4];
    s32 f25CC;
    u8 pad25D0[0x88];
    u8 f2658;
    u8 f2659;
    u8 pad265A[6];
    u8 f2660;
    u8 pad2661[0x10];
    u8 f2671;
} Hero;

typedef struct {
    f32 rate;
} Rate;

extern Rate D_0021DDEC;
#define RATE D_0021DDEC.rate

static __inline__ f32 least(f32 a, f32 b) {
    return b < a ? b : a;
}

static __inline__ f32 most(f32 a, f32 b) {
    return b > a ? b : a;
}

static __inline__ void turn_to(vu0_q *out, vu0_q v, const vu0_q *m) {
    *out = vu0_turn4(v, m);
}
static __inline__ f32 clamp(f32 x, f32 limit) {
    x = least(x, limit);
    return most(x, -limit);

}

static __inline__ vu0_q transform(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

static __inline__ void set_rates(Hero *hero, f32 slow, f32 fast) {
    f32 rate = RATE;

    hero->f974 = rate * slow * hero->f25C4;
    hero->f978 = rate * fast * hero->f25C4;
}

static __inline__ void sway(Hero *hero, f32 slow, f32 fast) {
    hero->fE44 = hero->fEF4 = RATE * slow * hero->f25C4;
    hero->fEB4 = hero->fE04 = -0.2268928f;
    hero->fEF8 = hero->fE48 = RATE * fast * hero->f25C4;
}
static __inline__ void sway4(Hero *hero, f32 slow, f32 fast) {
    f32 one = RATE * slow * hero->f25C4, two;

    hero->fEF4 = one;
    two = RATE * fast * hero->f25C4;
    hero->fEF8 = two;
    hero->fE48 = two;
    hero->fE44 = one;
    hero->fEB4 = -0.2268928f;
    hero->fE04 = -0.2268928f;
}
static __inline__ void sway2(Hero *hero, f32 slow, f32 fast) {
    f32 step = RATE * slow * hero->f25C4;

    hero->fE44 = step;
    hero->fEF4 = step;
    hero->fE04 = -0.2268928f;
    hero->fEB4 = -0.2268928f;
    step = RATE * fast * hero->f25C4;
    hero->fE48 = step;
    hero->fEF8 = step;
}
static __inline__ void sway3(Hero *hero, f32 slow, f32 fast) {
    hero->fE04 = -0.2268928f;
    hero->fEB4 = -0.2268928f;
    hero->fEF4 = RATE * slow * hero->f25C4;
    hero->fEF8 = RATE * fast * hero->f25C4;
    hero->fE44 = hero->fEF4;
    hero->fE48 = hero->fEF8;
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved));
}

static __inline__ f32 clamp2(f32 x, f32 limit) {
    return most(least(x, limit), -limit);
}
static __inline__ f32 clamp3(f32 x, f32 limit) {
    f32 low = -limit;
    if (x > limit) x = limit;
    if (x < low) x = low;
    return x;
}
static __inline__ void tip(Hero *hero, f32 x, f32 limit, f32 low) {

    x = least(x, limit);
    x = most(x, low);
    hero->f934 = x;
    x = -x;
    hero->fA94 = x * 0.5f;
    if (hero->f2671 != 0) {
        hero->fE04 = x;
        hero->fEB4 = x;
    }
}
static __inline__ void turn(Hero *hero, f32 x, f32 limit, f32 low) {

    x = least(x, limit);
    x = most(x, low);
    hero->f930 = x;
    hero->fA90 = -x * 0.25f;
}
static __inline__ void turn2(Hero *hero, f32 x, f32 limit, f32 low) {
    x = -x * 0.6981317f;
    x = least(x, limit);
    x = most(x, low);
    hero->f930 = x;
    x = -x;
    hero->fA90 = x * 0.25f;
}

/* Turns the head and the body of the hero towards the way he leans, and sways the parts near one place of the menu. */
void func_L00_006C4B70(Hero *hero) {
    if (hero->f2F8 != 0 && hero->f2658 == 0) {
        vu0_q lean;
        f32 high, limit, low, x, y;

        lean = vu0_to_quad(transform(vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0xBF800000, 0)), hero->f60));
        set_rates(hero, 0.013f, 0.3f);
        limit = 0.36651915f;
        if (hero->f25CC == 0x6F) {
            limit = 0.08726646f;
        } else if (hero->f25CC == 0x70 || hero->f25CC == 4) {
            limit = 0.19198622f;
        }
        if (hero->f2671 != 0) {
            limit = least(limit, 0.12217305f);
        }
        if (hero->f2EC != 0) {
            limit = least(limit, 0.15707964f);
        }
        low = -limit;
        if (hero->f2660 == 0) {
            x = vec_x(lean) * 0.6981317f;
            x = least(x, limit);
            x = most(x, low);
            hero->f934 = x;
            hero->fA94 = -x * 0.5f;
            if (hero->f2671 != 0) {
                hero->fE04 = -x;
                hero->fEB4 = -x;
            }
        }

        turn2(hero, vec_y(lean), limit, low);
    }
    if (hero->f2659 == 1) {
        s32 near = 0;

        if (length(vu0_sub_xyz(hero->fA0, vu0_pack(vu0_pair_const(0x43A50000, 0x43750000), vu0_pair_const(0x430A0000, 0)))) < 35.0f) {
            near = 1;
        }
        if (hero->f2671 != 0 && near) {
            sway4(hero, 0.05f, 0.3f);
        }
    }
}
