/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 count;
    u8 pad04[0xC];
    vu0_q points[1];
} Path;

typedef struct {
    s32 path;
    s32 other;
    u8 pad08[4];
    u8 fC;
    u8 fD;
    u8 pad0E[2];
    s32 next;
    f32 f14;
    u8 pad18[4];
    f32 f1C;
    s32 node;
    u8 pad24[4];
    u8 loops;
    u8 pad29;
    s16 timer;
    s32 direction;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
    u8 padB0[0xC];
    s16 kind;
    u8 flags;
    u8 padBF[0x41];
} Moby;

typedef struct {
    u8 pad00[0x28];
    void (*start)(Moby *, Moby *, s32);
} Hook;

extern Moby *D_00222614;
extern Path *D_002940C0[];
extern s32 func_00453508(s16 *);
extern Hook *func_0046D428(s32, s32, s32);
extern void func_00473A88(Moby *, s32, s32);
extern s32 func_L06_004C6F18(Moby *, Vars *);
extern s32 func_L06_004C7010(Moby *, Vars *);
extern void func_L06_004C70B8(Moby *, Vars *);

/* Squared distance of two points in the ground plane. */
static __inline__ f32 distance2_xy(vu0_q a, vu0_q b)
{
    vu0_q saved[1];
    vu0_q d = vu0_sub_xyz(a, b);
    vu0_q sum = vu0_sum_xy(vu0_square(d));

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Moves another object along a path: waits, starts it, goes from point to point (once, in a loop or to and fro), rests. */
void func_L06_004C6BF8(Moby *moby)
{
    Vars *vars = moby->vars;
    Moby *other;
    Path *path;
    Hook *hook;

    if (moby->state == 0 && func_L06_004C6F18(moby, vars) == 0) {
        return;
    }
    other = D_00222614 + vars->other;
    path = D_002940C0[vars->path];
    hook = func_0046D428(other->kind, 0, 0x48);
    switch (moby->state) {
    case 1:
        if (vars->fC != 0) {
            func_00473A88(moby, 2, -1);
        } else if (vars->fD != 0) {
            func_00473A88(moby, 4, -1);
        } else {
            func_00473A88(moby, 3, -1);
        }
        break;
    case 2:
        if ((moby->flags & 4) == 0) {
            break;
        }
        moby->flags &= 0xFB;
        if (vars->fD != 0) {
            func_00473A88(moby, 4, -1);
            break;
        }
        func_00473A88(moby, 3, -1);
        /* fall through */
    case 3:
        if (func_L06_004C7010(moby, vars) == 0) {
            break;
        }
        func_00473A88(moby, 4, -1);
        /* fall through */
    case 4:
        hook->start(other, moby, 0);
        func_00473A88(moby, 5, -1);
        break;
    case 5:
        if (vars->fD != 0) {
            func_L06_004C7010(moby, vars);
        }
        if (distance2_xy(*(path->points + vars->node), other->position) < 4.0f) {
            func_L06_004C70B8(moby, vars);
            if (vars->direction != 0) {
                if (vars->direction > 0) {
                    s32 count = path->count;

                    if (vars->node == count - 1) {
                        vars->direction = -vars->direction;
                        vars->node = count - 2;
                    }
                } else if (vars->node == 0) {
                    vars->direction = -vars->direction;
                    vars->node = 1;
                }
            } else if (vars->node == path->count - 1) {
                if (vars->loops != 0) {
                    vars->node = 0;
                } else {
                    vars->f14 = 0.0f;
                    vars->f1C = 0.0f;
                    if (vars->next != -1) {
                        D_00222614[vars->next].flags |= 4;
                    }
                    func_00473A88(moby, 7, -1);
                }
            } else {
                vars->node++;
            }
        }
        break;
    case 6:
        if (vars->fD != 0) {
            func_L06_004C7010(moby, vars);
        }
        if (func_00453508(&vars->timer) != 0) {
            vars->f14 = vars->f1C;
            func_00473A88(moby, 5, -1);
        }
        break;
    case 7:
        if (vars->node < path->count - 1 && (moby->flags & 4)) {
            vars->f14 = 1.0f;
            vars->f1C = 1.0f;
            func_L06_004C70B8(moby, vars);
            moby->flags &= 0xFB;
        }
        break;
    }
}
