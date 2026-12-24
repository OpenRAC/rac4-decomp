/* Not matching yet: SIZE ours 13432 / disc 13408 (tools/try_func.py func_00417038 --diff). Not part of the build. */
/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vector;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x10];
    f32 f24;
    u8 pad28[0x46 - 0x28];
    u8 f46;
} Class;

struct Vars;

typedef struct Moby {
    u8 pad0[0xC];
    f32 fC;
    vu0_q pos;
    u8 state;
    u8 pad21[2];
    u8 f23;
    Class *cls;
    u8 pad28[4];
    u8 f2C;
    u8 pad2D[3];
    u8 f30;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x60 - 0x36];
    s32 color;
    u8 pad64[3];
    u8 f67;
    u8 pad68[8];
    f32 f70;
    u8 pad74[0x98 - 0x74];
    s32 f98;
    s32 f9C;
    u8 padA0[0xAC - 0xA0];
    struct Vars *vars;
    u8 padB0[8];
    struct Moby *fB8;
    s16 type;
    u8 padBE[0xF0 - 0xBE];
    f32 rot[3];
} Moby;

typedef struct Vars {
    u8 pad0[0x30];
    Moby *f30;
    u8 pad34[0xC];
    vu0_q vel;
    u8 pad50[0x10];
    vu0_q f60;
    u8 pad70[0x10];
    s16 f80;
    s16 f82;
    f32 f84;
    u8 pad88[4];
    Moby *f8C;
    f32 f90;
    u8 f94;
    s16 f96;
    Moby *f98;
    s16 f9C;
    s16 f9E;
    s32 fA0;
    f32 fA4;
    f32 fA8;
    s32 fAC;
    f32 fB0;
    f32 fB4;
    s32 fB8;
    u8 padBC[4];
    u16 fC0;
    s16 fC2;
    u8 fC4;
    u8 fC5;
    s16 fC6;
    u8 padC8[0xC];
    f32 fD4;
    f32 fD8;
    s32 fDC;
    s32 fE0;
    u8 padE4[0x110 - 0xE4];
    vu0_q f110;
    u8 pad120[0x30];
    vu0_q f150;
    u8 pad160[0x1F0 - 0x160];
    u8 f1F0;
    Moby *f1F4;
    s32 f1F8;
    s32 f1FC;
    s32 f200;
} Vars;

typedef struct {
    u8 pad0[0xF0];
    vu0_q fF0;
    u8 pad100[0x404 - 0x100];
    s16 f404;
    u8 pad406[4];
    s16 f40A;
    u8 pad40C[0x22F0 - 0x40C];
    Moby *f22F0;
    u8 pad22F4[0x2663 - 0x22F4];
    u8 f2663;
    u8 pad2664[0x26E4 - 0x2664];
    s32 f26E4;
    u8 pad26E8[0x2E20 - 0x26E8];
    f32 f2E20;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Moby *f2EF0;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 f2F10;
    s32 f2F14;
    u8 pad2F18[0x2FB0 - 0x2F18];
    f32 f2FB0;
} Hero;

struct Unit;

typedef struct {
    u8 pad0[0x1C];
    s32 (*f1C)(struct Unit *, s32);
} Methods;

typedef struct Unit {
    u32 id;
    u8 pad4[0x10];
    Methods *methods;
    u8 pad18[0x2B8 - 0x18];
    struct Unit *f2B8;
    u8 pad2BC[0x25CC - 0x2BC];
    s32 f25CC;
    u8 pad25D0[4];
    s32 f25D4;
    u8 pad25D8[0x2659 - 0x25D8];
    u8 f2659;
    u8 pad265A[0x266D - 0x265A];
    u8 f266D;
    u8 pad266E[0x2DF0 - 0x266E];
    s32 f2DF0;
} Unit;

typedef struct {
    u8 pad0[0x18];
    Moby *hit;
    s32 count;
    Vector pos;
    Vector f30;
    Vector normal;
} Contact;

typedef struct {
    vu0_q v;
    Moby *f10;
    s32 f14;
    u8 f18;
    u8 f19;
    s16 f1A;
    f32 f1C;
    s32 f20;
    s32 pad24[3];
} Damage;

typedef struct {
    u8 pad0[0x20];
    Moby *f20;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} HitSlot;

typedef struct {
    s32 pad0;
    s32 f4;
    u8 pad8[0x54];
    Moby *f5C;
} Link;

typedef struct {
    s32 pad0[9];
    s16 pad24;
    s16 f26;
    s32 pad28[4];
} Item;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *f1C;
} Sound;

typedef struct {
    u8 pad0[0x14];
    f32 f14;
} Body;

typedef struct {
    u8 pad0[0x2E8];
    f32 f2E8;
} Health;

typedef struct {
    u16 pos[3];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 f18;
} Message;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x218 - 0xC];
    s32 f218;
    u8 pad21C[0x258 - 0x21C];
    s32 f258;
    u8 pad25C[0x7F8 - 0x25C];
    u8 f7F8;
} Net;

typedef struct {
    s16 indices[64];
} List;

extern s32 D_0021EDD4;
extern s32 D_0021DDB8;
extern f32 D_00220ED8;
extern s32 D_00220B90;
extern s32 D_00220B88;
extern s32 D_00221280[2];
extern void *D_0022121C;
extern s32 D_00221E60;
extern s32 D_00221E68;
extern Contact D_00239740;
extern HitSlot D_002397C0[];
extern Moby *D_0023EC00[];
extern s32 D_003CFB38[];
extern Moby *D_00264BE0[];
extern List D_0026FA38[];
extern s32 D_002120FC;
extern s32 D_0021DE10;
extern Net D_00172160;

extern void func_0047ECC8(Moby *);
extern s32 func_0047ED10(s32);
extern void func_0046BDD0(Moby *);
extern Hero *func_00510C18(s16);
extern f32 func_00548478(s32, s32, s32, s32);
extern f32 func_00548398(s32, s32, s32, s32);
extern s16 func_0054A7E0(s32, s32);
extern s32 func_0054A788(s32, s32, s32);
extern s32 func_004534D0(s32 *);
extern s32 func_00453508(s16 *);
extern void func_0044EC80(void *, Moby *, vu0_q, s32, s32, s32, f32);
extern Hit *func_00474DD0(Moby *, s32, s32);
extern Unit *func_00510EE0(Moby *);
extern void func_00416D80(Moby *, Hero *, Moby *);
extern Link *func_004765F0(Moby *);
extern void func_00473A88(Moby *, u8, s32);
extern Item *func_00549B00(s32);
extern Item *func_00549AE8(s32);
extern void func_00421CC8(Moby *, Vars *, s16, s32, s32, s32, s32);
extern void func_00422130(Moby *, Vars *, s16, s32, s32);
extern s32 func_004EA370(vu0_q *, vu0_q *, vu0_q *, s32, f32);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004746C8(vu0_q, vu0_q *);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);
extern void func_00492B90(vu0_q *, vu0_q *, u32, f32, f32);
extern u8 *func_00548D28(s32, s32);
extern f32 func_00453940(f32);
extern f32 func_00453B10(f32, f32);
extern void func_004EE000(s32);
extern void func_004EE150(void);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, Moby *, s32);
extern s32 func_00415808(s32, Moby *, s32);
extern void func_00474488(Moby *, Damage *);
extern s32 func_00445488(void);
extern void func_004E8458(s32, s32, s32, f32, f32, f32, f32);
extern Moby *func_00414EC8(void *, u8, u8, f32, f32);
extern void func_00492D80(vu0_q *, vu0_q *, s32, s32);
extern Unit *func_005112C8(Moby *);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern f32 func_00474090(vu0_q);
extern vu0_q func_004FE0E0(vu0_q, vu0_q);
extern vu0_q func_00477B90(f32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00415790(f32, f32, f32);
extern void func_00416F60(Moby *);
extern s32 func_00477FE0(Moby *);
extern void func_0041ACF0(Moby *, vu0_q *, vu0_q *);
extern void func_0041ADF0(Moby *, vu0_q *, f32);
extern f32 func_0041AE88(Moby *, vu0_q *);
extern void func_0041AF20(Moby *);
extern s32 func_00443A38(vu0_q *, s32, Moby *, Damage *, f32);
extern s32 func_004420A0(vu0_q *, s32, Moby *, f32);
extern void func_004757A0(f32 *, f32, f32);
extern void func_00478018(Moby *, Moby *, vu0_q, f32 *, vu0_q *, f32 *);
extern Sound *func_00453EB0(s16);
extern void func_004E1AE8(s32);
extern Health *func_0053CC88(Moby *);
extern s32 func_00512748(Hero *);
extern s32 func_00453C68(s32, s32, f32);
extern s32 func_004E1978(Moby *, s16);
extern s32 func_004E1F90(s32, s32, Moby *);
extern s16 func_00547D58(s32, s32);
extern void func_004742B0(Damage *, Moby *, s32, vu0_q, f32);
extern void func_004796C8(Moby *, f32 *, f32 *, f32, f32, f32);
extern s32 func_00415E88(Moby *);
extern f32 func_00477680(f32);
extern Body *func_00476690(Moby *);
extern void func_005241C0(f32, Unit *, vu0_q *, vu0_q *);
extern void func_01E9E270(s32, s32, s32, s32, s32, Message *);
extern void func_004777C8(Moby *, vu0_q, s32, f32, f32);
extern void func_00477B10(Moby *, List *);
extern void func_00415EC8(Moby *);
extern void func_00415F40(Moby *, Hero *, s32);
extern void func_00416F88(Moby *);
extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern void func_00474C48(Moby *, f32, f32);

/* The collision flags of a mine. */
s32 D_0021E458 = 2;

/* The x, y and z products of a and b added up, in x. saved[1] carries the accumulator. */
#define DOT_X(sum, a, b, saved)                                                                      \
    {                                                                                                \
        vu0_q ones_ = vu0_ones();                                                                    \
        vu0_q product_ = vu0_mul(a, b);                                                              \
        __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product_));                           \
        __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(ones_), "j"(product_), "m"(saved[1]));      \
    }

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    vu0_q sum;

    DOT_X(sum, a, b, saved);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The square root of sum's x lane, through saved. */
#define ROOT(r, sum, saved)                                                   \
    __asm__("vsqrt Q, %2x" : "=m"(saved[1]), "=m"(saved[0]) : "j"(sum));                      \
    saved[0] = sum;                                                           \
    __asm__("vwaitq");                                                        \
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(r) : "m"(saved[1]));                 \
    saved[1] = r;

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum, r;

    DOT_X(sum, v, v, saved);
    ROOT(r, sum, saved);
    return vu0_read_x(r);
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum, r;

    sum = vu0_sum_xy(vu0_mul(v, v));
    ROOT(r, sum, saved);
    return vu0_read_x(r);
}

static __inline__ s32 is_farther(vu0_q a, vu0_q b, f32 limit) {
    return limit < length(vu0_sub_xyz(a, b));
}

/* v with a length of one; a zero vector stays zero. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q saved[2];
    vu0_q *p = &v;
    vu0_q sum, r;
    s32 bits;

    DOT_X(sum, v, v, saved);
    __asm__("qmfc2 %0, %1" : "=r"(bits) : "j"(sum));
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=m"(saved[1]) : "j"(sum), "m"(saved[0]), "r"(bits));
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("lqc2 %0, 0(%1)\n\tvmulq.xyz %0, %0, Q" : "=j"(r) : "r"(p), "m"(*p), "m"(saved[1]));
        *p = r;
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r));
        saved[1] = r;
        v = r;
    }
    return v;
}

static __inline__ void normalize(vu0_q *v) {
    *v = unit(*v);
}

/* v scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resize(vu0_q v, f32 size) {
    vu0_q saved[2];
    vu0_q out, r, sum, scale;
    s32 bits;

    scale = vu0_move_x(size);
    r = vu0_copy(v);
    DOT_X(sum, v, v, saved);
    __asm__("qmfc2 %0, %1" : "=r"(bits) : "j"(sum));
    saved[0] = sum;
    __asm__("vrsqrt Q, %1x, %2x" : "=m"(saved[1]) : "j"(scale), "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r), "m"(saved[1]));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
    }
    return out;
}

/* The z axis. */
static __inline__ vu0_q axis(void) {
    vu0_q saved[1];

    saved[0] = vu0_rotated_axis();
    return saved[0];
}

static __inline__ vu0_q ones(void) {
    vu0_q saved[1];

    vu0_q r;

    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(r));
    saved[0] = r;
    return r;
}

static __inline__ vu0_q mul_z(vu0_q v, vu0_q scale) {
    __asm__("vmulx.z %0, %0, %1x" : "+j"(v) : "j"(scale));
    return v;
}

static __inline__ vu0_q max_z(vu0_q v, vu0_q z) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(z));
    return v;
}

static __inline__ vu0_q copy_z(vu0_q v, vu0_q other) {
    __asm__("vmove.z %0, %1" : "+j"(v) : "j"(other));
    return v;
}

static __inline__ vu0_q load(const vu0_q *v) {
    return *v;
}

static __inline__ vu0_q copy_xyz(vu0_q v, vu0_q other) {
    __asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(other));
    return v;
}

static __inline__ vu0_q difference(vu0_q a, vu0_q b) {
    vu0_q r;
    __asm__("vsub.xyzw %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* The sine and cosine of an angle, in x and y. */
static __inline__ vu0_q sine_cosine(f32 angle) {
    vu0_q pair;
    s32 bits[1];

    __asm__("qmtc2 %1, $vf15" : "=m"(bits[0]) : "r"(vu0_word(angle)));
    __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(pair) : "m"(bits[0]) : "vf15");
    return pair;
}

static __inline__ vu0_q vector(f32 x, f32 y, f32 z, s32 w) {
    return vu0_pack(vu0_pair(vu0_bits(x), vu0_bits(y)), vu0_pair(vu0_bits(z), w));
}

/* v turned about the z axis into the frame at an angle. */
static __inline__ vu0_q turn(vu0_q v, f32 angle) {
    f32 sc[2];
    f32 x, y, z;
    vu0_q r, out;

    r = sine_cosine(angle);
    sc[0] = vec_x(r);
    sc[1] = vec_y(r);
    x = vec_x(v);
    y = vec_y(v);
    z = vec_z(v);
    return copy_xyz(out, vector(x * sc[1] + y * sc[0], y * sc[1] - x * sc[0], z, 0));
}

/* Tilts the object towards a surface with this normal. */
static __inline__ void tilt(Moby *moby, vu0_q normal, f32 step) {
    vu0_q r = turn(normal, moby->rot[2]);
    f32 x = vec_x(r);
    f32 y = vec_y(r);
    f32 z = vec_z(r);

    moby->rot[0] = func_00415790(moby->rot[0], -func_004539F0(__builtin_sqrtf(x * x + z * z), y), step);
    moby->rot[1] = func_00415790(moby->rot[1], func_004539F0(z, x), step);
}

/* The last hit on the object, if it is in the mask. */
static __inline__ Hit *last_hit(Moby *moby, s32 mask, s32 kind) {
    if (moby->f2C == 0xFF || (&D_002397C0[0] + moby->f2C)->moby != moby) {
        return 0;
    }
    return func_00474DD0(moby, mask, kind);
}

/* The unit of an object when it is a player, else 0. */
static __inline__ Unit *player_of(Moby *moby) {
    Unit *unit = func_005112C8(moby);
    Unit *player = 0;

    if (unit != 0) {
        player = ((unit->id & D_00220B90) >> D_00220B88) ? 0 : unit;
    }
    return player;
}

/* Moves a player's position down to its body. */
static __inline__ void lower(Moby *moby, Body *body, vu0_q *out, vu0_q *pos) {
    Unit *player = player_of(moby);

    if (player != 0) {
        func_005241C0(-body->f14, player, out, pos);
    }
}

static __inline__ s32 sound_playing(Moby *moby, s32 id) {
    s32 playing = 0;
    Sound *sound = func_00453EB0(id);

    if (sound != 0 && sound->f1C == moby) {
        playing = sound->f10 != 0;
    }
    return playing;
}

static __inline__ void stop_sound(Moby *moby, Vars *vars) {
    Sound *sound = func_00453EB0(vars->fAC);

    if (sound != 0 && sound->f1C == moby && sound->f10 != 0) {
        func_004E1AE8(vars->fAC);
        vars->fAC = -1;
    }
}

static __inline__ void reset_color(Moby *moby, Vars *vars) {
    moby->color = vars->f1F8;
    if (vars->f1FC == 2) {
        moby->color = func_0047ED10(0x80);
    }
}

/* The hero's damage upgrades. */
static __inline__ s32 upgrades(Hero *hero) {
    return hero != 0 ? func_0054A788(hero->f26E4, 6, 4) : 0;
}

/* Whether a surface material keeps nothing on it. */
static __inline__ s32 is_loose(s32 material) {
    switch (material) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 11:
    case 12:
    case 13:
        return 1;
    }
    return 0;
}

static __inline__ f32 clamp_fade(s32 start, f32 length) {
    f32 t = (f32)(D_0021DDB8 - start) / length;

    t = t < 1.0f ? t : 1.0f;
    t = t > 0.0f ? t : 0.0f;
    return t;
}

static __inline__ u16 pack_coordinate(f32 x) {
    u16 word[1];

    x = x < 1024.0f ? x : 1024.0f;
    x = x > 0.0f ? x : 0.0f;
    word[0] = (s32)(x * 64.0f);
    return word[0];
}

static __inline__ void pack_position(u16 *out, vu0_q v) {
    out[0] = pack_coordinate(vec_x(v));
    out[1] = pack_coordinate(vec_y(v));
    out[2] = pack_coordinate(vec_z(v));
}

/* Updates a thrown mine: flight, water, landing or sticking to a surface, arming, homing on the nearest target and going off. */
void func_00417038(Moby *moby) {
    Vars *vars = moby->vars;
    Hero *hero;
    s32 moving;
    s32 line_hit;
    vu0_q dir, prev, hover;
    f32 f, k;

    if (vars->f1FC == 0) {
        if (D_0021EDD4 != 1 || moby->state != 0) {
            moby->f23 = 0x80;
        }
    } else {
        moby->f23 = 0x60;
        moby->flags |= 0xA00;
        func_0047ECC8(moby);
        if (vars->f1FC == 2) {
            moby->color = func_0047ED10(0x80);
        }
    }
    f = 0.0f;
    moving = 0;
    if (vars->fC0 >= 10) {
        func_0046BDD0(moby);
        return;
    }
    hero = func_00510C18(vars->fC0);
    if (hero == 0 || hero->f2EF0 == 0 || hero->f2EF0->state == 0xFE || hero->f2EF0->state == 0xFD ||
        moby->fB8->type != hero->f2EF0->type || moby->fB8 != hero->f2EF0) {
        func_00415F40(moby, hero, 0);
        return;
    }
    if (moby->state == 0) {
        vars->fDC = hero->f40A;
        vars->fD4 = func_00548478(hero->f26E4, 6, 0, (s32)hero->f2FB0);
        if (vars->fD4 == 0.0f) {
            vars->fD4 = func_00548398(6, 0, 0, 1);
        }
        vars->fD8 = func_00548478(hero->f26E4, 6, 1, (s32)hero->f2FB0);
        if (vars->fD8 == 0.0f) {
            vars->fD8 = func_00548398(6, 0, 1, 1);
        }
        vars->fE0 = 0;
        if (func_0054A7E0(hero->f26E4, 6) == 3) {
            vars->fE0 |= 0x800000;
        }
        if (func_0054A7E0(hero->f26E4, 6) == 7) {
            vars->fE0 |= 0x80;
        }
        if (func_0054A7E0(hero->f26E4, 6) == 8) {
            vars->fE0 |= 0x40;
        }
        if (func_0054A7E0(hero->f26E4, 6) == 6) {
            vars->fE0 |= 0x100;
        }
        if (func_0054A7E0(hero->f26E4, 6) == 5) {
            vars->fE0 |= 0x400;
        }
        vars->fC6 = 0;
        if (func_0054A7E0(hero->f26E4, 6) == 1) {
            vars->fC6 = 2;
        }
        if (func_0054A7E0(hero->f26E4, 6) == 4) {
            vars->fC6 = 0x10;
        }
        if (func_0054A7E0(hero->f26E4, 6) == 2) {
            vars->fC6 = 4;
        }
        if (D_0021EDD4 == 1) {
            moby->f98 = 0;
        }
    } else {
        if (D_0021EDD4 == 1) {
            moby->f98 = moby->cls->f10;
        }
        if ((f32)vars->fDC > 0.0f && func_004534D0(&vars->fDC) == 2) {
            vars->fD4 *= 0.25f;
            vars->fD8 *= 0.25f;
        }
    }
    if ((f32)vars->fDC > 0.0f) {
        func_0044EC80(D_00221280, moby, pcpyld_asm(0, pextlw_asm(0, 0)), 0xFFFF, moby->color, 0, 0.6f);
    }
    {
        Hit *hit = last_hit(moby, 0x0FFFFFFF, 0);

        if (hit != 0 && (hit->f20 == 0 || (hit->f20->type != 0x268B && hit->f20->type != 0x1099)) && moby->state != 0) {
            s32 ok = 1;

            if (hit->f20 != 0) {
                Unit *unit = func_00510EE0(hit->f20);

                if (unit != 0 && hit->f20->type != 0x23FA && unit->methods->f1C(unit, hero->f2F14)) {
                    ok = 0;
                }
            }
            if (ok) {
                if (D_0021EDD4 == 1) {
                    vars->fC5 = 1;
                }
                func_00416D80(moby, hero, 0);
            }
        }
    }
    moby->f2C = 0xFF;
    if (moby->state == 0x20) {
        if (vars->f30 == 0 || vars->f30->state == 0xFE || vars->f30->state == 0xFD || func_004765F0(vars->f30) == 0 ||
            (func_004765F0(vars->f30)->f4 & 0x100)) {
            func_00473A88(moby, 0x80, -1);
        } else {
            Item item = *func_00549B00(2);

            func_00421CC8(moby, vars, item.f26, 0x10, 0x40, 0x80, 1);
        }
        if (moby->state == 0x80) {
            func_00415F40(moby, hero, 0);
        }
        return;
    }
    if (moby != 0 && hero != 0 && moby->state == 0x40) {
        if (vars->f30 == 0 || vars->f30->state == 0xFE || vars->f30->state == 0xFD || func_004765F0(vars->f30) == 0 ||
            (func_004765F0(vars->f30)->f4 & 0x100) || (vars->f30->flags & 1)) {
            func_00473A88(moby, 0x80, -1);
        } else {
            Item item = *func_00549B00(2);

            func_00422130(moby, vars, item.f26, 0x80, 1);
        }
        if (moby->state == 0x80) {
            func_00415F40(moby, hero, 0);
        }
        return;
    }
    dir = unit(vars->f60);
    if (hero != 0 && moby->state == 0 &&
        (hero->f2663 != 0 || hero->f2EF0->f23 < 0x40 || hero->f2E20 <= 0.0f || (f32)hero->f404 > 0.0f)) {
        moby->flags |= 0x41;
    } else {
        moby->flags &= ~0x41;
    }
    if (hero == 0 ||
        (!(hero->f22F0 != 0 && (hero->f22F0->type == 0x1098 || hero->f22F0->type == 0x2094)) && moby->state == 0)) {
        func_00415EC8(moby);
        return;
    }
    if (moby->state == 0) {
        if (hero->f22F0 == 0 || (hero->f22F0->type != 0x1098 && hero->f22F0->type != 0x2094)) {
            func_00415EC8(moby);
        }
        return;
    }
    moby->flags &= ~0x100;
    prev = load(&moby->pos);
    if (!(moby->state & 4)) {
        if (vars->f94 == 0) {
            if (func_004EA370(&vars->f60, &moby->pos, &vars->vel, vars->f82 == -1, 0.0032777779f)) {
                vars->f82 = -1;
            } else {
                vars->f82 = 1;
            }
            moby->pos = vu0_add_xyz(vars->vel, moby->pos);
        } else {
            vars->vel = vu0_sub_z(vars->vel, vu0_const_x(0x398EB90D));
            if (func_00472560(5) == 0) {
                vu0_q up;
                f32 height = func_004746C8(moby->pos, &up);

                up = vu0_scale_xyz(vars->vel, vu0_const_x(0x3E800000));
                func_00492B90(&moby->pos, &up, 0x88A0A0A0, func_004725D8(0.05f, 0.1f) * 210000.0f, height);
            }
        }
    }
    {
        Damage damage;
        s32 extra;
        vu0_q up, side;

        damage.f10 = moby;
        damage.f14 = vars->fE0 | 0x81801;
        damage.f20 = 1;
        damage.f1C = vars->fD4;
        damage.v = vars->vel;
        if (vars->f82 == -1) {
            up = unit(vars->f60);
        } else {
            up = axis();
        }
        unit(damage.v);
        side = unit(vu0_cross_xyz(up, damage.v, up));
        damage.v = unit(vu0_cross_xyz(side, up, side));
        damage.v = vu0_add_xyz(damage.v, up);
        damage.v = vu0_set_w(damage.v, vu0_w_bits(0x45AFDF66));
        damage.f18 = 2;
        damage.f19 = func_00548D28(6, 0)[0x2F];
        if (D_0021EDD4 == 1) {
            damage.f19 = 3;
        }
        damage.f1A = moby->type;
        extra = upgrades(hero);
        if (extra > 0) {
            damage.f14 |= 0x20;
            damage.f19 += extra;
            damage.v = vu0_scale_xyz(damage.v, vu0_float_x(extra * D_00220ED8 + 1.0f));
        }

        if ((moby->state & 4) || vars->f80 < 0xD2) {
            vu0_q lift;

            if (vars->f82 == -1) {
                hover = vars->f60;
            } else {
                hover = axis();
            }
            lift = resize(hover, 0.7f);
            hover = lift;
            f = clamp_fade(vars->fB8, 6.0f);
            hover = vu0_add_xyz(lift, resize(hover, vars->fB0 * func_00453940(vars->fB4) * f));
            moby->pos = vu0_sub_xyz(moby->pos, hover);
        } else {
            hover = 0;
        }
        line_hit = 0;
        if (D_0021EDD4 == 1) {
            func_004EE000(hero->f2F14);
        }
        if (!(moby->state & 4)) {
            line_hit = func_00441088(&prev, &moby->pos, 0, moby, 0);
            if (!(D_00239740.hit != 0 &&
                  ((D_00239740.hit->type == moby->type && D_00239740.hit != vars->f1F4) ||
                   func_00415808(hero->f2F14, D_00239740.hit, 0)))) {
                line_hit = func_00441088(&prev, &moby->pos, D_0021E458, moby, 0);
            }
            if (line_hit) {
                moby->flags |= 0x4000;
            }
            moby->pos = vu0_add_xyz(moby->pos, hover);
        }
        if (D_0021EDD4 == 1) {
            func_004EE150();
        }
        if (!(moby->state & 4)) {
            if (line_hit) {
                s32 can;
                vu0_q vel;
                f32 vz;

                can = func_00415808(hero->f2F14, D_00239740.hit, 0) != 0;
                if (can) {
                    f32 reach = 6.0f;

                    f = length(vu0_sub_xyz(D_00239740.hit->pos, moby->pos));
                    damage.f1C = vars->fD8 + (reach - f) / reach * (vars->fD4 - vars->fD8);
                    if (damage.f1C > 0.0f && func_0054A7E0(hero->f26E4, 6) != 2) {
                        func_00474488(D_00239740.hit, &damage);
                    }
                }
                vel = vars->vel;
                if (func_00445488() == 2) {
                    vz = dot(vars->vel, unit(*(vu0_q *)&D_00239740.normal));
                } else {
                    vz = vec_z(vel);
                }
                if (vars->f94 == 0 && func_00445488() == 0 && vz < 0.0f) {
                    vu0_q splash;
                    vu0_q drop;
                    Moby *ring;
                    s32 i;

                    func_004E8458(D_00221E60, D_00221E68, 1, vec_x(moby->pos), vec_y(moby->pos), 0.5f, -0.35f);
                    vars->vel = vu0_zero();
                    vars->f94 = 1;
                    vars->vel = vu0_set_z(vars->vel, vu0_const_x(0xBCCCCCCE));
                    splash = moby->pos;
                    splash = copy_z(splash, *(vu0_q *)&D_00239740.pos);
                    ring = func_00414EC8(&splash, 3, 0, 2.0f, 1.025f);
                    if (ring != 0) {
                        ring->f23 = 0x70;
                    }
                    for (i = 0; i < 16; i++) {
                        f32 angle = func_00472690();
                        f32 size = func_004725D8(0.0f, 0.0500000045f);
                        f32 sc[2];
                        f32 x, y;
                        vu0_q pair;
                        s32 life;

                        pair = sine_cosine(angle);
                        sc[0] = vec_x(pair);
                        sc[1] = vec_y(pair);
                        y = sc[0] * size;
                        x = sc[1] * size;
                        drop = pcpyld_asm(pextlw_asm(0, vu0_bits(func_004725D8(0.0500000045f, 0.10833334f))), pextlw_asm(vu0_bits(y), vu0_bits(x)));
                        life = func_00472590(0x5A, 0x78);
                        func_00492D80(&splash, &drop, func_00472560(2), life);
                    }
                } else if (vars->f94 != 0 || func_00445488() != 0) {
                    if (D_00239740.hit != 0 && can && D_00239740.hit->type != moby->type && hero != 0 &&
                        D_00239740.hit != hero->f2EF0) {
                        func_00416D80(moby, hero, D_00239740.hit);
                        if (moby->state != 1) {
                            Unit *player;

                            moby->pos = *(vu0_q *)&D_00239740.pos;
                            player = player_of(moby);
                            if (player == 0 || player->f2659 == 0) {
                                moby->pos = vu0_set_z(moby->pos, vu0_float_x(func_00473FE8(moby->pos, 0, 0, 0.5f, 32.0f)));
                            }
                            moby->pos = vu0_add_xyz(moby->pos, hover);
                        }
                    } else if (D_00239740.hit != 0 && D_00239740.hit->type == moby->type) {
                        *(vu0_q *)&D_00239740.normal = vu0_sub_xyz(moby->pos, D_00239740.hit->pos);
                        if (D_0021EDD4 != 1 && vars->f1F0 != 0 && vars->f1F4 != 0 && vars->f1F4->type == moby->type &&
                            vars->f1F4->state != 0xFE && vars->f1F4->state != 0xFD) {
                            vu0_q away;

                            normalize((vu0_q *)&D_00239740.normal);
                            vars->vel = func_004FE0E0(vars->vel, *(vu0_q *)&D_00239740.normal);
                            vars->vel = vu0_scale_xyz(vars->vel, vu0_const_x(0x3ECCCCCD));
                            away = func_00477B90(1.0f);
                            away = vu0_set_z(away, vu0_float_x(func_004725D8(0.3f, 0.5f)));
                            away = resize(away, func_004725D8(0.0500000045f, 0.083333336f));
                            vars->vel = vu0_add_xyz(vars->vel, away);
                        } else {
                            normalize((vu0_q *)&D_00239740.normal);
                            vars->vel = func_004FE0E0(vars->vel, *(vu0_q *)&D_00239740.normal);
                            vars->vel = vu0_scale_xyz(vars->vel, vu0_const_x(0x3ECCCCCD));
                        }
                        k = 0.05235988f;
                        tilt(moby, *(vu0_q *)&D_00239740.normal, k);
                        moby->pos = prev;
                        func_00416F60(moby);
                        vars->f1F4 = D_00239740.hit;
                        vars->f1F0 = func_00472590(10, 25);
                    } else if ((D_00239740.hit != 0 && hero != 0 && D_00239740.hit != hero->f2EF0) || D_00239740.count > 0) {
                        s32 loose = is_loose(func_00445488());

                        if (vars->f94 != 0 || loose) {
                            func_00416D80(moby, hero, D_00239740.hit);
                            moby->pos = *(vu0_q *)&D_00239740.pos;
                            moby->pos = vu0_add_xyz(moby->pos, hover);
                            resize(func_004FE0E0(vars->vel, *(vu0_q *)&D_00239740.normal), 0.033333335f);
                            dir = unit(*(vu0_q *)&D_00239740.normal);
                        } else {
                            vu0_q land, push, normal;
                            f32 facing;
                            s32 stick;

                            land = *(vu0_q *)&D_00239740.pos;
                            if (D_00239740.hit != 0) {
                                moving = func_00477FE0(D_00239740.hit);
                            }
                            moby->pos = *(vu0_q *)&D_00239740.pos;
                            push = resize(*(vu0_q *)&D_00239740.normal, 0.0026944445f);
                            moby->pos = vu0_add_xyz(moby->pos, push);
                            vars->vel = func_004FE0E0(vars->vel, *(vu0_q *)&D_00239740.normal);
                            vars->vel = vu0_scale_xyz(vars->vel, vu0_const_x(0x3F19999A));
                            normal = unit(*(vu0_q *)&D_00239740.normal);
                            facing = dot(normal, dir);
                            if (func_00445488() == 2) {
                                vars->f60 = resize(*(vu0_q *)&D_00239740.normal, 0.0032777779f);
                                f = dot(vars->vel, normal) * 0.5f;
                                vars->vel = vu0_add_xyz(vars->vel, resize(*(vu0_q *)&D_00239740.normal, -f));
                                if (vars->fB0 == 0.0f) {
                                    vars->fB0 = f * 4.0f;
                                    vars->fB4 = vz > 0.0f ? 0.7853982f : -2.3561945f;
                                    vars->fB8 = D_0021DDB8;
                                }
                            } else {
                                vars->vel = mul_z(vars->vel, vu0_const_x(0x3F000000));
                                if (vars->fB0 == 0.0f) {
                                    f32 angle;

                                    vars->fB0 = fabs_asm(vec_z(vel)) * 2.0f;
                                    angle = -2.3561945f;
                                    if (vec_z(vel) > 0.0f) {
                                        angle = 0.7853982f;
                                    }
                                    vars->fB4 = angle;
                                    vars->fB8 = D_0021DDB8;
                                }
                            }
                            stick = 0;
                            if (facing > 0.70700002f && vz < 0.0f) {
                                if (func_00445488() == 2) {
                                    vu0_q ground;

                                    func_0041ACF0(moby, &ground, &moby->pos);
                                    if (dot(vu0_sub_xyz(ground, moby->pos), normal) > 0.0f) {
                                        moby->pos = ground;
                                    }
                                    vars->vel = vu0_add_xyz(vars->vel, resize(*(vu0_q *)&D_00239740.normal, dot(vars->vel, normal) * -2.0f));
                                    stick = 1;
                                } else {
                                    f32 z = func_00473FE8(moby->pos, 0, 0, 0.5f, 32.0f);

                                    if (D_0021DE10 == 0x30) {
                                        z = func_00474090(moby->pos);
                                    }
                                    moby->pos = max_z(moby->pos, vu0_float_x(z));
                                    vars->vel = mul_z(vars->vel, vu0_const_x(0xBF800000));
                                }
                                if (length(vars->vel) < 0.008333334f || moving != 0) {
                                    s32 n;
                                    s32 i;

                                    qzero(&vars->vel);
                                    moby->f30 = 0x40;
                                    moby->state |= 4;
                                    n = func_00443A38(&moby->pos, D_0021E458, moby, 0, 0.35f);
                                    for (i = 0; i < n; i++) {
                                        if (player_of(D_0023EC00[i]) != 0) {
                                            func_00415F40(moby, hero, 0);
                                            return;
                                        }
                                    }
                                    moby->f98 = moby->cls->f10;
                                    moby->f9C = 0;
                                    if (D_00239740.hit != 0 && moving != 0) {
                                        vars->f8C = D_00239740.hit;
                                    }
                                    if (stick) {
                                        vars->f82 = -1;
                                    }
                                } else {
                                    moby->pos = vu0_add_xyz(moby->pos, hover);
                                }
                            } else {
                                moby->pos = vu0_add_xyz(moby->pos, hover);
                            }
                            normal = vu0_add_xyz(resize(push, 0.01f), land);
                            if (func_00441088(&normal, &moby->pos, D_0021E458, 0, 0)) {
                                moby->pos = *(vu0_q *)&D_00239740.pos;
                            }
                            k = 0.05235988f;
                            tilt(moby, *(vu0_q *)&D_00239740.normal, k);
                        }
                    }
                }
            }
        } else {
            vu0_q ground;

            if (vars->f1FC == 0) {
                func_004757A0(&moby->f70, moby->cls->f24 * 1.85f, moby->cls->f24 * 0.05f);
            }
            func_0041ACF0(moby, &ground, &moby->pos);
            if (vars->f8C != 0) {
                if (vars->f8C->state == 0xFE) {
                    moby->f67 = 1;
                    vars->f8C = 0;
                } else if (vars->f8C->state == 0xFD) {
                    moby->f67 = 1;
                    vars->f8C = 0;
                } else if (D_00239740.hit != 0) {
                    moving = func_00477FE0(D_00239740.hit);
                    if (moving != 0) {
                        func_00478018(moby, vars->f8C, moby->pos, moby->rot, &moby->pos, moby->rot);
                    }
                    if (length(vu0_sub_xyz(moby->pos, ground)) < 0.2f) {
                        moby->pos = ground;
                        vars->f80 = 0;
                        if (D_00239740.hit != 0) {
                            moving = func_00477FE0(D_00239740.hit);
                            if (moving != 0) {
                                vars->f8C = D_00239740.hit;
                            }
                        }
                    }
                }
                if (moving == 0) {
                    moby->state = 1;
                    stop_sound(moby, vars);
                    func_0041AF20(moby);
                    vars->f8C = 0;
                    vars->f80 = 0xDC;
                }
            } else if (!(moby->state & 0x10)) {
                if (length(vu0_sub_xyz(moby->pos, ground)) < 0.2f) {
                    moby->pos = ground;
                    vars->f80 = 0;
                    if (D_00239740.hit != 0 && func_00477FE0(D_00239740.hit) != 0) {
                        vars->f8C = D_00239740.hit;
                    }
                } else {
                    moby->state = 1;
                    stop_sound(moby, vars);
                    reset_color(moby, vars);
                    func_0041AF20(moby);
                    vars->f80 = 0xDC;
                }
            }
            {
                s32 lost = 0;

                if (vars->f98 != 0) {
                    Unit *player = player_of(vars->f98);
                    Health *health;

                    if (player != 0 && (player->f25D4 == 0x14 || player->f25CC == 0x7A || player->f2DF0 != 0)) {
                        lost = 1;
                    }
                    health = func_0053CC88(vars->f98);
                    if (health != 0 && health->f2E8 <= 0.0f) {
                        lost = 1;
                    }
                }
                if (!(vars->f98 != 0 && vars->f98->state != 0xFE && vars->f98->state != 0xFD && lost == 0 &&
                      (vars->f98->flags & 0x1000))) {
                    if (moby->state & 0x10) {
                        moby->state = 1;
                        stop_sound(moby, vars);
                        reset_color(moby, vars);
                        func_0041AF20(moby);
                        vars->f98 = 0;
                        vars->f80 = 0xDC;
                        vars->f110 = ones();
                        vars->f150 = ones();
                        vars->fC4 = 0;
                        if (D_0021EDD4 == 1) {
                            moby->f67 = 1;
                        }
                    }
                }
            }
            if (vars->f98 != 0 && (moby->state & 0x10)) {
                Damage touch;
                s32 extra;
                vu0_q step, point;
                f32 gain, limit;

                vars->f90 = func_00453B10(vars->f90, 0.31997705f);
                if (D_0021EDD4 == 1) {
                    moby->color = func_00453C68(D_003CFB38[func_00512748(hero)], 0x80FFFFFF, func_00453940(vars->f90) * 0.5f + 0.5f);
                } else if (vars->f1FC == 2) {
                    moby->color = func_0047ED10(0x80);
                } else {
                    moby->color = func_00453C68(0x8000FFFF, 0x800000FF, func_00453940(vars->f90) * 0.5f + 0.5f);
                }
                if (func_004E1978(moby, vars->fAC) == 0) {
                    vars->fAC = func_004E1F90(1, 4, moby);
                }
                if (D_0021EDD4 == 1) {
                    if (func_00547D58(hero->f26E4, 6) == 0) {
                        gain = 0.0022222223f;
                        limit = 0.13333334f;
                    } else {
                        gain = 0.006666667f;
                        limit = 0.20000002f;
                    }
                } else {
                    gain = 0.0111111114f;
                    limit = 0.40000004f;
                }
                vars->f84 += gain;
                if (vars->f84 > limit) {
                    vars->f84 = limit;
                }
                if (vars->f96 == 1) {
                    func_0041ADF0(moby, &moby->pos, 0.05f);
                    if (func_00453508(&vars->f9E)) {
                        vars->f9E = 7;
                        vars->f96 = 2;
                    }
                } else if (vars->f96 == 2) {
                    func_0041ADF0(moby, &moby->pos, -0.05f);
                    if (func_00453508(&vars->f9E)) {
                        vars->f96 = 0;
                    }
                }
                step = vu0_sub_xyz(vars->f98->pos, moby->pos);
                step = resize(step, vars->f84);
                moby->pos = vu0_add_xyz(moby->pos, step);
                touch.f19 = 3;
                func_004742B0(&touch, moby, 0x801, step,
                              hero != 0 ? func_00548478(hero->f26E4, 6, 0, (s32)hero->f2FB0) : func_00548398(6, 0, 0, 1));
                touch.f19 = func_00548D28(6, 0)[0x2F];
        if (D_0021EDD4 == 1) {
            touch.f19 = 3;
        }
                touch.f14 = vars->fE0;
                extra = upgrades(hero);
        if (extra > 0) {
            touch.f14 |= 0x20;
            touch.f19 += extra;
            touch.v = vu0_scale_xyz(touch.v, vu0_float_x(extra * D_00220ED8 + 1.0f));
        }
                point = moby->pos;
                func_0041ADF0(moby, &point, 0.35f);
                if (func_0054A788(hero->f26E4, 6, 5) > 0) {
                    Item item = *func_00549AE8(5);
                }
                if (D_0021EDD4 == 1) {
                    func_004EE000(hero->f2F14);
                }
                if (func_00443A38(&point, 0x1000, moby, &touch, 0.55f)) {
                    Moby *hit = D_00239740.hit;

                    if (hit != 0 && (hit->flags & 0x1000) && hit->type != 0x363 && hit->type != 0x1099 &&
                        hit->type != 0x458 && hit->type != 0x365 && hit->type != 0x367) {
                        moby->f67 = 1;
                    }
                }
                if (D_0021EDD4 == 1) {
                    func_004EE150();
                }
                point = moby->pos;
                func_0041ADF0(moby, &point, 0.45f);
                if (D_0021EDD4 == 1) {
                    func_004EE000(hero->f2F14);
                }
                if (func_004420A0(&point, D_0021E458, moby, 0.45f)) {
                    moby->pos = vu0_add_xyz(moby->pos, vu0_sub_xyz(*(vu0_q *)&D_00239740.f30, point));
                }
                if (D_0021EDD4 == 1) {
                    func_004EE150();
                }
                if (func_00453508(&vars->f9C)) {
                    moby->f67 = 1;
                }
            }
            func_004796C8(moby, &vars->fA4, &vars->fA8, 0.5235988f, 0.008726647f, 0.0049451f);
            if (moby->state & 4) {
                vars->vel = vu0_sub_xyz(moby->pos, prev);
            }
        }
    if (vars->f1FC != 0 && vars->f200 > 0 && vars->f80 > 0) {
        func_0044EC80(D_00221280, moby, 0, 0xFFFF, -1, 0, 1.0f);
    }
    if (!(moby->state & 2) && func_00453508(&vars->f80)) {
        moby->state |= 2;
        vars->f98 = 0;
    }
    {
        Hit *hit = last_hit(moby, 0x81800, 0);

        if (hit != 0 && func_00415E88(hit->f20) == 0 && hit->f20->type != moby->type) {
            s32 ok = 1;
            Unit *unit = func_00510EE0(hit->f20);

            if (unit != 0) {
                unit->methods->f1C(unit, hero->f2F14);
                ok = 0;
            }
            if (ok) {
                moby->f67 = 1;
            }
        }
    }
    moby->f2C = 0xFF;
    if (moby->state & 4) {
        if (vars->fB0 > 0.05f) {
            vars->fB0 *= 0.988f;
            if (vars->fB0 < 0.05f) {
                vars->fB0 = 0.05f;
            }
        }
        f = clamp_fade(vars->fB8, 6.0f);
        vars->fB4 = func_00453B10(vars->fB4, 0.104719765f);
        if (vars->f82 == -1) {
            vu0_q lift;

            lift = resize(vars->f60, 0.7f);
            moby->pos = vu0_add_xyz(moby->pos, lift);
            lift = resize(lift, vars->fB0 * func_00453940(vars->fB4) * f);
            moby->pos = vu0_add_xyz(moby->pos, lift);
        } else {
            moby->pos = vu0_add_z(moby->pos, vu0_float_x(vars->fB0 * func_00453940(vars->fB4) * f));
            moby->pos = vu0_add_z(moby->pos, vu0_const_x(0x3F333333));
        }
    }
    if (moby->state & 2) {
        moby->rot[0] = func_00477680(moby->rot[0] + 0.1f);
        moby->rot[2] = func_00477680(moby->rot[2] + 0.1f);
        if (!(moby->state & 4)) {
            moby->f67 = 1;
            goto done;
        }
        {
            s32 near = 0;

            if (hero != 0 && length_xy(vu0_sub_xyz(hero->fF0, moby->pos)) < 1.4f &&
                fabs_asm(func_0041AE88(moby, &hero->fF0)) < 0.9f) {
                near = (moby->state & 0x10) != 0;
            }
            if ((u8)near) {
                moby->f67 = 1;
                goto done;
            }
        }
        if ((D_0021DDB8 & 3) == (((s32)moby >> 8) & 3)) {
            vu0_q point;
            Moby *target;
            Moby **list;
            Moby *best = 0;
            f32 best_distance = 0.0f;
            f32 range = 12.0f;

            for (list = D_00264BE0; (target = *list) != 0; list++) {
                Body *body;
                Health *health;
                f32 distance;

                if (target->f98 == 0) {
                    continue;
                }
                if (target->cls->f46 != 5 && target->cls->f46 != 0xD && target->cls->f46 != 1 && target->cls->f46 != 0x10) {
                    continue;
                }
                if (target->type == 0x20D7) {
                    continue;
                }
                body = func_00476690(target);
                if (body != 0) {
                    point = target->pos;
                    lower(target, body, &point, &target->pos);
                } else {
                    point = target->pos;
                }
                if ((u8)is_farther(moby->pos, point, range + 4.0f)) {
                    continue;
                }
                if (func_00415808(hero->f2F14, target, 0) == 0) {
                    continue;
                }
                if (length(vu0_sub_xyz(moby->pos, point)) < 2.0f) {
                    func_00416D80(moby, hero, target);
                    break;
                }
                {
                    vu0_q delta = difference(moby->pos, point);

                    delta = vu0_set_z(delta, vu0_float_x(vec_z(delta) * 0.5f));
                    distance = length(delta);
                }
                health = func_0053CC88(target);
                if (health != 0 && health->f2E8 <= 0.0f) {
                    continue;
                }
                if (distance < range && fabs_asm(func_0041AE88(moby, &point)) - target->fC * 0.5f < 3.0f &&
                    (vars->f98 == 0 || vars->f98->state == 0xFE || vars->f98->state == 0xFD || vars->fC4 == 0) &&
                    (best == 0 || distance < best_distance)) {
                    best = target;
                    best_distance = distance;
                }
            }
            if (best != 0) {
                vu0_q from, to;
                Link *link;
                Moby *part;

                from = moby->pos;
                func_0041ADF0(moby, &from, 1.0f);
                to = best->pos;
                func_0041ADF0(moby, &to, 2.0f);
                link = func_004765F0(best);
                if (link != 0 && link->f5C != 0) {
                    part = link->f5C;
                }
                if (func_00441088(&from, &to, D_0021E458, moby, 0) == 0 || D_00239740.hit == best || D_00239740.hit == part) {
                    Unit *unit;

                    moby->state |= 0x10;
                    if (vars->fAC != -1) {
                        if (sound_playing(moby, 3)) {
                            stop_sound(moby, vars);
                        }
                        vars->fAC = -1;
                    }
                    func_004E1F90(0, 0, moby);
                    vars->f98 = best;
                    vars->f84 = 0.0f;
                    vars->f9C = 600;
                    vars->f96 = 1;
                    vars->f9E = 7;
                    vars->f110 = vu0_scale_xyz(ones(), vu0_const_x(0x3FE00000));
                    vars->f150 = vu0_scale_xyz(ones(), vu0_const_x(0x3F400000));
                    vars->fC4 = 1;
                    if (D_0021EDD4 == 1) {
                        moby->color = D_003CFB38[func_00512748(hero)];
                    } else if (vars->f1FC == 2) {
                        moby->color = func_0047ED10(0x80);
                    } else {
                        moby->color = 0x8000FFFF;
                    }
                    unit = func_005112C8(best);
                    if (unit != 0) {
                        s32 kind = (unit->id & D_00220B90) >> D_00220B88;

                        if (kind == 0 || kind == 2) {
                            s32 ok = 0;

                            if (kind == 0) {
                                ok = unit->f266D != 0;
                            } else if (kind == 2 && unit->f2B8 != 0) {
                                ok = unit->f2B8->f266D != 0;
                            }
                            if (ok) {
                                Message message;

                                message.f18 = 0xE;
                                message.f14 = (hero->f2F10 << 16) | vars->fC2;
                                message.fC = 0x20;
                                message.f10 = unit->id;
                                message.f8 = D_00172160.f218;
                                pack_position(message.pos, best->pos);
                                if (D_00172160.f258 == 0) {
                                    func_01E9E270(D_00172160.f7F8 | 0x40, D_00172160.f8, -1, D_002120FC, 0x1C, &message);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
done:
    if (vars->fA0 < 0) {
        func_004777C8(moby, moby->pos, -1, 0.33f, 0.0f);
        func_00477B10(moby, &D_0026FA38[hero->f2F10]);
        func_00415EC8(moby);
        return;
    }
    if (func_00441088(&prev, &moby->pos, D_0021E458, moby, 0)) {
        moby->pos = prev;
        if (D_00239740.hit == 0 || func_00415E88(D_00239740.hit) == 0) {
            moby->f67 = 1;
        }
    }
    if (moby->f67 != 0 && hero != 0 && !(moby->state & 0x20)) {
        func_00415F40(moby, hero, 0);
        return;
    }
    func_004493E8(&D_0022121C, func_00416F88, moby);
    func_00474C48(moby, 0.25f, 0.0f);
    }
}
