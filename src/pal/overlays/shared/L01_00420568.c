/* cflags: @divpad -mvu0-use-vf0-vf6 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    u8 pad20[4];
    s32 f24;
    f32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[4];
    s32 f38;
    s32 f3C;
} BlastVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 f34;
    u8 pad36[0xAC - 0x36];
    BlastVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 cls;
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x2EF0 - 0xB0];
    Moby *f2EF0;
} Player;

typedef struct {
    vu0_q pos;
    u8 pad10[0x10];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} View;

typedef struct {
    vu0_q f0;
    u8 pad10[8];
    u8 f18;
    u8 f19;
    u16 f1A;
    u8 pad1C[4];
    s32 f20;
    u8 pad24[0xC];
} Damage;

typedef struct {
    u8 pad0[0x30];
    Moby *f30;
    u8 pad34[0x60 - 0x34];
} Slot;

typedef struct {
    f32 value;
} Scalar;

extern Player *current_hero;
extern s32 D_0022121C;
extern s32 D_00221318;
extern s32 D_00222BA4;
extern s32 D_L00_00222390[2];
extern s32 D_00223220;
extern s32 D_L01_00223C4C;
extern vu0_q D_00229CC0;
extern View cameras;
extern Moby *sphere_hit_mobys[];
extern u8 *D_00270A18[];
extern Slot D_L01_003954E0[];
extern u8 D_L01_003A5460[];
Scalar D_L01_00221190 = {1.0f};
Scalar D_L01_00221194 = {0.0f};
Scalar D_L01_00221198 = {0.0f};
Scalar D_L01_002211A4 = {3.0f};
Scalar D_L01_002211A8 = {1.0f};
s32 D_L01_002211AC = 15;

extern void *func_00422C48(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void func_00449A28(void *, void (*)(void *), void *);
extern s32 func_00453CE8(s32 *);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern s32 func_004544C8(vu0_q *, f32);
extern s32 func_00439330(void *, void *);
extern void func_0046C6B0(void *);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern f32 func_00472F70(void);
extern void func_00474B88(void *, void *, s32, vu0_q, f32);
extern void moby_damage_queue(Moby *, Damage *);
extern void *func_00476F70(void *);
extern vu0_q func_004784B8(f32);
extern u8 *func_00493E80(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern u8 *func_00494D98(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q *, s32, s32, s32, s32);
extern void func_004EB0F8(vu0_q *, vu0_q *, s32);
extern void func_004EEDC8__pal(vu0_q *, vu0_q *, s32);
extern s16 func_004EEE78(s32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern s32 coll_test_sphere(vu0_q *, s32, void *, void *, f32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_00423DF8(Moby *);
extern void particle_spawn_trail_type_77(f32, f32, vu0_q *, vu0_q *, s32, u32, u32, s32, s32, f32, f32);
extern void func_L01_004218F0(void *);
extern void func_L01_00421BB8(void *);
extern void func_L00_005CE9C0(void *);
extern void screen_brighten_draw_mp(void *);
extern void func_L01_00422750(void *);
extern void func_L01_004231F8(void *);

/* Turns an angle and a speed into the x and y of *v; z becomes 0. */
static __inline__ void flat_velocity(vu0_q *v, f32 angle, f32 rate) {
    struct {
        f32 x, y;
    } pair;
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    pair.x = vec_x(lanes);
    pair.y = vec_x(__builtin_prot3w(lanes));
    *v = vu0_set_xyz(*v, vu0_pack(vu0_pair_floats(pair.y * rate, pair.x * rate), vu0_pair_const(0, 0)));
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q offset = vu0_sub_xyz(a, b);
    vu0_q root = vu0_sqrt_slot_x(vu0_sum_slot_xyz(vu0_mul(offset, offset), vu0_ones(), &saved[0]), &saved[0]);

    saved[1] = root;
    return vu0_read_x(root);
}

/* *v scaled to a length, at most to limit. The one caller passes a length below its limit, so the test folds away and
 * only the load of the limit is left. */
static __inline__ vu0_q resize_limited(const vu0_q *v, f32 length, f32 limit) {
    if (length > limit) {
        length = limit;
    }
    return vu0_resize_at(v, length);
}

/* Updates a blast through its phases: a wait and the explosion (sparks, glares, debris and a camera shake), a shower of
 * sparks, rings that grow and damage what they touch while the timer runs, and removal. Three things are read before they
 * are set, as on the disc: streak, velocity and drift, of which only w is left, and the first vector of the damage record,
 * which is scaled and handed on. Two results are never used, as on the disc: the push of the blast on what it hits, and
 * the last directions. */
void func_L01_00420568(Moby *moby) {
    BlastVars *vars = moby->vars;
    vu0_q streak;
    vu0_q thrown;
    vu0_q velocity;
    vu0_q place;
    vu0_q *pos;

    if (func_004EEE78(0)) {
        func_004EEDC8__pal(&moby->pos, &moby->pos, 0);
    }
    if (func_00453CE8(&vars->f3C) == 0) {
        if (vars->f3C >= 13) {
            D_L01_002211A4.value += 0.8f;
            D_L01_002211A8.value += 0.4f;
        }
        if (vars->f3C < 13) {
            D_L01_002211A4.value -= 0.5f;
            D_L01_002211A8.value -= 0.3f;
        }
        func_00449A28(&D_0022121C, func_L01_004218F0, moby);
    }
    if (moby->state == 0) {
        s32 i, j, k, m, n;
        f32 yaw;
        s32 duration;
        s32 capped;
        s32 count, left;
        vu0_q *none;

        func_00453CE8(&vars->f24);
        vars->f28 -= 0.1f;
        if (vars->f24 >= 76) {
            func_00449A28(&D_00221318, func_L01_00422750, moby);
            return;
        }
        func_00449A28(&D_00221318, func_L01_004231F8, moby);
        pos = &moby->pos;
        yaw = func_00454208(vec_x(cameras.pos) - vec_x(moby->pos), vec_y(cameras.pos) - vec_y(moby->pos));
        none = (vu0_q *)D_L00_00222390;
        for (i = 0; i < 50; i++) {
            f32 angle, speed, size, lift;

            angle = func_00454328(yaw, func_00472F10(0.0f, 2.268928f));
            speed = func_00472EB8(18.0f, 27.0f);
            flat_velocity(&streak, angle, speed * 0.020000001f);
            lift = func_00472EB8(0.0f, 14.0f) * 0.020000001f;
            streak = vu0_set_z(streak, vu0_float_x(lift));
            size = func_00472EB8(0.8f, 1.2f);
            particle_spawn_trail_type_77(0.04f, size, pos, &streak, 0x19, 0x3F8080FF, 0x8080FF, (func_00472E70(25, 35) * 5 + 2) / 6, 0, 2.7f, 2.5f);
        }
        func_00493E80(pos, 0x1C, 21.0f, 0.1f, 0xBF204080, 2, 1, *none, 0.0f, 1);
        func_00493E80(pos, 0x1C, 15.0f, 0.1f, 0xBF2040A0, 2, -1, *none, 0.0f, 1);
        func_00493E80(pos, 0x1C, 10.5f, 0.1f, 0xC0FFFFFF, 2, 1, *none, 0.0f, 1);
        func_00493E80(pos, 0x1C, 7.5f, 0.1f, 0xB0FFFFFF, 2, -1, *none, 0.0f, 1);
        func_00494D98(pos, 0x21, 3.6f, 2.8f, 0x46787878, 2, 2, none, 0, 2, 6, 1);
        func_00494D98(pos, 0x21, 6.8f, 2.8f, 0x46787878, 2, -1, none, 1, 2, 6, 1);
        func_00494D98(pos, 0x21, 8.0f, 6.0f, 0x2D787878, 2, 1, none, 1, 2, 6, 1);
        func_L01_00423DF8(moby);
        duration = (s32)(30.0f - distance(cameras.pos, moby->pos));
        capped = duration < 0x1E ? duration : 0x1E;
        D_L01_002211AC = 14 < capped ? capped : 15;
        vars->f38 = func_00439330(D_L01_003A5460, 0);
        cameras.f20 = 0.4f;
        cameras.f40 = 0.15f;
        cameras.f28 = 21;
        cameras.f48 = 21;
        cameras.f2C = 0;
        for (j = 0; j < 5; j++) {
            f32 pitch, angle;

            pitch = func_00472EB8(0.08726646f, 0.5235988f);
            angle = func_00454328(yaw, func_00472F10(0.0f, 1.3962634f));
            thrown = func_004FF8C0(&D_00223220, func_00472EB8(8.0f, 15.0f) * 0.020000001f, angle, pitch);
            func_00422C48(pos, &thrown, func_00472E70(83, 108), 3, 1, 0x80204080, 0, 1, 0x32, 0x78, 3.0f, 14.6f);
        }
        for (k = 0; k < 5; k++) {
            s32 tint;
            f32 size, speed, angle, lift;
            vu0_q offset;
            u8 *spark;

            tint = func_00472F10(2.0f, 6.0f);
            offset = func_004784B8(0.2f);
            place = vu0_add_xyz(moby->pos, offset);
            size = func_00472EB8(0.15f, 0.2f);
            speed = func_00472EB8(7.0f, 10.0f);
            angle = func_00454328(yaw, func_00472F10(0.0f, 1.3962634f));
            flat_velocity(&velocity, angle, speed * 0.020000001f);
            lift = func_00472EB8(0.0f, 12.0f) * 0.020000001f;
            velocity = vu0_set_z(velocity, vu0_float_x(lift));
            spark = func_L00_0061AB40(&place, &velocity, (func_00472E70(0x5A, 0x96) * 5 + 2) / 6, 0x273538, tint, 0x7F, 0x7F, size * 210000.0f, size * 210000.0f, 0.00584f, 1);
            if (spark != 0) {
                spark[2] = D_00270A18[0x184 / 4][func_00472E40(3) + 0xA];
                spark[3] = 0x44;
            }
        }
        left = 10;
        count = coll_test_sphere(pos, 0, moby, 0, 13.0f);
        count = count > 10 ? 10 : count;
        for (m = 0; m < count; m++) {
            if (func_00476F70(sphere_hit_mobys[m]) || (sphere_hit_mobys[m]->f34 & 0x4000)) {
                if (sphere_hit_mobys[m] != current_hero->f2EF0) {
                    if (8.0f < distance(moby->pos, sphere_hit_mobys[m]->pos)) {
                        vu0_q push = vu0_sub_xyz(sphere_hit_mobys[m]->pos, moby->pos);

                        push = vu0_resize_at(&push, func_00472EB8(20.0f, 30.0f) * 0.020000001f);
                        push = vu0_add_xyz(push, sphere_hit_mobys[m]->pos);
                        push = vu0_set_z(push, vu0_const_x(0));
                        left--;
                    }
                }
            }
        }
        for (n = 0; n < left + 5; n++) {
            f32 pitch, angle;

            pitch = func_00472EB8(-0.34906584f, 0.2617994f);
            angle = func_00472F70();
            func_004FF8C0(&D_00223220, func_00472EB8(20.0f, 30.0f) * 0.020000001f, angle, pitch);
        }
        moby->state = 1;
    } else if (moby->state == 1) {
        func_00453CE8(&vars->f24);
        if (vars->f24 >= 73) {
            s32 i;

            func_00449A28(&D_00221318, screen_brighten_draw_mp, moby);
            pos = &moby->pos;
            for (i = 0; i < 100; i++) {
                vu0_q up;
                vu0_q drift;
                vu0_q spot;
                f32 yaw, angle;
                s32 life;
                u8 *spark;

                yaw = func_00454208(vec_x(current_hero->fA0) - vec_x(D_00229CC0), vec_y(current_hero->fA0) - vec_y(D_00229CC0));
                func_00472F10(1.0f, 2.0f);
                func_004EB0F8(pos, &up, 0);
                up = resize_limited(&up, 0.3f, 1.0f);
                spot = vu0_add_xyz(vars->f10, up);
                angle = func_00454328(yaw, func_00472F10(0.0f, -6.2831855f));
                flat_velocity(&drift, angle, 0.3f);
                life = (func_00472E70(20, 40) * 5 + 2) / 6;
                spark = func_L00_0061AB40(&spot, &drift, life, 0x4080FF, func_00472E70(-2, -4), 0x70, 0, 168000.0f, 252000.02f, 0.0f, 0);
                if (spark != 0) {
                    spark[2] = *D_00270A18[0x5C / 4];
                }
            }
        } else {
            moby->state = 2;
        }
    } else if (moby->state == 2) {
        vars->f28 += 0.5f;
        D_L01_00221194.value += 0.5f;
        D_L01_00221198.value += 0.7f;
        vars->f28 = vars->f28 < 1.6f ? vars->f28 : 1.6f;
        if (func_00453CE8(&vars->f2C) == 0) {
            vu0_q sphere;
            s32 count;
            s32 j;
            f32 total;


            sphere = moby->pos;
            sphere = vu0_set_w(sphere, vu0_w_const(0x4000));
            if (func_004544C8(&sphere, 100.0f) != -1) {
                if (func_00453CE8(&D_L01_00223C4C) == 0) {
                    func_00449A28(&D_00222BA4, func_L01_00421BB8, moby);
                }
                D_L01_00221190.value += 0.8f;
                vars->f30 -= 4;
                if (vars->f30 < 0) {
                    vars->f30 = 0;
                }
                func_00449A28(&D_00221318, func_L00_005CE9C0, moby);
                func_00449A28(&D_00221318, func_L01_004231F8, moby);
            }
            count = coll_test_sphere(&moby->pos, 0, moby, 0, (1.0f - (f32)vars->f2C / (total = 25.0f)) * 8.0f + 3.0f);
            for (j = 0; j < count; j++) {
                if (func_00476F70(sphere_hit_mobys[j]) || (sphere_hit_mobys[j]->f34 & 0x4000)) {
                    if ((sphere_hit_mobys[j] != current_hero->f2EF0 || sphere_hit_mobys[j]->cls == 0x1068) && sphere_hit_mobys[j]->cls != 0xA5A) {
                        Damage damage;
                        vu0_q away, dir;

                        dir = vu0_sub_xyz(sphere_hit_mobys[j]->pos, moby->pos);
                        dir = vu0_resize_at(&dir, 1.5f);
                        away = dir;
                        dir = vu0_resize_copy(damage.f0, 2.0f);
                        damage.f0 = dir;
                        func_00474B88(&damage, moby, 0x81800, away, 1.0f);
                        damage.f0 = away;
                        damage.f0 = vu0_set_w(damage.f0, vu0_w_bits(0x45AFDF66));
                        damage.f20 = 1;
                        damage.f18 = 5;
                        damage.f19 = 3;
                        damage.f1A = sphere_hit_mobys[j]->cls;
                        moby_damage_queue(sphere_hit_mobys[j], &damage);
                    }
                }
            }
        } else {
            moby->state = 3;
        }
    } else if (moby->state == 3) {
        s32 i;

        for (i = 0; i < 30; i++) {
            Slot *slot = &D_L01_003954E0[i];

            if (slot->f30 == moby) {
                slot->f30 = 0;
            }
        }
        func_0046C6B0(moby);
    }
}
