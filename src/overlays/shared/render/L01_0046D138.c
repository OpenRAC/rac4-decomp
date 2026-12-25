/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Vars Vars;

typedef struct Moby {
    u8 pad0[0xC];
    f32 fC;
    vu0_q f10;
    u8 f20;
    u8 pad21[0x34 - 0x21];
    u16 f34;
    u8 pad36[0x6A - 0x36];
    u16 f6A;
    u8 pad6C[0xAC - 0x6C];
    Vars *fAC;
    u8 padB0[8];
    struct Moby *fB8;
} Moby;

typedef struct {
    u8 pad0[0x26E4];
    s32 f26E4;
} Hero;

struct Vars {
    u8 pad0[0x30];
    Moby *f30;
    u8 pad34[0xC];
    Hero *f40;
    s32 f44;
    s32 f48;
    u8 f4C;
    u8 f4D;
    u8 f4E;
    u8 f4F;
    Moby *f50[16];
};

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    s32 f0[14];
} Entry;

extern s32 D_00222A94[2];
extern s32 draw_callbacks[2];
extern s32 D_00222B20[2];
extern vu0_q D_00242360[];
extern Moby *sphere_hit_mobys[];
extern u8 D_003A9790[];
extern void func_00422130(Moby *, Vars *, s16, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern s32 func_0044E100(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, Moby *, u32);
extern s32 timer_tick(s32 *);
extern s32 func_00453568(void *);
extern void func_00461240(s32);
extern void moby_delete(Moby *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 func_00472818(Moby *);
extern void moby_damage_queue_hit(Moby *, Moby *, s32, vu0_q, vu0_q, f32);
extern vu0_q moby_get_random_surface_point(Moby *, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern f32 func_00548478(s32, s32, s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, void *);
extern Entry *func_L00_00701468(s32);
extern void func_L01_0046D8F0(Moby *);
extern void func_L01_0046DBB0(Moby *);
extern void func_L01_00550A08(void *, Moby *, void *, void *, s32, s32, u32, s32);
extern void func_L01_005522C0(void *, vu0_q *, vu0_q *, vu0_q *, s32, f32, f32, f32, f32, s32, s32, f32);
extern void func_L01_00552480(void *, vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 point_light_add_dynamic(vu0_q *, f32, u32, f32);

/* A flat vector of a length at an angle. */
static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(sc[1] * length, sc[0] * length), vu0_pair_const_q(0, 0));
}

/* Lifts a point. */
static __inline__ void raise(vu0_q *point, f32 height) {
    *point = vu0_add_z(*point, vu0_float_x(height));
}

/* Runs an electric blast: it waits, picks up to 16 objects around it, then sends an arc to each of them that hurts it, and
 * arcs without a target to the ground round the object it hangs on. place is read before it is set, as on the disc: only
 * its w is left. The disc copies the weapon's entry and does not use it. */
void func_L01_0046D138(Moby *moby) {
    Vars *vars = moby->fAC;
    s32 i;

    callback_list_append(D_00222A94, func_L01_0046DBB0, moby);
    if (vars->f4C) {
        func_00422130(moby, vars, -1, moby->f20, 0);
    }
    if (timer_tick(&vars->f44)) {
        if (vars->f48 >= 0) {
            func_00461240(vars->f48);
            vars->f48 = -1;
        }
        moby_delete(moby);
        return;
    }
    switch (moby->f20) {
    case 1: {
        f32 range;
        s32 extra;
        s32 n;
        s32 count;

        if (vars->f4C) {
            vars->f48 = point_light_add_dynamic(&moby->f10, 12.0f, 0x80804020, 1.0f);
            sound_play_moby(1, 0, moby);
        }
        range = 12.0f;
        extra = alpha_mod_installed_count(vars->f40->f26E4, vars->f4F, 5);
        if (extra > 0) {
            range += extra;
        }
        n = coll_test_sphere(&moby->f10, range, 1, moby, 0);
        count = 0;
        for (i = 0; i < n; i++) {
            if (sphere_hit_mobys[i]->f34 & 0x4000) {
                if (count < 16) {
                    vars->f50[count] = sphere_hit_mobys[i];
                    count++;
                } else {
                    vars->f50[rand_int(0, 15)] = sphere_hit_mobys[i];
                }
            }
        }
        moby->f20++;
        break;
    }
    case 2:
        if (vars->f4C) {
            Entry entry = *func_L00_00701468(2);
            f32 damage = func_00548478(vars->f40->f26E4, vars->f4F, 0, 1) * 0.5f;
            Vector from;
            Vector still;
            vu0_q xy, way;

            xy = vu0_xy_const(0, 0);
            still.q = vu0_join(xy, vu0_z_const(0));
            for (i = 0; i < 16; i++) {
                if (vars->f50[i]) {
                    Vector to;

                    from.q = vars->f30 ? moby_get_random_surface_point(vars->f30, -1) : moby->f10;
                    to.q = moby_get_random_surface_point(vars->f50[i], -1);
                    func_L01_005522C0(D_00222B20, &from.q, &still.q, 0, 4, 5.0f, 15.0f, 5.0f, 15.0f, 20, 30, 20.0f);
                    func_L01_005522C0(D_00222B20, &to.q, &still.q, 0, 4, 5.0f, 15.0f, 5.0f, 15.0f, 20, 30, 20.0f);
                    func_0044E100(D_00222B20, &from.q, &to.q, vars->f44, 4, 1, D_003A9790, 0, vars->f50[i], 0x80804020);
                    way = vu0_resize_copy_own(0.16666667f, vu0_sub_xyz(to.q, from.q));
                    moby_damage_queue_hit(vars->f50[i], moby->fB8, 0x20800, vars->f50[i]->f10, way, damage);
                } else if (!func_00472818(vars->f30)) {
                    Vector point;
                    Vector place;
                    f32 angle;

                    point.q = vars->f30->f10;
                    raise(&point.q, vars->f30->fC * 0.001953125f);
                    angle = rand_angle();
                    way = at_angle(angle, rand_range(6.0f, 12.0f));
                    place.q = vu0_set_xyz(place.q, way);
                    place.q = vu0_set_z(place.q, vu0_float_x(-vars->f30->fC * 0.001953125f));
                    place.q = vu0_scale_xyz(place.q, vu0_lit_x(2.0f));
                    place.q = vu0_add_xyz(place.q, point.q);
                    if (coll_test_line(&point.q, &place.q, 2, 0, 0)) {
                        Vector start;
                        Vector end;

                        start.q = moby_get_random_surface_point(vars->f30, -1);
                        end.q = D_00242360[0];
                        func_L01_005522C0(D_00222B20, &start.q, &still.q, 0, 4, 5.0f, 15.0f, 5.0f, 15.0f, 20, 30, 20.0f);
                        func_L01_00552480(D_00222B20, &end.q, 0, 0, 2, 50, 80, 5.0f, 7.5f, 5.0f, 7.5f, 0.06f, 0.22f, 15.6f);
                        func_0044E100(D_00222B20, &start.q, &end.q, vars->f44 * 0.5f, 2, 1, D_003A9790, 0, 0, 0x80804020);
                    }
                }
            }
        } else {
            func_L01_00550A08(D_00222B20, moby, &vars->f4D, D_003A9790, vars->f44, vars->f44, 0x80804020, 0);
        }
        moby->f20++;
        break;
    case 3:
        if (moby->f6A >= 5) {
            if (vars->f4C) {
                vars->f4E = 10;
            }
            moby->f20++;
        }
        break;
    }
    if (vars->f4E) {
        callback_list_append(draw_callbacks, func_L01_0046D8F0, moby);
    }
    func_00453568(&vars->f4E);
    moby->f6A++;
}
