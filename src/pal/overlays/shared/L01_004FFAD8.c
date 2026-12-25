/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct { u8 pad0[0x10]; vu0_q f10; } Target;
typedef struct {
    u8 pad0[8];
    Target *(*f8)(void *, s32);
    s32 (*fC)(void *, s32, vu0_q *);
} Info;
typedef struct {
    u8 pad0[0x50];
    f32 f50;
    u8 pad54[0x22C - 0x54];
    f32 f22C;
    f32 f230;
    u8 pad234[0x23C - 0x234];
    f32 f23C;
    s32 f240;
    u8 pad244[0x254 - 0x244];
    void *f254;
    u8 pad258[0x280 - 0x258];
    u8 f280;
} Vars;
typedef struct {
    u8 pad0[0x67];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    Vars *fAC;
} Moby;

extern Info *func_L01_004FC678(Moby *);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern vu0_q func_L01_004FF490(Moby *);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern f32 func_L01_00653FD8(f32);
extern s32 func_L01_004FE4D0(Moby *, s32, vu0_q, vu0_q);
extern s32 D_0021DE40;
extern s32 D_00223220;

/* Aims the launcher and fires the next of its six barrels when it is ready. */
void func_L01_004FFAD8(Moby *moby) {
    Vars *vars = moby->fAC;
    Info *info = func_L01_004FC678(moby);
    vu0_q pos;
    vu0_q out;
    vu0_q m;
    vu0_q q;
    u8 k;
    s32 due;
    Target *target;

    if (vars->f50 <= 0.0f) {
        return;
    }
    k = moby->f67;
    if (k == 10) {
        return;
    }
    if (k == 11) {
        return;
    }
    if (k == 7) {
        return;
    }
    if (k == 8) {
        return;
    }
    due = 0;
    if (0.0f < vars->f23C) {
        s32 t = (s32)((1.0f - vars->f23C / 0.26179942f) * 14.0f) + 3;
        due = D_0021DE40 >= vars->f240 + t;
    }
    m = func_004FF8C0(&D_00223220, 1.0f, vars->f22C, -vars->f230);
    q = func_L01_004FF490(moby);
    target = info->f8 != 0 ? info->f8(vars->f254, 0) : 0;
    if (target != 0) {
        pos = target->f10;
    } else if (info->fC == 0 || !info->fC(vars->f254, 0, &pos)) {
        pos = vu0_add_xyz(q, vu0_scale_xyz(m, vu0_const_x(0x42200000)));
    }
    if (due) {
        vu0_q dir;

        func_0046D258(moby, vars->f280 + 4, &out);
        dir = vu0_sub_xyz(pos, out);
        dir = vu0_resize_at(&dir, func_L01_00653FD8(1.8000001f));
        func_L01_004FE4D0(moby, vars->f280 + 4, out, dir);
        vars->f280 = (vars->f280 + 1) % 6;
        vars->f240 = D_0021DE40;
    }
}
