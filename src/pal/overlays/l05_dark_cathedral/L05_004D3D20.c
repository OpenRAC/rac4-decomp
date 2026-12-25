/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x24];
    f32 scale;
    u8 pad28[0x46 - 0x28];
    u8 kind;
} MobyClass;

typedef struct {
    vu0_q velocity;
    vu0_q spin;
    s16 life;
    s16 arm;
    s32 heavy;
    s32 curve;
    s32 f2C;
    s32 f30;
    f32 f34;
} Bomblet;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    MobyClass *f24;
    u8 pad28[0x2C - 0x28];
    u8 f2C;
    u8 pad2D[0x31 - 0x2D];
    u8 f31;
    u8 pad32[0x70 - 0x32];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    Bomblet *vars;
    u8 padB0[0xB8 - 0xB0];
    struct Moby *owner;
    s16 classId;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    s32 w[3];
} Options;

typedef struct {
    vu0_q start;
    vu0_q end;
    vu0_q velocity;
    Moby *moby;
    Options *options;
    s32 mode;
    f32 radius;
    f32 bounce;
    f32 factor;
    s32 flags;
    s32 f4C;
    s32 f50;
    s32 surface;
    s32 f58;
} Move;

typedef struct {
    vu0_q push;
    Moby *owner;
    u32 flags;
    u8 f18;
    u8 f19;
    u16 classId;
    f32 damage;
    s32 enabled;
} Damage;

typedef struct {
    f32 value;
    u8 pad04[0x14 - 4];
    f32 height;
} Health;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} Slot;

typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
} Player;

typedef struct {
    u8 pad0[0x1D0];
    Moby *members[4];
} Squad;

/*
 * The vector (1, 1, 1, 1).
 */
static __inline__ vu0_q ones(void) {
    vu0_q v;

    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(v));
    return v;
}

extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 timer_tick_short(s16 *);
extern f32 func_00454328(f32, f32);
extern void func_0046C6B0(Moby *);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern void moby_damage_queue(Moby *, Damage *);
extern void shadow_blob_add(Moby *, f32, f32);
extern u8 *func_004756A8(Moby *, s32, s32);
extern f32 func_00476080(f32 *, f32, f32);
extern Health *func_00476F70(Moby *);
extern s32 func_00478000(Moby *);
extern vu0_q func_0047B5F8(vu0_q, s32);
extern Squad *func_0047DE20(void);
extern s32 func_004E2EF0(s32, s32, void *);
extern void func_004EB098(vu0_q *, vu0_q *, f32);
extern void func_004EB7E0(s32);
extern void func_004EB800(s32, vu0_q *, s32, s32);
extern void func_004EEDC8__pal(vu0_q *, vu0_q *, s32);
extern s16 func_004EEE78(s32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, vu0_q *, f32);
extern s32 func_L01_0063B9D8(Move *, s32);
extern s32 func_L01_00640468(s32);

s32 D_0021E718 = 0;
f32 D_00222108 = 0.95f;
f32 D_00222118 = 0.225f;
f32 D_00222128 = 0.5f;
extern s32 D_0021E714;
extern s32 D_0021E768;
extern s32 D_0021E76C;
extern s32 D_0022020C[2];
extern Options D_00222130;
extern s32 D_00222A50[2];
extern Player *D_0021E6F8;
extern Slot D_0023F400[];
extern Moby *D_00244840[];
extern Player *hero_list[];

/*
 * v without its height.
 */
static __inline__ vu0_q flat_of(vu0_q v) {
    return vu0_set_z(v, vu0_const_x(0));
}

/*
 * v scaled to length 1.
 */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;
    s32 acc;

    vu0_normalize_sum(&r, vu0_sum_acc(vu0_mul(r, r), ones(), acc));
    return r;
}

/*
 * The xyz dot product of a and b.
 */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/*
 * The length of v.
 */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), ones()), saved));
}

/*
 * v with its height limited to x.
 */
static __inline__ vu0_q min_z(vu0_q v, vu0_q x) {
    __asm__("vminix.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/*
 * v scaled by the x lane of x, into another register; W is left open.
 */
static __inline__ vu0_q axis_xyz(vu0_q v, vu0_q x) {
    vu0_q r;

    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(r) : "j"(v), "j"(x));
    return r;
}

/*
 * The quaternion of a turn around an axis.
 */
static __inline__ vu0_q quat_from_axis(vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_c60_apart(angle * 0.5f, vf15);
    return vu0_sub_y_w(axis_xyz(axis, lanes), vu0_clear(), lanes);
}

/*
 * The square root of 2 in the x lane.
 */
static __inline__ vu0_q root2(void) {
    vu0_q x;
    s32 word = 0x3FB504F3;

    __asm__("qmtc2 %1, %0" : "=j"(x) : "r"(word));
    return x;
}

/*
 * Turns v around an axis.
 */
static __inline__ void turn(vu0_q *v, vu0_q axis, f32 angle) {
    *v = vu0_spin(*v, vu0_scale(quat_from_axis(axis, angle), root2()));
}

/*
 * What hit the bomb itself in this frame, 0 for nothing.
 */
static __inline__ u8 *struck(Moby *moby, s32 mask, s32 keep) {
    if (moby->f2C == 0xFF || (&D_0023F400[0] + moby->f2C)->moby != moby) {
        return 0;
    }
    return func_004756A8(moby, mask, keep);
}

/*
 * Raises a point by a height, along the target's up axis where the ground is not flat.
 */
static __inline__ void lift(vu0_q *point, Moby *target, const f32 *height) {
    if (D_0021E768 != 0) {
        *point = vu0_add_xyz(*point, vu0_scale_xyz(target->basis[2], vu0_load_x(*height)));
    } else {
        *point = vu0_add_z(*point, vu0_load_x(*height));
    }
}

/*
 * Takes the part along an axis out of v.
 */
static __inline__ void flatten(vu0_q *v, vu0_q axis) {
    *v = vu0_sub_xyz(*v, vu0_scale_xyz(axis, vu0_float_x(dot(*v, axis))));
}

/*
 * v without its part along an axis.
 */
static __inline__ vu0_q flattened(vu0_q v, vu0_q axis) {
    flatten(&v, axis);
    return v;
}

/*
 * The part of v along an axis.
 */
static __inline__ vu0_q part_along(vu0_q axis, const vu0_q *v) {
    return vu0_scale_xyz(axis, vu0_float_x(dot(axis, *v)));
}

/*
 * The hero to hunt: the first, the second, or the first living member of the squad.
 */
static __inline__ Moby *pick_target(s32 kind) {
    Moby *target = hero_list[0]->moby;

    if (kind != 0) {
        if (D_0021E714 == 0 && D_0021E718 == 1) {
            target = hero_list[1]->moby;
        } else {
            f32 least = 0.0f;
            s32 i;

            for (i = 0; i < 4; i++) {
                Moby *member = func_0047DE20()->members[i];

                if (member != 0 && least < func_00476F70(member)->value) {
                    target = member;
                    break;
                }
            }
        }
    }
    return target;
}

/*
 * Updates a small bouncing bomb. It falls and bounces; on each bounce it turns
 * towards a hero, or towards a living member of the squad, and gets a new spin.
 * It explodes when its time is up, when it meets a surface that ends it, when
 * something hits it, or when it is armed and its target is in range.
 * State 2 removes it.
 */
void func_L05_004D3D20(Moby *moby) {
    Bomblet *bomb = moby->vars;
    vu0_q normal = func_0047B5F8(moby->position, 1);
    f32 scale;

    if (func_004EEE78(0)) {
        func_004EEDC8__pal(&moby->position, &moby->position, 0);
    }
    func_00476080(&bomb->f34, 2.0f, 0.040000003f);
    moby->scale = moby->f24->scale * bomb->f34;
    switch (moby->state) {
    case 0: {
        Options options;
        Move move;
        f32 radius, bounce, factor;
        s32 result;
        s32 surface;
        s32 burst;
        s32 count;
        s32 i;
        vu0_q old = moby->position;

        moby->position = vu0_add_xyz(moby->position, bomb->velocity);
        func_004EB800(bomb->curve, &bomb->velocity, 0, 0);
        func_004EB098(&moby->position, &bomb->velocity, 0.0064000003f);

        options = D_00222130;
        move.start = old;
        move.end = moby->position;
        move.velocity = bomb->velocity;
        move.moby = moby;
        move.options = &options;
        move.mode = 3;
        bounce = (D_00222108 - 1.0f) * 1.2f + 1.0f;
        factor = 1.25f;
        radius = 0.01f;
        move.radius = radius;
        move.bounce = bounce;
        move.factor = factor;
        move.flags = 0;
        move.f4C = 0;
        move.f58 = 0;

        result = func_L01_0063B9D8(&move, 0);
        surface = func_L01_00640468(move.surface);
        moby->position = move.end;
        bomb->velocity = move.velocity;

        /* The bounce may not send it up too fast. */
        bomb->velocity = min_z(bomb->velocity, vu0_const_x(0x3E3851EC));

        moby->angle[0] = func_00454328(moby->angle[0], 0.034906585f);
        moby->angle[1] = func_00454328(moby->angle[1], 0.034906585f);
        moby->angle[2] = func_00454328(moby->angle[2], 0.034906585f);
        if (result > 0) {
            vu0_q side;
            f32 angle;

            count = coll_test_sphere(&moby->position, 1, D_0021E6F8->moby, 0, 7.0f);
            if (count != 0) {
                f32 best = 10000.0f;
                s32 found = -1;

                for (i = 0; i < count; i++) {
                    Moby *other = D_00244840[i];
                    Health *health;
                    f32 distance;

                    if (other->f31 == 0) continue;
                    if (func_00478000(other)) continue;
                    health = func_00476F70(other);
                    if (health == 0) continue;
                    if (health->value <= 0.0f) continue;
                    if (other == 0) continue;
                    if (other->f24 == 0) continue;
                    if (other->f24->kind != 5) continue;
                    distance = length(vu0_sub_xyz(other->position, moby->position));
                    if (distance < best) {
                        best = distance;
                        found = i;
                    }
                }
                if (found >= 0 || hero_list[0]->moby != 0) {
                    Moby *target = pick_target(bomb->f30);
                    Health *health = func_00476F70(target);
                    vu0_q point = target->position;
                    vu0_q along, way;
                    f32 speed;

                    lift(&point, target, &health->height);
                    along = part_along(normal, &bomb->velocity);
                    speed = length(vu0_sub_xyz(bomb->velocity, along));
                    if (speed != 0.0f) {
                        way = vu0_sub_xyz(point, moby->position);
                        way = flattened(way, normal);
                        if (speed < 0.080000006f) {
                            speed = 0.080000006f;
                        }
                        way = vu0_resize_by(&way, speed, ones());
                        bomb->velocity = vu0_add_xyz(way, along);
                    }
                }
            }
            side = flat_of(bomb->velocity);
            side = vu0_cross_xyz(side, normal, side);
            side = unit_of(side);
            angle = func_00472F10(0.0f, 0.5235988f);
            if (fabs_asm(angle) < 0.00001f) {
                turn(&side, normal, -angle);
            }
            bomb->spin = quat_from_axis(side, -func_00472EB8(0.062831856f, 0.12566371f));
            func_004E2EF0(0, 0, moby);
        }
        {
            Damage damage;
            f32 range;
            u8 *hit;

            damage.owner = moby;
            damage.flags = 0x81801;
            damage.damage = 3.0f;
            damage.enabled = 1;
            damage.push = bomb->velocity;
            damage.push = unit_of(damage.push);
            damage.push = vu0_set_w(damage.push, vu0_w_bits(0x45AFDF66));
            damage.f18 = 3;
            damage.f19 = 1;
            damage.classId = moby->classId;
            burst = 0;
            range = 1.25f;
            if (bomb->heavy != 0) {
                range = 1.0f;
            }
            hit = struck(moby, 0x800, 0);
            if (timer_tick_short(&bomb->life) || (result > 0 && (surface == 1 || surface == 2))) {
                burst = 1;
            } else if (hit != 0) {
                burst = 1;
            } else if (bomb->arm == 0) {
                Moby *target = pick_target(bomb->f30);
                s32 hits;

                hits = coll_test_sphere(&moby->position, 1, moby->owner, 0, range);
                for (i = 0; i < hits; i++) {
                    Moby *other = D_00244840[i];

                    func_00476F70(other);
                    func_00478000(other);
                    if (other == target) {
                        if (bomb->f2C == 0 && other != 0) {
                            s32 k = other->classId;

                            if (k == 0x19DF ||
                                k == 0x19F1 ||
                                k == 0x1BC5 ||
                                k == 0x1A18 ||
                                k == 0x1A1C ||
                                k == 0x1A1F ||
                                k == 0x1A13 ||
                                k == 0x1666 ||
                                k == 0x1AFD ||
                                k == 0x1A0A ||
                                k == 0x16CB ||
                                k == 0x1BD9) {
                                damage.damage *= 0.5f;
                            }
                        }
                        moby_damage_queue(other, &damage);
                        burst = 1;
                        break;
                    }
                }
            } else {
                if (--bomb->arm < 0) {
                    bomb->arm = 0;
                }
            }
        }
        if (burst) {
            func_004E2EF0(1, 0, moby);
            scale = 0.6f;
            if (bomb->heavy != 0) scale = 1.2f;
            if (bomb->f2C != 0 && bomb->heavy != 0) scale = 1.0f;
            explosion_spawn(moby->position, 0, 6, 5, 6, 8, 10, 0, scale, 0.0f, 0.0f, 0.0f,
                          0, 0, 0, 0, 0, 0, 0, D_0022020C[0], 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_00222A50);
            func_004EB7E0(bomb->curve);
            func_0046C6B0(moby);
            return;
        }
        break;
    }
    case 2:
        func_004EB7E0(bomb->curve);
        func_0046C6B0(moby);
        return;
    }
    scale = D_00222118;
    if (bomb->heavy != 0) {
        scale = D_00222128;
    }
    if (D_0021E768 == 0 && D_0021E76C == 0) {
        shadow_blob_add(moby, scale, 0.0f);
    }
}
