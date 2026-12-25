/* cflags: @divpad -mvu0-use-vf0-vf10 -G16 -ffast-math */
/* PAL near miss. MATCH, only with the code marked FAKEMATCH.
 * Check: python3 tools/check_func.py --version pal func_L15_004E81A8 nonmatching/pal/l15_control_level/func_L15_004E81A8.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0x58];
    u8 damage;
    u8 pad059[0xF0 - 0x59];
    void *target;
    u8 pad0F4[0x104 - 0xF4];
    f32 turn;
    u8 pad108[0x120 - 0x108];
    f32 spin;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x6A - 0x21];
    u16 timer;
    u8 pad6C[0xAC - 0x6C];
    Vars *vars;
    u8 padB0[0xF8 - 0xB0];
    f32 yaw;
} Moby;

extern s32 D_0021DE40;
extern s32 D_00222794;
extern s32 D_002227E0;
extern s16 *D_00288C20[];
extern vu0_q D_002225D0;
extern s32 D_00222518;
s32 D_0022221C = 0;

extern s32 func_00472E40(s32);
extern s32 func_004E3078(s32, s32, void *, void *, s32);
extern void func_00474368(Moby *, s32, s32);
extern void func_00474E58(Moby *, Moby *, f32, s32, vu0_q, vu0_q);
extern void func_00474B88(void *, void *, s32, vu0_q, f32);
extern f32 func_00454328(f32, f32);
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, Moby *, void *);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern void func_L15_004E8670(Moby *);

/* The start of a group's list of moby numbers; the last number of a list has its top bit set. */
static __inline__ s16 *first(s32 group) {
    return D_00288C20[group];
}

static __inline__ Moby *moby_at(s16 *list) {
    return (Moby *)(D_00222794 + ((*(u16 *)list & 0x7FFF) << 8));
}

static __inline__ void copy_xyz_to(vu0_q *v, vu0_q xyz) {
    *v = vu0_set_xyz(*v, xyz);
}

static __inline__ void add_to(vu0_q *v, const vu0_q *by) {
    *v = vu0_add_xyz(*v, *by);
}

/* Runs once per frame for a whole group: ends early when a member is in state 2, calls func_00474E58 for the rest when fewer than
 * three are left, turns the members in state 3 when nobody is in state 4, and tests the beams of those in state 4. */
void func_L15_004E81A8(Moby *moby, s32 group) {
    Vars *vars = moby->vars;
    Moby *member;
    s32 ready;
    s32 busy;
    s32 count;
    s32 least;

    if (D_0022221C == D_0021DE40) {
        return;
    }
    D_0022221C = D_0021DE40;
    ready = 1;
    busy = 0;
    count = 0;
    least = 1000;
    {
        s16 *list = D_00288C20[group];

        for (;; list++) {
            if ((group & 0xFF) == 0xFF) break;
            if (D_002227E0 < group) break;
            if (list == 0) break;
            if (list[-1] < 0 && list != D_00288C20[group]) break;
            member = moby_at(list);
            if (member == 0) break;
            if (member->state != 7) {
                count++;
                if (member->timer < least) {
                    least = member->timer;
                }
            }
            if (member->state == 2) {
                /* FAKEMATCH: an empty statement. Its loop note keeps the loop pass from moving this exit out of the loop,
                   behind the return of the next one; the disc has it in place. */
                do { } while (0);
                ready = 0;
                break;
            }
            if (member->state == 4) {
                busy = 1;
            }
        }
    }
    if (ready == 0) {
        return;
    }
    if (count < 3) {
        {
            s16 *list = D_00288C20[group];

            for (; (group & 0xFF) != 0xFF && group <= D_002227E0 && list != 0 && (list[-1] >= 0 || list == first(group)); list++) {
                member = moby_at(list);
                if (member == 0) break;
                if (member->state != 7) {
                    func_00474E58(moby, 0, 1000.0f, 0x800, member->position, D_002225D0);
                }
            }
        }
        return;
    }
    if (busy == 0 && least > 25) {
        f32 turn = -0.7853982f;
        f32 back;

        if (func_00472E40(2) != 0) {
            turn = 0.7853982f;
        }
        back = -turn;
        func_004E3078(1, 0, vars->target, 0, 0x26A8);
        {
            s16 *list = D_00288C20[group];

            for (; (group & 0xFF) != 0xFF && group <= D_002227E0 && list != 0 && (list[-1] >= 0 || list == first(group)); list++) {
                member = moby_at(list);
                if (member == 0) break;
                if (member->state == 3) {
                    Vars *other = member->vars;

                    func_00474368(member, 4, -1);
                    other->turn = turn;
                    other->spin = back;
                }
            }
        }
    }
    {
        s16 *list = D_00288C20[group];

        for (;; list++) {
            if ((group & 0xFF) == 0xFF) break;
            if (D_002227E0 < group) break;
            if (list == 0) break;
            if (list[-1] < 0 && list != D_00288C20[group]) break;
            member = moby_at(list);
            if (member == 0) break;
            if (member->state == 4) {
                vu0_q damage[3];
                f32 pair[2];
                s32 vf15;
                vu0_q points[2];
                Vars *other = member->vars;

                func_00474B88(damage, moby, 0x801, D_002225D0, other->damage);
                points[1] = member->position;
                vu0_sin_cos(func_00454328(member->yaw, other->turn), pair, vf15);
                copy_xyz_to(&points[0], vu0_join(vu0_quad_floats(pair[1] * 12.0f, pair[0] * 12.0f), vu0_pair_const_q(0, 0)));
                add_to(&points[0], &member->position);
                func_004416B0(&points[1], &points[0], 0, member, damage);
            }
        }
    }
    func_00449A28(&D_00222518, func_L15_004E8670, moby);
}
