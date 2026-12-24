/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x20];
    vu0_q front;
    u8 pad30[0x40 - 0x30];
    vu0_q up;
    u8 pad50[0xA0 - 0x50];
    vu0_q place;
    u8 padB0[0x1AE0 - 0xB0];
    s32 f1AE0;
    u8 pad1AE4[0x266D - 0x1AE4];
    u8 f266D;
    u8 pad266E[0x26E4 - 0x266E];
    s32 items;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *moby;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    void *pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 index;
} Player;

typedef struct {
    u8 pad0[0x30];
    f32 wait;
    u8 pad34[8];
    s32 rumble;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[8];
    Moby *owner;
    u8 padBC[0x100 - 0xBC];
};

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x26 - 8];
    u8 flags;
    u8 pad27;
    u8 level;
    u8 pad29[0x30 - 0x29];
    s32 id;
    f32 point[3];
    f32 direction[3];
} Shot;

typedef struct Body {
    u8 pad0[0x14];
    struct {
        u8 pad0[0x10];
        Moby *(*f10)(struct Body *);
    } *f14;
} Body;

typedef struct {
    u8 pad0[0x210];
    u16 f210[8][9];
} Counts;

extern Counts D_0038EAC0;
extern s32 D_0021E824;
extern s32 D_00220630;
f32 D_00220F68 = 16.0f;
f32 D_00220F6C = 1e-05f;
f32 D_00220F70 = 16.0f;
f32 D_00220F74 = 16.0f;
f32 D_00220F78 = 24.0f;
extern s32 D_003946F0[];
extern u8 D_003A5178[];
extern s32 func_00546940(s32);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern s32 func_0054A7E0(s32, s32);
extern s32 func_0054A190(s32, s32);
extern void func_00549DC0(s32, s32, s32, s32);
extern Body *func_00511060(s32);
extern void func_004E9498(Player *, vu0_q *, vu0_q *, Moby *, s32, f32, f32, f32, f32);
extern void func_L01_0040AF08(vu0_q *, Player *);
extern f32 func_00548580(s32);
extern void func_005165F8(Player *, s32);
extern s32 func_00438D38(void *, void *);
extern void func_00473980(Moby *, s32, s32, s32, f32);
extern s32 func_004E1F90(s32, s32, Moby *);
extern s32 func_L01_0040F0C8(Moby *, vu0_q *, vu0_q *, s32, Moby *, Player *, s32, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Three floats as a vector. */
#define VEC(p)                                                            \
    ({                                                                    \
        const f32 *v_ = (p);                                              \
        join(vu0_load_pair(v_[0], v_[1]), vu0_load_pair(v_[2], 0));       \
    })

/* Finds the moby of a network id. */
static __inline__ Moby *moby_of(s32 id) {
    Body *body = func_00511060(id);

    return body ? body->f14->f10(body) : 0;
}

/* A stand-in target at a point, or at the moby of a network id. It is read by the caller after the return, as on the disc, which gives its stack slot to later locals. */
static __inline__ Moby *target_of(vu0_q point, s32 id) {
    Moby aim;

    aim.position = point;
    if (id != D_00220630) {
        Moby *target = moby_of(id);

        if (target != 0) {
            aim.position = target->position;
        }
    }
    return &aim; /* FAKEMATCH: the address of a local of an inline: its stack slot is free again after the return, which gives it to the next saved[] (function.c, temp slots); an out parameter keeps the two addresses in saved registers. */
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Throws a shot from the muzzle: counts it, takes the level of a remote player's weapon over, aims along the given direction or at the target, and in single player keeps the throw below a top speed. */
void func_L01_0040B028(Moby *moby, Player *player, Shot *shot, vu0_q muzzle) {
    vu0_q velocity, place, way;
    Vars *vars = moby->vars;

    D_0038EAC0.f210[player->index][func_00546940(7)]++;
    if (player->f266D == 0) {
        func_0046C978(moby, 0, &muzzle);
        func_L01_0040AF08(&muzzle, player);
        if (D_0021E824 == 1 && player->f266D == 0) {
            u8 level = shot->level / 10;

            if (level != 0 && func_0054A7E0(player->items, 7) != level && func_0054A190(7, level) != 0) {
                func_00549DC0(player->items, level, -1, 7);
            }
        }
    }
    place = muzzle;
    if (shot->flags & 0x80) {
        velocity = VEC(shot->direction);
    } else {
        Moby *target = target_of(VEC(shot->point), shot->id);
        f32 speed = 6.5f;

        if (player->f1AE0 != 0) {
            speed = D_00220F68;
        }
        if (D_0021E824 == 1) {
            func_004E9498(player, &velocity, &place, target, 0, D_00220F6C, speed, D_00220F78 * 0.016666668f, D_00220F70 * 0.00027777778f);
        } else {
            func_004E9498(player, &velocity, &place, target, 0, D_00220F6C, speed, D_00220F74 * 0.016666668f, D_00220F70 * 0.00027777778f);
        }
    }
    way = velocity;
    D_003946F0[player->index] = 1;
    func_005165F8(player, -1);
    vars->rumble = func_00438D38(D_003A5178, player->pad);
    func_00473980(moby, 2, 2, 0, 0.0f);
    func_004E1F90(0, 0, moby);
    if (length_of(way) > 0.5f && D_0021E824 != 1) {
        way = vu0_resize_copy(way, 0.36666667f);
    }
    way = vu0_set_z(way, vu0_float_x(vec_z(way) + 0.03f));
    func_L01_0040F0C8(moby, &muzzle, &way, 0, player->moby, player, shot->f4, 0);
    vars->wait = func_00548580(7);
}
