/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x10];
    s16 f10;
    s16 f12;
    u8 pad14[0x1C - 0x14];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x34 - 0x28];
    f32 f34;
    u8 pad38[0x50 - 0x38];
    f32 f50;
    u8 f54[4];
    u8 pad58[0x5C - 0x58];
    f32 f5C;
    u8 pad60[0x64 - 0x60];
    s32 f64;
    u8 pad68[0x6C - 0x68];
    s32 f6C;
} MissileVars;

struct Moby {
    u8 pad00[0xB8];
    Moby *fB8;
    u8 padBC[0xC0 - 0xBC];
    vu0_q fC0[3];
    f32 fF0[4];
};

typedef struct {
    u8 pad0000[0x2F14];
    s32 f2F14;
} Player;

extern s32 D_0021E824;
extern s32 D_00222B50;
extern u8 sphere_hit_mobys[];
extern Player *hero_pointers[];

extern s32 explosion_spawn(vu0_q, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 sound_play_class_on_moby(s32, s32, Moby *, s32);
extern void func_004EE000(s32);
extern void func_004EE150(void);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, void *);
extern void func_L00_005E8F58(Moby *, vu0_q, u8 *, s32, Moby *, s32, f32, f32, f32, s32, s32, s32);
extern void func_L01_004F88E0(Moby *, MissileVars *);

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z, f32 w) {
    return vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

static __inline__ void set_rows(Moby *moby, const f32 *angle) {
    f32 t[2];
    f32 sa, ca, sb, cb, sc, cc, ss, cs;
    s32 vf15;
    vu0_q q;

    q = vu0_call_c60(angle[0], vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sa = t[0];
    ca = t[1];
    q = vu0_call_c60(angle[1], vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sb = t[0];
    cb = t[1];
    q = vu0_call_c60(angle[2], vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sc = t[0];
    cc = t[1];
    ss = sa * sb;
    cs = ca * sb;
    moby->fC0[0] = make_row(cb * cc, cb * sc, -sb, 0.0f);
    moby->fC0[1] = make_row(cc * ss - ca * sc, ca * cc + ss * sc, cb * sa, 0.0f);
    moby->fC0[2] = make_row(cs * cc + sa * sc, -cc * sa + cs * sc, ca * cb, 0.0f);
}

/* Hurts what stands within a range of a place, in the name of the player. */
static __inline__ s32 hurt_around(Moby *moby, s32 player, vu0_q *place, f32 range) {
    s32 hit;

    if (player >= 0 && hero_pointers[player] != 0) {
        player = hero_pointers[player]->f2F14;
    } else {
        player = -1;
    }
    func_004EE000(player);
    hit = coll_test_sphere(place, range, 0x1000, moby, 0);
    func_004EE150();
    return hit;
}

/* Blows a charge up at a place: measures the blast by the charge, hurts what stands near, draws the flash and sets the object upright. */
s32 func_L01_004F8918(Moby *moby, MissileVars *vars, vu0_q pos) {
    vu0_q spot;
    f32 range, size, wide, thick;
    s32 flags = 0x80800;
    s32 count, hit, i;

    func_L01_004F88E0(moby, vars);
    size = vars->f5C * 0.25f + 1.0f;
    range = vars->f5C * 0.75f + 4.0f;
    vars->f12 = 1;
    vars->f50 = range * 0.14285715f;
    thick = vars->f34 * size;
    sound_play_class_on_moby(5, 0, moby, 0x2038);
    {
        vu0_q up[1];

        up[0] = vu0_rotated_axis();
        spot = vu0_add_xyz(pos, vu0_scale_xyz(up[0], vu0_float_x(range * 0.3f)));
    }
    if (D_0021E824 == 1 || moby->fB8 == 0) {
        flags = 0x80801;
    }
    count = 2;
    if (vars->f5C >= 5.0f) {
        count = 3;
    }
    wide = vars->f5C * 0.5f + 1.5f;
    hit = hurt_around(moby, vars->f24, &spot, range);
    func_L00_005E8F58(moby, spot, sphere_hit_mobys, hit, moby->fB8, flags, thick, wide, wide * 1.5f, 3, count, vars->f20);
    {
        s32 kind = 0;

        if (vars->f5C >= 1.0f) {
            kind = 1;
        }
        for (i = 0; i < 4; i++) {
            vars->f54[i] = 2;
        }
        explosion_spawn(pos, size, kind, 0xA, 0, 5, 5, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0,
                      vars->f64, vars->f6C, vars->f64, vars->f6C, 0, vars->f6C, vars->f1C | 0x7F000000, 0, 0, 0, 0, 0, *(vu0_q *)&D_00222B50);
    }
    vars->f10 = 0;
    moby->fF0[0] = 0.0f;
    moby->fF0[1] = 0.0f;
    set_rows(moby, moby->fF0);
    return 1;
}
