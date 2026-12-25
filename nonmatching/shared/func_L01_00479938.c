/* Not matching yet: BYTES 31/1100 (9 words differ) (tools/try_func.py func_L01_00479938 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x46];
    u8 kind;
} Target;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Target *target;
    u8 pad28[0xAC - 0x28];
    void *vars;
} Moby;

typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 slot;
    s32 id;
} Player;

typedef struct {
    u8 pad0[0x10];
    vu0_q front;
    vu0_q point;
    u8 pad30[0x3E - 0x30];
    u8 timer;
    u8 pad3F[0x98 - 0x3F];
    Player *owner;
} Vars;

typedef struct {
    vu0_q point;
    u8 pad10[0x10];
    vu0_q normal;
} Hit;

extern Hit D_00242360;
extern Moby *D_00247800[];
extern Player *D_003660F8[];

extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00453568(void *);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);
extern void func_004EE000(s32);
extern void func_004EE150(void);
extern s32 func_L00_005A7230(vu0_q *, s32, void *, void *, f32);
extern void func_L01_0047AEC8(vu0_q, vu0_q, Player *);

static __inline__ vu0_q up_axis(void) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return up[0];
}

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q unit = v;

    vu0_normalize(&unit);
    return unit;
}

static __inline__ s32 hits(vu0_q *from, vu0_q *to) {
    if (func_00441088(from, to, 0x82, 0, 0)) {
        return 1;
    }
    return 0;
}

static __inline__ vu0_q ground(vu0_q *from, vu0_q *to, vu0_q *point, vu0_q normal) {
    if (hits(from, to)) {
        *point = D_00242360.point;
        return unit_of(D_00242360.normal);
    }
    return normal;
}

static __inline__ s32 owner_of(Player *player) {
    s32 owner = player->slot;

    if (owner >= 0) {
        Player *other = D_003660F8[owner];

        owner = other ? other->id : -1;
    } else {
        owner = -1;
    }
    return owner;
}

static __inline__ s32 count_near(vu0_q *point, Player *player, f32 range) {
    Moby *moby = player->moby;
    s32 count;

    func_004EE000(owner_of(player));
    count = func_L00_005A7230(point, 0x81, moby, 0, range);
    func_004EE150();
    return count;
}

/* Drops a new object on the ground at a random place beside a moby now and then, or on the spot below a target near there. */
void func_L01_00479938(Moby *moby) {
    Vars *vars = moby->vars;

    if (func_00453568(&vars->timer)) {
        vu0_q from, to;
        vu0_q side, ahead, start, up, normal;
        s32 count, i;

        vars->timer = func_00472590(8, 12);
        up = up_axis();
        side = unit_of(vu0_cross_xyz(vars->front, up, vars->front));
        ahead = unit_of(vu0_cross_xyz(up, side, up));
        func_0046C978(moby, 1, &from);
        start = from;
        up = vu0_scale_xyz(up, vu0_const_x(0x41C80000));
        start = vu0_sub_xyz(start, up);
        side = vu0_scale_xyz(side, vu0_float_x(func_00472630(0.0f, 5.0f)));
        start = vu0_add_xyz(start, side);
        ahead = vu0_scale_xyz(ahead, vu0_float_x(func_004725D8(0.0f, 50.0f)));
        to = vu0_add_xyz(start, ahead);
        normal = up_axis();
        if (hits(&from, &to)) {
            vars->point = D_00242360.point;
            normal = unit_of(D_00242360.normal);
        } else {
            vars->point = to;
        }
        count = count_near(&vars->point, vars->owner, 4.0f);
        for (i = 0; i < count; i++) {
            Moby *found = D_00247800[i];

            if ((found && found->target && found->target->kind == 5) ||
                (found && found->target && found->target->kind == 0xD)) {
                vu0_q rise = up_axis(), fall = up_axis();
                vu0_q end;

                from = vu0_add_xyz(D_00247800[i]->position, vu0_scale_lit(rise, 2.0f));
                end = from;
                end = vu0_sub_xyz(end, vu0_scale_lit(fall, 4.0f));
                to = end;
                normal = ground(&from, &to, &vars->point, normal);
            }
        }
        func_L01_0047AEC8(vars->point, normal, vars->owner);
    }
}
