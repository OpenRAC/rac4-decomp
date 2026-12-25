/* Not matching yet: SIZE ours 2996 / disc 3000 (tools/try_func.py func_L01_0050D520 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x24];
    f32 f24;
} Class;

typedef struct Moby {
    vu0_q f0;
    vu0_q f10;
    u8 f20;
    u8 pad21[2];
    u8 f23;
    Class *f24;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x54 - 0x36];
    u8 f54;
    u8 f55;
    u8 pad56[0x6A - 0x56];
    u16 f6A;
    u8 pad6C[4];
    f32 f70;
    u8 pad74[0xAC - 0x74];
    void *fAC;
    u8 padB0[8];
    struct Moby *fB8;
    u8 padBC[2];
    u8 fBE;
    u8 padBF;
    vu0_q fC0[3];
} Moby;

typedef struct {
    u8 pad00[0xD0];
    vu0_q fD0;
} Body;

typedef struct {
    u8 pad00[0xA0];
    vu0_q fA0;
    u8 padB0[0x2EF0 - 0xB0];
    Body *f2EF0;
} Player;

/* A colour as a word and as its parts. */
typedef union {
    s32 all;
    u8 part[4];
} Color;

/* What the object that made this one keeps. */
typedef struct {
    u8 pad000[0x6C8];
    s32 f6C8;
    u8 pad6CC[0x734 - 0x6CC];
    s32 f734;
    s32 f738;
    u8 pad73C[0x788 - 0x73C];
    s32 f788;
} Owner;

typedef struct {
    u8 pad000[0x54];
    s32 f54;
    u8 pad058[0x83 - 0x58];
    u8 f83;
    u8 pad084;
    u8 f85;
    u8 pad086[0x288 - 0x86];
    u8 f288;
    u8 pad289[0x440 - 0x289];
    s32 f440;
    f32 f444;
    u8 pad448[0x460 - 0x448];
    f32 f460;
    Color f464;
    s32 f468;
    f32 f46C;
    f32 f470;
    f32 f474;
    f32 f478;
    s32 f47C;
    vu0_q f480;
    s32 f490;
    s32 f494;
    u8 pad498[0x4A4 - 0x498];
    s32 f4A4;
} Vars;

extern Player *D_003660F8[];

extern s32 func_004534D0(s32 *);
extern s32 func_00453C68(s32, s32, f32);
extern void func_0046BDD0(Moby *);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern void func_004700B0(Moby *, s32, s32, s32);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern void func_00473868(Moby *, s32, s32, f32);
extern void func_00473A88(Moby *, s32, s32);
extern f32 func_004756D0(f32, f32, f32);
extern s32 func_00486E68(Moby *);
extern s32 func_004E1F90(s32, s32, Moby *);
extern s32 func_004E2038(s32, s32, Moby *, s32);
extern Moby *func_L01_003F1AB0(Moby *, Player *, const vu0_q *, const vu0_q *, f32, s32, s32, s32, s32, s32);
extern s32 func_L01_0050E0D8(Moby *);
extern void func_L01_0050E338(Moby *);
extern s32 func_L01_0050E650(Moby *, s32);
extern s32 func_L01_0050E7F0(Moby *);
extern void func_L01_0050EDB0(Moby *);
extern void func_L01_005AB390(Moby *, vu0_q);
extern void func_L01_005AB3F8(Moby *, vu0_q, vu0_q, f32, f32);

/* Sets the first flag; says whether it was clear before. */
static __inline__ s32 claim_first(u8 *flags) {
    if ((*flags ^ 1) & 1) {
        *flags |= 1;
        return 1;
    }
    return 0;
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The square of the distance between two points. */
static __inline__ f32 distance_squared(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(a, b);
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

typedef union { vu0_q q; struct { f32 x, y, z, w; } f; } Point;
static __inline__ void first(vu0_q *axes, f32 length) { axes[0] = vu0_resize_at(&axes[0], length); }
static __inline__ vu0_q second_of(const vu0_q *axes, f32 length) {
    vu0_q out, r, sum;
    vu0_q saved[2];
    s32 bits, q;

    vu0_resize_begin(&axes[1], length, vu0_sum_lo_xyz(vu0_mul(out, out), vu0_ones()), r, out, sum, q);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}
static __inline__ void second(vu0_q *axes, f32 length) { axes[1] = second_of(axes, length); }
static __inline__ f32 muzzle_z(const vu0_q *v) { return vu0_lane_z(*v); }
static __inline__ void set_size(Moby *moby, Vars *vars) {
    vars->f46C = 1.0f / vars->f470;
    moby->f70 = moby->f24->f24 * 1.875f * vars->f470;
first(moby->fC0, vars->f46C / (vars->f470 * vars->f470 * vars->f470 * vars->f470)); second(moby->fC0, vars->f46C / (vars->f470 * vars->f470 * vars->f470));
}

/* Shows the object as solid as f460 says. */
static __inline__ void fade(Moby *moby, Vars *vars) {
    moby->f23 = func_00472560((s32)(vars->f460 * 128.0f));
    moby->f34 |= 0x800;
}

/* Moves the object's colour on to another. */
static __inline__ void tint(Moby *moby, Vars *vars, s32 color) {
    vars->f468 = func_00453C68(color, vars->f468, 0.83f);
    { s32 c = vars->f468; s32 b = c >> 16; s32 g = c >> 8; func_004700B0(moby, c & 0xFF, g & 0xFF, b & 0xFF); }
}

/* Takes the object off the owner's count of those that aim at a player. */
static __inline__ void release(Moby *moby, s32 target) {
    Owner *owner = moby->fB8->fAC;

    if (target == 0) {
        owner->f734--;
    } else if (target == 1) {
        owner->f738--;
    }
}

/* Runs a flying gun: grows in, looks for a player, shoots at him, idles, and shrinks away. */
void func_L01_0050D520(Moby *moby) {
    Vars *vars = moby->fAC;
    s32 stop;

    if (func_L01_0050E0D8(moby)) {
        return;
    }
    stop = 0;
    if (moby->fB8 != NULL) {
        stop = ((Owner *)moby->fB8->fAC)->f788 != 0;
    }
    switch (moby->f20) {
    case 0:
        if (claim_first(&moby->fBE)) {
            vars->f468 = 0x80FF0000;
            moby->f34 |= 0x300;
            vars->f460 = 0.0f;
            vars->f470 = 4.0f;
            func_004E2038(5, 0, moby, 0x2510);
        }
        vars->f470 = func_004756D0(1.0f, vars->f470, 0.83f);
        set_size(moby, vars);
        vars->f460 = func_004756D0(1.0f, vars->f460, 0.83f);
        fade(moby, vars);
        tint(moby, vars, vars->f464.all);
        if (moby->f6A > 30) {
            vars->f478 = vars->f460;
            vars->f474 = vars->f470;
            func_004700B0(moby, vars->f464.part[0], vars->f464.part[1], vars->f464.part[2]);
            moby->f23 = 0x80;
            moby->f34 &= 0xF7FF;
            moby->f70 = moby->f24->f24 * 1.875f;
            if (func_00472560(2)) {
                func_00473A88(moby, 1, -1);
            } else {
                func_00473A88(moby, 3, -1);
            }
            moby->f34 &= 0xFCFF;
            if (moby->f54 != 0) {
                func_00473868(moby, 0, 10, 0.0f);
            }
        }
        break;
    case 1:
        if (claim_first(&moby->fBE)) {
            if (vars->f47C == -1 && !func_L01_0050E7F0(moby)) {
                func_00473A88(moby, 3, -1);
            }
        }
        if (vars->f47C == -1) {
            if (distance_squared(vars->f480, moby->f10) < 9.0f) {
                func_00473A88(moby, 3, -1);
            } else {
                vars->f54 = 0;
                vars->f83 = 1;
                func_L01_005AB3F8(moby, vars->f480, vars->f480, vars->f444, 0.15f);
            }
        } else if (!stop) {
            func_00473A88(moby, 2, -1);
        } else {
            func_00473A88(moby, 3, -1);
        }
        func_00486E68(moby);
        break;
    case 2: {
        s32 lost;

        if (claim_first(&moby->fBE)) {
            vars->f440 = 10;
            vars->f494 = 120;
        }
        if (vars->f47C != 0 && vars->f47C != 1) {
            func_00473A88(moby, 1, -1);
            break;
        }
        if (D_003660F8[vars->f47C] == NULL) {
            func_00473A88(moby, 1, -1);
            break;
        }
        if (moby->f54 != 1) {
            func_00473868(moby, 1, 10, 0.0f);
        }
        vars->f85 = 2;
        func_L01_005AB390(moby, vu0_add_xyz(D_003660F8[vars->f47C]->fA0,
                                            vu0_scale_xyz(D_003660F8[vars->f47C]->f2EF0->fD0, vu0_const_x(0xBF000000))));
        func_00486E68(moby);
        if (vars->f494 < 90 && func_004534D0(&vars->f440)) {
            vu0_q muzzle;
            vu0_q way;

            func_0046C978(moby, 0, &muzzle);
            vars->f440 = 10;
            way = vu0_resize_at(&moby->fC0[0], 0.5f);
            {
                f32 d = distance(muzzle, D_003660F8[vars->f47C]->fA0);
                way = vu0_sub_z(way, vu0_float_x((muzzle_z(&muzzle) - 507.0f - 1.5f) * 0.5f / (d + 0.025f)));
            }
            func_L01_003F1AB0(moby, 0, &muzzle, &way, vars->f288, 0x801, 0, 1, 0, 0);
            func_004E1F90(0, 0, moby);
        }
        lost = 0;
        if (moby->f31 == 0 || distance(moby->f10, D_003660F8[vars->f47C]->fA0) < 8.0f
            || !func_L01_0050E650(moby, vars->f47C)) {
            lost = 1;
        }
        if (func_004534D0(&vars->f494) || stop || lost) {
            release(moby, vars->f47C);
            vars->f47C = -1;
            vars->f4A4 = 120;
            if (func_00472560(2)) {
                func_00473A88(moby, 3, -1);
            } else {
                func_00473A88(moby, 1, -1);
            }
        }
        break;
    }
    case 3: {
        s32 kinds[5] = {4, 7, 8, 9, 0};

        if (moby->f55 & 2) {
            s32 kind = kinds[func_00472560(5)];

            if (moby->f54 != kind) {
                func_00473868(moby, kind, 10, 0.0f);
            }
        }
        vars->f85 = 2;
        func_L01_005AB390(moby, D_003660F8[0]->fA0);
        func_00486E68(moby);
        if (claim_first(&moby->fBE)) {
            vars->f490 = func_00472590(60, 200);
        }
        if (func_004534D0(&vars->f490)) {
            func_00473A88(moby, 1, -1);
        }
        if (vars->f47C != -1) {
            func_00473A88(moby, 2, -1);
        }
        break;
    }
    case 4:
        if (claim_first(&moby->fBE)) {
            vars->f468 = vars->f464.all;
            moby->f34 |= 0x300;
            vars->f460 = vars->f478;
            vars->f470 = vars->f474;
            func_L01_0050EDB0(moby);
            release(moby, vars->f47C);
            func_004E2038(7, 0, moby, 0x2510);
        }
        vars->f470 = (vars->f470 - (1.0f - 0.83f)) / 0.83f;
        set_size(moby, vars);
        vars->f460 = (vars->f460 - (1.0f - 0.83f)) / 0.83f;
        fade(moby, vars);
        tint(moby, vars, 0x80FF0000);
        if (moby->f6A > 30) {
            ((Owner *)moby->fB8->fAC)->f6C8--;
            func_0046BDD0(moby);
            return;
        }
        break;
    }
    func_L01_0050E338(moby);
}
