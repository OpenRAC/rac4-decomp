/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern s32 D_002204B0;
extern u8 *func_L01_006AE9A0(s32);
extern s32 func_00526470(u8 *);
extern u8 *guber_find_by_id(s32);
extern s32 func_0053F550(u8 *);
extern s32 func_L01_004D2B18(u8 *);
extern s32 func_L01_004D5698(u8 *, s32);

typedef struct {
    u8 on;
} Flag;

static __inline__ u8 hero_locked(u8 *hero) {
    u8 *p = *(u8 **)(hero + 0x2EFC);
    Flag flag;

    flag.on = 0;
    if (p != 0 && p[0x27B] != 0) {
        flag.on = *(s32 *)(hero + 0x25CC) == 0x31;
    }
    return flag.on;
}

static __inline__ f32 distance_squared(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[1];
    vu0_q d = vu0_sub_xyz(*a, *b);
    f32 r;
    vu0_q sum = vu0_dot_xyz(d, d);
    r = vec_x(sum);
    saved[0] = sum;
    return r;
}

/* Checks that the turret's current target is still valid and in range, and picks another one if
   it is not. Returns the target's id. */
s32 func_L41_003DC898(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *target = 0;
    s32 target_id = *(s32 *)(vars + 0x2F0);
    vu0_q position;
    s32 type;

    if (*(s32 *)(vars + 0x31C) == -2) {
        return D_002204B0;
    }
    position = *(vu0_q *)(moby + 0x10);
    type = ((u32)target_id >> 24) & 0xF;
    if (type == 2) {
        u8 *vehicle = func_L01_006AE9A0(target_id);
        s32 a = func_00526470(*(u8 **)(vehicle + 0x2B8));
        s32 b = func_00526470(*(u8 **)(vehicle + 0x2BC));

        if ((*(u8 **)(vehicle + 0x2B0))[0x67] == 7 || (*(u8 **)(vehicle + 0x2B0))[0x67] == 10 ||
            (*(s32 *)(vehicle + 0x2B8) == 0 && *(s32 *)(vehicle + 0x2BC) == 0) || (a == 0 && b == 0)) {
            target_id = D_002204B0;
            target = 0;
        } else {
            target = *(u8 **)(vehicle + 0x2B0);
        }
    } else {
        u8 *guber = guber_find_by_id(target_id);
        u8 *hero;
        s32 team;
        s32 state;

        if (guber != 0) {
            target = (*(u8 *(**)(u8 *))(*(u8 **)(guber + 0x14) + 0x10))(guber);
        }
        if (target == 0 || type != 0) {
            goto fail;
        }
        hero = *(u8 **)(target + 0x90);
        team = *(s32 *)(vars + 0x31C);
        if (hero == 0) {
            goto fail;
        }
        if (*(f32 *)(hero + 0x2E20) <= 0.0f) {
            goto fail;
        }
        state = *(s32 *)(hero + 0x25CC);
        if (state == 0x39 || state == 0x68 || state == 0x6A || state == 0x76 || state == 0x7A ||
            state == 0x7B || state == 0x7E || state == 0x7F || state == 0x94 || state == 0x99) {
            goto fail;
        }
        if (func_0053F550(hero) != 0) {
            goto fail;
        }
        if (hero_locked(hero)) {
            goto fail;
        }
        if (*(s32 *)(hero + 0x2F14) == team) {
            goto fail;
        }
        if (func_00526470(hero) != 0) {
            goto done;
        }
    fail:
        target_id = D_002204B0;
        target = 0;
    done:;
    }
    if (target != 0) {
        f32 distance_sq = distance_squared((vu0_q *)(target + 0x10), &position);

        if (func_L01_004D2B18(target) == 0 ? *(f32 *)(vars + 0x344) < distance_sq : *(f32 *)(vars + 0x2FC) < distance_sq) {
            target_id = D_002204B0;
        }
    }
    if (target_id == D_002204B0) {
        target_id = func_L01_004D5698(moby, 1);
    }
    return target_id;
}
