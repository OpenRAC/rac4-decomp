/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x2CF0];
    vu0_q forward;
} Hero;

typedef struct {
    u8 pad0[0xBC];
    s16 cls;
} Target;

typedef struct {
    Hero *hero;
    u8 count;
    u8 pad5[0xB];
    s16 classes[8];
    Target *targets[8];
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern s32 func_00472818(Target *);
extern vu0_q func_L01_00465FE8(Target *);
extern void func_L01_00465FB0(Moby *, s32);
extern void func_L01_00465F18(Moby *, s32, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The scalar product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Drops the targets that are gone, have become something else or are out of view, then closes the gaps in the list. */
void func_L01_00466FD8(Moby *moby, vu0_q eye) {
    Vars *vars = moby->vars;
    s32 i, j, k;

    for (i = 0; i < vars->count; i++) {
        s32 drop = 0;

        if (func_00472818(vars->targets[i])) {
            drop = 1;
        } else if (vars->targets[i]->cls != vars->classes[i]) {
            drop = 1;
        } else {
            vu0_q point = func_L01_00465FE8(vars->targets[i]);

            if (dot(point, point) != 0.0f) {
                if (dot(unit_of(vu0_sub_xyz(point, eye)), vars->hero->forward) < 0.8f) {
                    drop = 1;
                }
            }
        }
        if (drop) {
            func_L01_00465FB0(moby, i);
        }
    }
    for (k = 0; k < 8; k++) {
        if (vars->targets[k] == 0) {
            for (j = k + 1; j < 8; j++) {
                if (vars->targets[j] != 0) {
                    func_L01_00465F18(moby, k, j);
                    break;
                }
            }
        }
    }
}
