/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x53];
    u16 f74;
    u8 pad76[0x36];
    struct Vars *vars;
    u8 padB0[0xC];
    s16 classId;
    u8 padBE[2];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad00[0x5C0];
    vu0_q aim;
    u8 pad5D0[0x20];
    Moby *target;
    u8 pad5F4[0x1D0C];
    s32 fireButton;
    u8 pad2304[0x2C8];
    s32 state;
    u8 pad25D0[0x8A];
    u8 f265A;
    u8 pad265B[0x89];
    void *f26E4;
    u8 pad26E8[0x728];
    s32 aimDelay;
    u8 pad2E14[0xDC];
    Moby *body;
    u8 pad2EF4[0xC];
    void *pad;
} Player;

typedef struct Vars {
    vu0_q f00;
    vu0_q landing;
    f32 cooldown;
    s32 hasLanding;
    s32 f28;
    s32 rumble_handle;
    Player *owner;
} Vars;

typedef struct {
    vu0_q f00[11];
} WeaponInfo;

typedef struct {
    s32 kind;
} WeaponLevel;

typedef struct {
    u8 f00[0x18];
} Skip;

typedef struct {
    u8 pad00[0x1A0];
    s32 held;
} Pad;

extern Pad *D_0021DE54;
extern s32 current_level;
extern s32 D_L00_0021E788;
extern u8 D_L01_00220390;
extern u8 draw_callbacks[4];
extern u8 D_00171C68[];
extern u8 D_L01_003A6710[];
extern Skip D_L01_003B2180;
extern Skip D_L01_003B2198;
f32 D_L01_00221688 = 12.0f;
f32 D_L01_0022168C = 1e-05f;
f32 D_L01_00221690 = 16.0f;
f32 D_L01_00221694 = 12.5f;

extern s32 func_00439330(void *, void *);
extern void func_00439550(s32, s32);
extern void func_00449A28(void *, void (*)(void *), void *);
extern s32 func_00453CE8(s32 *);
extern s32 func_00453DB8(f32 *);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern void func_00474368(Moby *, s32, s32);
extern f32 *func_00476F70(void *);
extern Moby *target_find_aim(vu0_q, vu0_q, f32, f32, f32, f32, s32 *, s32, s32, s32, f32, s32, Skip *, s32, s32, s32, s32);
extern s32 func_004E2EF0(s32, s32, void *);
extern void func_004EA3C8(Player *, vu0_q *, vu0_q *, Moby *, s32, f32, f32, f32, f32);
extern s32 func_004EAC90(f32, vu0_q *, vu0_q *, Vars *, vu0_q *, Moby *, s32, s32, Player *, s32, s32, s32);
extern void hero_find_moby_owner(Moby *, Player **);
extern s32 func_00523BD8(Player *, s32, s32, u8 *);
extern s32 func_005492C0(void *, s32);
extern f32 func_00548580(s32);
extern WeaponInfo *weapon_def_get(s32, s32);
extern WeaponLevel *weapon_level_stats_get(s32, s32);
extern s32 func_L00_006D1E70(Player *);
extern void moby_201c_spawn_ahead(vu0_q *, vu0_q *, Moby *, s32, s32);
extern void func_L01_0044BD90(void *);

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The quaternion of a turn around an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);
    *quat = vu0_sub_y_w(vu0_scale_xyz(unit, lanes), vu0_clear(), lanes);
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;
    axis_quat(&quat, axis, angle);
    *out = vu0_spin_back(in, vu0_scale(quat, vu0_root2_x()));
}

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

static __inline__ s32 in_range(Moby *target, Moby *moby) {
    s32 result = length_of(vu0_sub_xyz(target->position, moby->position)) < D_L01_00221688;

    return (u8)result;
}

/* Runs a launcher: picks a target, works out the throw and where it lands, and throws a charge when fire is held. */
void func_L01_0044BDF0(Moby *moby) {
    vu0_q muzzle;
    s32 aimResult;
    s32 wideResult;
    vu0_q dir;
    Vars *vars = moby->vars;
    WeaponInfo info;
    WeaponLevel *level;
    Moby *target;
    s32 weapon_kind;
    s32 canFire;

    func_0046D258(moby, 0, &muzzle);
    if (moby->state == 0) {
        hero_find_moby_owner(moby, &vars->owner);
        func_00474368(moby, 1, -1);
        vars->rumble_handle = -1;
        vars->cooldown = 0.0f;
        vars->f28 = 0;
        if (vars->owner != 0) {
            moby->f74 |= 2;
        }
    }
    target = 0;
    info = *weapon_def_get(0xC, 0);
    level = weapon_level_stats_get(0xC, func_005492C0(vars->owner->f26E4, 0xC));
    if (level->kind >= 2) {
        D_00171C68[0xC] |= 0x20;
    }
    if (vars->owner->target != 0 && vars->owner->target->state != 0xFE && vars->owner->target->state != 0xFD) {
        f32 *health = func_00476F70(vars->owner->target);

        if (health != 0 && *health > 0.0f && in_range(vars->owner->target, moby)) {
            target = vars->owner->target;
        }
    }
    weapon_kind = level->kind;
    if (weapon_kind == 2) {
        moby->f74 = 3;
    } else if (weapon_kind == 1) {
        moby->f74 = weapon_kind;
    } else if (weapon_kind >= 3) {
        moby->f74 = 7;
    }
    canFire = 1;
    {
        Skip skip;

        if (vars->owner->state == 0x1D || vars->owner->state == 1) {
            if (func_00453CE8(&vars->owner->aimDelay) == 0) {
                canFire = 0;
            }
        } else {
            vars->owner->aimDelay = 0x21;
            if (target == 0) {
                skip = D_L01_003B2180;
                target = target_find_aim(muzzle, vars->owner->aim, 0.3926991f, 1.5707964f, 11.1f, 0.0f, &aimResult, 0, 0, 0, 0.0f, 0, &skip, 1, -1, 0, 0);
            }
        }
        if (D_L01_00220390 != 0 && current_level == 5) {
            skip = D_L01_003B2198;
            target = target_find_aim(muzzle, vars->owner->aim, 0.87266463f, 1.0471976f, 30.0f, 0.0f, &wideResult, 0, 0, 0, 0.0f, 0, &skip, 1, -1, 0, 0);
            D_L01_00221688 = 30.0f;
            D_L01_00221694 = 20.0f;
        } else if (D_L00_0021E788 != 0) {
            D_L01_00221688 = 6.0f;
            D_L01_00221694 = 12.5f;
        } else {
            D_L01_00221688 = 12.0f;
            D_L01_00221694 = 12.5f;
        }
    }
    func_004EA3C8(vars->owner, &dir, &muzzle, target, 0, D_L01_0022168C, D_L01_00221688, D_L01_00221694 * 0.020000001f, D_L01_00221690 * 0.00040000002f);
    vars->hasLanding = func_004EAC90(0.0052000005f, &muzzle, &dir, vars, &vars->landing, moby, 0, 0, vars->owner, 0, 0, 0);
    if (moby->state == 1) {
        u8 message[0x50];
        s32 message_flags = func_00523BD8(vars->owner, 0, 1, message);

        if (canFire && message_flags == 8) {
            if (target != 0 && target->classId == 0x1A13 && D_L01_00220390 != 0) {
                dir = vu0_sub_xyz(target->position, muzzle);
                dir = vu0_resize_copy(dir, 0.70000005f);
                turn_about(&dir, dir, vars->owner->body->basis[1], -0.15707964f);
            }
            if (D_L01_00220390 == 0) {
                if (length_of(dir) > 0.6f) {
                    dir = vu0_resize_at(&dir, 0.44000003f);
                }
            }
            moby_201c_spawn_ahead(&muzzle, &dir, moby, 0, 0);
            func_004E2EF0(0, 0, moby);
            vars->cooldown = func_00548580(0xC);
            vars->rumble_handle = func_00439330(D_L01_003A6710, vars->owner->pad);
            if (!((D_0021DE54->held & vars->owner->fireButton) && func_L00_006D1E70(vars->owner) && vars->owner->f265A != 0) && vars->rumble_handle >= 0) {
                func_00439550(vars->rumble_handle, 0);
                vars->rumble_handle = -1;
            }
        }
    }
    func_00453DB8(&vars->cooldown);
    func_00449A28(draw_callbacks, func_L01_0044BD90, moby);
}
