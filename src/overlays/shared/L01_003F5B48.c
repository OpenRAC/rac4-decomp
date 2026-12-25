/* cflags: -ffast-math @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vector;

typedef struct Moby Moby;
typedef struct Vars Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;          /* 0x10 */
    u8 state;           /* 0x20 */
    u8 pad21[3];
    u8 *cls;            /* 0x24 */
    u8 pad28[0xC];
    u16 flags;          /* 0x34 */
    u8 pad36[0x2A];
    s32 f60;            /* 0x60 */
    u8 pad64[3];
    u8 explode;         /* 0x67 */
    u8 pad68[8];
    u8 anim[0x28];      /* 0x70 */
    s32 f98;            /* 0x98 */
    s32 f9C;            /* 0x9C */
    u8 padA0[0xC];
    Vars *vars;         /* 0xAC */
    u8 padB0[8];
    s32 fB8;            /* 0xB8 */
    s16 cls_id;         /* 0xBC */
    u8 padBE[0x32];
    f32 rotX;           /* 0xF0 */
    f32 rotY;           /* 0xF4 */
    f32 rotZ;           /* 0xF8 */
};

struct Vars {
    u8 pad0[0x40];
    Vector vel;         /* 0x40 */
    u8 pad50[0x30];
    s16 arm;            /* 0x80 */
    u8 pad82[2];
    f32 homingSpeed;    /* 0x84 */
    u8 pad88[4];
    Moby *stuck;        /* 0x8C */
    u8 pad90[4];
    u8 wet;             /* 0x94 */
    u8 thrown;          /* 0x95 */
    s16 hopState;       /* 0x96 */
    Moby *owner;        /* 0x98 */
    s16 lifeTimer;      /* 0x9C */
    s16 hopTimer;       /* 0x9E */
    u8 padA0[4];
    s32 wobbleA;        /* 0xA4 */
    s32 wobbleB;        /* 0xA8 */
    s32 sound;          /* 0xAC */
    f32 bounce;         /* 0xB0 */
    f32 bounceAngle;    /* 0xB4 */
    s32 bounceFrame;    /* 0xB8 */
    u8 padBC[4];
    u16 playerIndex;    /* 0xC0 */
    u8 padC2[0x136];
    s32 f1F8;           /* 0x1F8 */
};

typedef struct {
    u8 pad0[0x14];
    u8 *cls;            /* 0x14 */
    u8 pad18[0x25CC - 0x18];
    s32 f25CC;          /* 0x25CC */
    u8 pad25D0[4];
    s32 f25D4;          /* 0x25D4 */
    u8 pad25D8[0x266D - 0x25D8];
    u8 camera;          /* 0x266D */
    u8 pad266E[0x2CD0 - 0x266E];
    vu0_q pos;          /* 0x2CD0 */
    u8 pad2CE0[0x2EF0 - 0x2CE0];
    Moby *moby;         /* 0x2EF0 */
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 team10;         /* 0x2F10 */
    s32 team14;         /* 0x2F14 */
} Player;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;         /* 0x18 */
    s32 f1C;            /* 0x1C */
    Vector hit;         /* 0x20 */
    Vector f30;         /* 0x30 */
    Vector normal;      /* 0x40 */
} CollResult;

/* damage record, 0x40 bytes: two of them are on the stack */
typedef struct {
    vu0_q dir;          /* 0x00 */
    Moby *moby;         /* 0x10 */
    s32 flags;          /* 0x14 */
    u8 b18;
    u8 b19;
    u16 id;             /* 0x1A */
    f32 damage;         /* 0x1C */
    s32 f20;            /* 0x20 */
    s32 f24;
    s32 f28;            /* 0x28 */
    s32 f2C;
} Damage;

typedef struct {
    u8 pad0[0x20];
    f32 shake;          /* 0x20 */
    u8 pad24[4];
    s32 f28;            /* 0x28 */
    s32 f2C;            /* 0x2C */
    u8 pad30[0x440];
} Camera;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *owner;        /* 0x1C */
} SoundSlot;

extern Player *D_003660F8[];
extern CollResult D_00242340;
extern Camera D_00230280[];
extern u8 D_00297A78[];
extern u8 D_00247800[];
extern u8 *D_00298958[];
extern s32 D_0021DDB8;
extern s32 D_00220620;
extern u32 D_00220628;
extern s32 D_002237D0;
extern s32 D_002237D8;
extern f32 D_00220ED4;
extern f32 D_00220ED8;
extern f32 D_00220EDC;

extern void func_00417038(Moby *);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00415808(s32, Moby *, void *);
extern void func_00474488(Moby *, void *);
extern vu0_q func_004FE0E0(vu0_q, vu0_q);
extern s32 func_00445488(void);
extern void func_004E8458(s32, s32, s32, f32, f32, f32, f32);
extern u8 *func_00414EC8(void *, u8, u8, f32, f32);
extern f32 func_00472690(void);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern s32 func_00472560(s32);
extern void func_00492D80(void *, void *, s32, s32);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern f32 func_L01_0063AEE8(Player *, s32, f32, f32, f32);
extern void func_004742B0(void *, Moby *, s32, vu0_q, f32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00415790(f32, f32, f32);
extern f32 func_004757A0(void *, f32, f32);
extern s32 func_00477FE0(Moby *);
extern void func_00478018(Moby *, Moby *, vu0_q, f32 *, vu0_q *, f32 *);
extern SoundSlot *func_00453EB0(s16);
extern void func_004E1AE8(s32);
extern u32 *func_005112C8(Moby *);
extern s32 func_00453508(s16 *);
extern s32 func_004E1978(Moby *, s16);
extern s32 func_004E1F90(s32, s32, void *);
extern s32 func_L00_005A7230(void *, s32, Moby *, void *, f32);
extern s32 func_004420A0(vu0_q *, f32, s32, Moby *);
extern void func_004796C8(Moby *, void *, void *, f32, f32, f32);
extern void func_L00_005E8F58(Moby *, vu0_q, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_004934F8(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern void func_00492B90(vu0_q *, void *, f32, f32, u32);
extern s32 func_L00_0061E4C8(s32, s32, f32);
extern s32 func_00476518(s32, s32);
extern void func_00491FC8(void *, void *, s32, s32, f32, s32, s32, s32, s32, s32);
extern void func_L01_0042D450(Moby *, vu0_q *, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
extern void func_00477B10(Moby *, void *);
extern void func_0046BDD0(Moby *);
extern void func_00474C48(Moby *, f32, f32);

/* Two numbers for the blast of a thrown mine. */
s16 D_00220EE0 = 150;
s16 D_00220EE4 = 100;

/* A vector as a quadword. */
#define V(v) (*(vu0_q *)&(v))

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* The x lane of a sum that also goes to a slot. */
static __inline__ f32 kept(vu0_q sum) {
    vu0_q saved[1];

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    return kept(vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones()));
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The length of the x and y part of v. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* v with a length of one; a zero vector stays zero. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r;
    vu0_q *at = &r;

    r = v;
    vu0_normalize(at);
    return r;
}

/* The same for the x and y part of v. */
static __inline__ vu0_q unit_xy(vu0_q v) {
    vu0_unit_xy(&v);
    return v;
}

/* The z axis. */
static __inline__ vu0_q up_axis(void) {
    vu0_q xy = vu0_pair_const_q(0, 0);
    vu0_q zw = vu0_pair_const_q(0x3F800000, 0);

    return vu0_join(xy, zw);
}

/* A point on a circle around the z axis. */
static __inline__ vu0_q ring(f32 angle, f32 size) {
    f32 sc[2];
    f32 x, y;
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    y = sc[0] * size;
    x = sc[1] * size;
    return vu0_join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0));
}

static __inline__ void place_z(vu0_q *p, f32 z) {
    *p = vu0_set_z(*p, vu0_float_x(z));
}

/* The camera of a player. */
static __inline__ Camera *camera_of(Player *player) {
    return &D_00230280[(*(s32 (**)(Player *))(player->cls + 0x4C))(player)];
}

/* v scaled to a length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_line_in(v, length, saved);
}

/* v turned about the z axis into the frame at an angle, whose sine and cosine are in lanes. */
static __inline__ vu0_q turn(vu0_q out, vu0_q v, vu0_q lanes) {
    f32 sc[2];
    f32 x, y, z;

    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    x = vec_x(v);
    y = vec_y(v);
    z = vec_z(v);
    return vu0_set_xyz(out, vu0_join(vu0_quad_floats(x * sc[1] + y * sc[0], y * sc[1] - x * sc[0]), vu0_z_and_zero(z)));
}

static __inline__ void set_angle(f32 *p, f32 angle) {
    *p = angle;
}

/* Tilts the object towards a surface with this normal. */
static __inline__ void tilt(Moby *moby, vu0_q r, f32 step) {
    f32 x = vec_x(r);
    f32 y = vec_y(r);
    f32 z = vec_z(r);

    moby->rotX = func_00415790(moby->rotX, -func_004539F0(__builtin_sqrtf(x * x + z * z), y), step);
    moby->rotY = func_00415790(moby->rotY, func_004539F0(z, x), step);
}

/* A direction at an angle, with a random speed upwards. */
static __inline__ vu0_q spray(f32 angle, f32 size) {
    f32 sc[2];
    f32 x, y;
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    y = sc[0] * size;
    x = sc[1] * size;
    return vu0_join(vu0_quad_xy(x, y), vu0_z_float(func_004725D8(0.0500000045f, 0.10833334f)));
}

/* A value per second as a value per frame. */
static __inline__ f32 per_frame(f32 x) {
    return x * 0.016666668f;
}

/* Three floats as a vector with w = 0. */
static __inline__ vu0_q pack3(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void set3(vu0_q *out, f32 x, f32 y, f32 z) {
    *out = pack3(x, y, z);
}

static __inline__ void put_xyz(vu0_q *out, vu0_q v) {
    *out = vu0_set_xyz(*out, v);
}

static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* Stops the shot's sound. */
static __inline__ void stop_sound(Moby *moby, Vars *vars) {
    SoundSlot *slot;

    slot = func_00453EB0(vars->sound);
    if (slot != 0 && moby == slot->owner && slot->f10 != 0) {
        func_004E1AE8(vars->sound);
        vars->sound = -1;
    }
}

/* Puts the shot back into flight. */
static __inline__ void detach(Moby *moby, Vars *vars) {
    moby->state = 1;
    stop_sound(moby, vars);
    vars->arm = 220;
    V(vars->vel) = vu0_set_z(V(vars->vel), vu0_const_x(0));
}

/* The damage that a shot at a position does to the object that it hit. */
static __inline__ f32 shot_damage(Player *player, vu0_q *pos) {
    f32 damage;

    if (player != 0) {
        damage = func_L01_0063AEE8(player, 6, 0.35f, length(vu0_sub_xyz(D_00242340.moby->pos, *pos)), 0.0f);
    } else {
        damage = func_L01_0063AEE8(player, 6, 0.35f, length(vu0_sub_xyz(D_00242340.moby->pos, *pos)), 0.0f);
    }
    return damage;
}

/* Puts the shot at a position; returns its damage there. */
static __inline__ f32 move_shot(Moby *moby, Player *player, vu0_q pos) {
    vu0_q gap = pos;

    moby->pos = gap;
    if (player != 0) {
        gap = vu0_sub_xyz(D_00242340.moby->pos, gap);
        return func_L01_0063AEE8(player, 6, 0.35f, length(gap), 0.0f);
    } else {
        gap = vu0_sub_xyz(D_00242340.moby->pos, gap);
        return func_L01_0063AEE8(player, 6, 0.35f, length(gap), 0.0f);
    }
}

/*
 * Updates a thrown mine or a mine shot on each tick: flight, water, bouncing and sticking, homing on its target, and the blast.
 * The disc reads four vectors before anything is written to them, and so does this:
 * - facing_up, whose w lane turn() keeps (0x190(sp) at 3F63B0, 0x1A0(sp) at 3F6810);
 * - normal, the direction that the mine tilts to after a bounce ($s4 at 3F67D8);
 * - w and start in the blast in water, of which only the w lane is left (0x150(sp) at 3F7404, 0x160(sp) at 3F7584).
 */
void func_L01_003F5B48(Moby *moby) {
    Vars *vars = moby->vars;
    Player *player;
    s32 moving;
    s32 vf15, acc;
    Damage damage;
    f32 step;
    vu0_q ground;
    vu0_q prev;

    if (!vars->thrown) {
        func_00417038(moby);
        return;
    }
    ground = up_axis();
    moving = 0;
    if (vars->playerIndex >= 8) {
        goto remove;
    }
    player = D_003660F8[(s16)vars->playerIndex];
    moby->flags &= ~0x100;
    prev = moby->pos;
    if (!(moby->state & 4) && vars->thrown) {
        moby->pos = vu0_add_xyz(prev, V(vars->vel));
    }
    damage.moby = moby;
    damage.flags = 0x81801;
    if (vars->thrown) {
        damage.damage = D_00220ED4;
    } else {
        damage.damage = func_L01_0063AEE8(player, 6, 0.35f, length(vu0_sub_xyz(D_00242340.moby->pos, moby->pos)), 0.0f);
    }
    damage.f20 = 1;
    damage.dir = V(vars->vel);
    damage.dir = unit_xy(damage.dir);
    damage.dir = vu0_set_z(damage.dir, vu0_const_x(0x3F800000));
    damage.b18 = 2;
    damage.b19 = 3;
    damage.id = moby->cls_id;
    set_w(&damage.dir, vu0_w_bits(0x45AFDF66));
    if (vars->thrown) {
        damage.f28 = vars->bounceFrame;
    }

    if (!(moby->state & 4) && func_00441088(&prev, &moby->pos, 0x1000, moby, 0)) {
        if (moby->fB8 == (s32)D_00242340.moby && vars->thrown) {
            return;
        }
        if (func_00415808(player->team14, D_00242340.moby, 0)) {
            func_00474488(D_00242340.moby, &damage);
        }
        if (vars->thrown) {
            moby->explode = 1;
            moby->pos = V(D_00242340.hit);
            resized(func_004FE0E0(V(vars->vel), V(D_00242340.normal)), 0.033333335f);
            ground = unit(V(D_00242340.normal));
        }
        if (vars->wet == 0 && func_00445488() == 0 && vu0_lane_z(V(vars->vel)) < 0.0f) {
            vu0_q splash;
            vu0_q dir;
            u8 *fx;
            s32 i;

            func_004E8458(D_002237D0, D_002237D8, 1, vec_x(moby->pos), vec_y(moby->pos), 0.5f, -0.35f);
            V(vars->vel) = vu0_zero();
            vars->wet = 1;
            V(vars->vel) = vu0_set_z(V(vars->vel), vu0_const_x(0xBCCCCCCE));
            splash = moby->pos;
            splash = vu0_copy_z(splash, V(D_00242340.hit));
            fx = func_00414EC8(&splash, 3, 0, 2.0f, 1.025f);
            if (fx != 0) {
                fx[0x23] = 0x70;
            }
            for (i = 0; i < 16; i++) {
                f32 angle = func_00472690();
                f32 size = func_004725D8(0.0f, 0.050000004f);
                s32 life;

                dir = spray(angle, size);
                life = func_00472590(0x5A, 0x78);
                func_00492D80(&splash, &dir, func_00472560(2), life);
            }
        } else if (vars->wet != 0 || func_00445488() != 0) {
            if (D_00242340.moby != 0
                && func_00415808(player->team14, D_00242340.moby, 0)
                && D_00242340.moby->cls_id != moby->cls_id
                && player != 0
                && D_00242340.moby != player->moby
                && D_00242340.moby != (Moby *)moby->fB8) {
                moby->explode = 1;
                if (moby->state != 1) {
                    f32 h;

                    moby->pos = V(D_00242340.hit);
                    h = func_00473FE8(moby->pos, 0, 0, 0.5f, 32.0f);
                    moby->pos = vu0_set_z(moby->pos, vu0_float_x(h));
                }
            } else if (D_00242340.moby != 0 && D_00242340.moby->cls_id == moby->cls_id) {
                V(D_00242340.normal) = vu0_sub_xyz(moby->pos, D_00242340.moby->pos);
                if (vars->vel.z < -0.16333334f) {
                    moby->explode = 1;
                    moby->pos = V(D_00242340.hit);
                    resized(func_004FE0E0(V(vars->vel), V(D_00242340.normal)), 0.033333335f);
                    ground = unit(V(D_00242340.normal));
                } else {
                    vu0_q push, facing_up;

                    moby->pos = V(D_00242340.hit);
                    push = vu0_resize_at(&V(D_00242340.normal), 0.0026944445f);
                    moby->pos = vu0_add_xyz(moby->pos, push);
                    V(vars->vel) = func_004FE0E0(V(vars->vel), V(D_00242340.normal));
                    V(vars->vel) = vu0_scale_xyz(V(vars->vel), vu0_const_x(0x3ECCCCCD));
                    kept(vu0_sum_acc(vu0_mul(unit(V(D_00242340.normal)), ground), vu0_ones(), acc));
                    step = 0.05235988f;
                    facing_up = turn(facing_up, V(D_00242340.normal), vu0_c60_acc(moby->rotZ, vf15, acc));
                    tilt(moby, facing_up, step);
                }
            } else if ((D_00242340.moby != 0 && player != 0
                        && D_00242340.moby != player->moby
                        && D_00242340.moby != (Moby *)moby->fB8)
                       || D_00242340.f1C > 0) {
                if (vars->wet != 0 || func_00445488() == 0 || vu0_lane_z(V(vars->vel)) < -0.16333334f) {
                    moby->explode = 1;
                    moby->pos = V(D_00242340.hit);
                    resized(func_004FE0E0(V(vars->vel), V(D_00242340.normal)), 0.033333335f);
                    ground = unit(V(D_00242340.normal));
                } else {
                    vu0_q old;
                    vu0_q push, facing_up;
                    vu0_q n;
                    vu0_q normal;

                    if (D_00242340.moby != 0) {
                        moving = func_00477FE0(D_00242340.moby);
                    }
                    moby->pos = V(D_00242340.hit);
                    push = vu0_resize_at(&V(D_00242340.normal), 0.0026944445f);
                    moby->pos = vu0_add_xyz(moby->pos, push);
                    old = V(vars->vel);
                    V(vars->vel) = func_004FE0E0(V(vars->vel), V(D_00242340.normal));
                    V(vars->vel) = vu0_scale_xyz(V(vars->vel), vu0_const_x(0x3F19999A));
                    V(vars->vel) = vu0_scale_z(V(vars->vel), vu0_const_x(0x3F000000));
                    if (vars->bounce == 0.0f) {
                        f32 a;
                        vars->bounce = fabs_asm(vec_z(old)) * 2.0f;
                        a = -2.3561945f;
                        if (0.0f < vec_z(old)) {
                            a = 0.7853982f;
                        }
                        set_angle(&vars->bounceAngle, a);
                        vars->bounceFrame = D_0021DDB8;
                    }
                    n = unit(V(D_00242340.normal));
                    if (dot(n, ground) > 0.707f && vec_z(old) < 0.0f) {
                        f32 h = func_00473FE8(moby->pos, 0, 0, 0.5f, 32.0f);
                        moby->pos = vu0_max_z(moby->pos, vu0_float_x(h));
                        V(vars->vel) = vu0_scale_z(V(vars->vel), vu0_const_x(0xBF800000));
                        if (length(V(vars->vel)) < 0.008333334f
                            || moving != 0) {
                            qzero(&vars->vel);
                            moby->state |= 4;
                            moby->f98 = *(s32 *)(moby->cls + 0x10);
                            moby->f9C = 0;
                            if (D_00242340.moby != 0 && moving != 0) {
                                vars->stuck = D_00242340.moby;
                            }
                        }
                    }
                    step = 0.05235988f;
                    facing_up = turn(facing_up, normal, vu0_c60_acc(moby->rotZ, vf15, acc));
                    tilt(moby, facing_up, step);
                }
            }
        }
    } else if (moby->state & 4) {
        f32 h;
        s32 gone;

        func_004757A0(moby->anim, *(f32 *)(moby->cls + 0x24) * 1.25f, *(f32 *)(moby->cls + 0x24) * 0.05f);
        h = func_00473FE8(moby->pos, 0, 0, 0.5f, 32.0f);
        if (vars->stuck != 0) {
            Moby *o = vars->stuck;
            if (o->state == 0xFE || vars->stuck->state == 0xFD) {
                moby->explode = 1;
                vars->stuck = 0;
            } else if (D_00242340.moby != 0) {
                moving = func_00477FE0(D_00242340.moby);
                if (moving != 0) {
                    func_00478018(moby, vars->stuck, moby->pos, &moby->rotX, &moby->pos, &moby->rotX);
                }
            }
            if (moving == 0) {
                detach(moby, vars);
                vars->stuck = 0;
            }
        } else if (!(moby->state & 0x10)) {
            if (vec_z(moby->pos) - h < 0.011111111f) {
                moby->pos = vu0_set_z(moby->pos, vu0_float_x(h));
                vars->arm = 0;
                if (D_00242340.moby != 0 && func_00477FE0(D_00242340.moby) != 0) {
                    vars->stuck = D_00242340.moby;
                }
            } else {
                detach(moby, vars);
            }
        }

        gone = 0;
        if (vars->owner != 0) {
            u32 *r = func_005112C8(vars->owner);
            Player *q = 0;
            if (r != 0 && ((r[0] & D_00220628) >> D_00220620) == 0) {
                q = (Player *)r;
            }
            if (q != 0 && (q->f25D4 == 0x14 || q->f25CC == 0x7A)) {
                gone = 1;
            }
        }
        if (vars->owner == 0 || vars->owner->state == 0xFE || vars->owner->state == 0xFD || gone != 0
            || !(vars->owner->flags & 0x1000)) {
            if (moby->state & 0x10) {
                moby->state = 1;
                stop_sound(moby, vars);
                moby->f60 = vars->f1F8;
                vars->arm = 220;
                V(vars->vel) = vu0_set_z(V(vars->vel), vu0_const_x(0));
                vars->owner = 0;
            }
        }
        if (vars->owner != 0 && (moby->state & 0x10)) {
            Damage homing;
            vu0_q to;
            vu0_q t;
            f32 amount;

            if (func_004E1978(moby, vars->sound) == 0) {
                vars->sound = func_004E1F90(1, 4, moby);
            }
            vars->homingSpeed += 0.011111111f;
            if (vars->homingSpeed > 0.40000004f) {
                vars->homingSpeed = 0.40000004f;
            }
            if (vars->hopState == 1) {
                moby->pos = vu0_add_z(moby->pos, vu0_const_x(0x3D4CCCCD));
                if (func_00453508(&vars->hopTimer)) {
                    vars->hopTimer = 7;
                    vars->hopState = 2;
                }
            } else if (vars->hopState == 2) {
                moby->pos = vu0_sub_z(moby->pos, vu0_const_x(0x3D4CCCCD));
                if (func_00453508(&vars->hopTimer)) {
                    vars->hopState = 0;
                }
            }
            {
                vu0_q moved = vu0_resize_own(vu0_sub_xyz(vars->owner->pos, moby->pos), vars->homingSpeed);

                set_vec(&to, &moved);
            }
            /* FAKEMATCH: move_shot() stores the position again. Its first store leaves no code (flow deletes it), but it stands
             * between the sum and the copy in both cse passes, and so cse cannot swap the two: the disc has the copy as a vmove
             * and stores that (3F6D50). */
            moby->pos = vu0_add_xyz(moby->pos, to);
            amount = move_shot(moby, player, moby->pos);
            func_004742B0(&homing, moby, 0x1801, to, amount);
            if (vars->thrown) {
                homing.b19 = 3;
            }
            t = moby->pos;
            t = vu0_add_z(t, vu0_const_x(0x3EB33333));
            if (func_L00_005A7230(&t, 0x1000, moby, &homing, 0.35f) && D_00242340.moby != 0
                && (D_00242340.moby->flags & 0x1000)
                && D_00242340.moby->cls_id != 0x363 && D_00242340.moby->cls_id != 0x1099
                && D_00242340.moby->cls_id != 0x458 && D_00242340.moby->cls_id != 0x365
                && D_00242340.moby->cls_id != 0x367) {
                moby->explode = 1;
            }
            t = moby->pos;
            t = vu0_add_z(t, vu0_const_x(0x3EE66666));
            if (func_004420A0(&t, 0.45f, 0, moby)) {
                moby->pos = vu0_add_xyz(moby->pos, vu0_sub_xyz(V(D_00242340.f30), t));
            }
            if (func_00453508(&vars->lifeTimer)) {
                moby->explode = 1;
            }
            func_004E1F90(1, 0, moby);
        }
        func_004796C8(moby, &vars->wobbleA, &vars->wobbleB, 0.5235988f, 0.008726647f, 0.0049451f);
        if (moby->state & 4) {
            V(vars->vel) = vu0_sub_xyz(moby->pos, prev);
        }
    }

    if (moby->explode != 0 && player != 0) {
        f32 dist;
        f32 amount;

        dist = length_xy(vu0_sub_xyz(moby->pos, player->pos));
        if (vars->wet == 0) {
            f32 radius;
            s32 r;

            radius = 2.0f;
            if (vars->thrown) {
                radius = D_00220ED8;
            }
            r = func_L00_005A7230(&moby->pos, 0x1000, moby, 0, radius);
            amount = shot_damage(player, &moby->pos);
            func_L00_005E8F58(moby, moby->pos, D_00247800, r, vars->thrown ? moby->fB8 : 0, 0x80801, 4, 3, -1,
                              vars->thrown ? D_00220ED4 : amount, 0.25f, 1.5f);
        }
        if (vars->wet != 0) {
            vu0_q up;
            vu0_q vel;
            vu0_q q;
            vu0_q w;
            vu0_q start;
            vu0_q ringPos;
            vu0_q gz;
            f32 h;
            s32 i;
            s32 j;
            s32 k;
            s32 r;
            s32 g;
            s32 b;

            up = vu0_add_z(moby->pos, vu0_const_x(0x40600000));
            h = func_00473FE8(up, 0, 0, 0.5f, 32.0f);
            for (i = 149; i >= 0; i--) {
                f32 x = func_004725D8(-1.0f, 1.0f);
                f32 y = func_004725D8(-1.0f, 1.0f);
                f32 z = func_004725D8(-0.5f, -2.0f);
                set3(&vel, x, y, z);
                vel = vu0_resize_at(&vel, func_004725D8(0.06666667f, 0.13333334f));
                func_00492B90(&moby->pos, &vel, func_004725D8(0.05f, 0.1f) * 210000.0f, h, 0x88A0A0A0);
            }
            r = 0x60;
            g = 0x60;
            b = 0x7F;
            gz = vu0_float_x(h);
            for (j = 0; j < 150; j++) {
                f32 x = func_004725D8(-0.012500001f, 0.012500001f);
                f32 y = func_004725D8(-0.012500001f, 0.012500001f);
                f32 z = func_004725D8(0.06666667f, 0.26666668f);
                f32 rr, ang;

                set3(&q, x, y, z);
                rr = func_004725D8(0.0f, 0.35f);
                ang = func_00472690();
                w = vu0_set_xyz(w, ring(ang, rr));
                w = vu0_add_xyz(w, moby->pos);
                w = vu0_set_z(w, vu0_float_x(h + 0.5f));
                q = vu0_sub_z(q, vu0_float_x(per_frame(rr) * 8.0f));
                func_004934F8(&w, &q, 0, func_004725D8(0.35f, 1.25f), h, 0.0055555557f, (0x16 << 24) | (b << 16) | (g << 8) | r, (b << 16) | (g << 8) | r, 1);
            }
            for (k = 0; k < 20; k++) {
                s32 ca;
                s32 cb;
                f32 x, y, z;
                f32 gspeed;
                f32 life;
                s32 n;

                ca = func_L00_0061E4C8(0x7F000000, (0x7F << 24) | (b << 16) | (g << 8) | r, func_004725D8(0.25f, 1.0f));
                cb = func_L00_0061E4C8(0, ((b / 2) << 16) | ((g / 2) << 8) | (r / 2), func_004725D8(0.5f, 1.0f));
                x = func_004725D8(-3.0f, 3.0f);
                y = func_004725D8(-3.0f, 3.0f);
                z = func_004725D8(0.06666667f, 0.23333335f);
                put_xyz(&start, pack3(x, y, z));
                start = vu0_resize_at(&start, per_frame(func_004725D8(1.5f, 3.0f)));
                gspeed = per_frame(func_004725D8(3.0f, 6.0f));
                ringPos = moby->pos;
                ringPos = vu0_set_z(ringPos, gz);
                place_z(&start, gspeed);
                ca = func_00476518(ca, 0);
                cb = func_00476518(cb, 0);
                life = func_004725D8(31500.002f, 52500.0f);
                n = func_00472590(0x5A, 0x96);
                func_00491FC8(&ringPos, &start, ca, cb, life, n, 1, *D_00298958[11], -1, 0);
            }
            moby->explode = 0;
        } else {
            func_L01_0042D450(moby, &moby->pos, vars->thrown ? D_00220EDC : 1.0f, 2.0f, 0.0f, 1.0f, 0, 1.4f, 0x7F,
                              0x30, D_00220EE0, D_00220EE4, 0);
            moby->explode = 0;
        }
        func_004E1F90(2, 0, moby);
        if (player != 0 && player->camera != 0) {
            Camera *e;

            e = camera_of(player);
            if (dist < 8.0f) {
                e->shake = 0.55f - dist * 0.0225f;
            } else {
                e->shake = 0.100000024f;
            }
            camera_of(player)->f28 = 0x41;
            camera_of(player)->f2C = 0;
        }
        func_00477B10(moby, D_00297A78 + player->team10 * 128);
remove:
        func_0046BDD0(moby);
    } else {
        func_00474C48(moby, 0.25f, 0.0f);
    }
}
