/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 f0;
    u8 pad4[0xC];
    vu0_q f10[1];
} Path;

typedef struct {
    vu0_q f0;
    Path *f10;
    u8 pad14[4];
    s32 f18;
} Route;

typedef struct {
    u8 pad0[0xFC];
    u8 fFC;
    u8 padFD[3];
    Route *f100;
    s32 f104;
    s32 f108;
} Vars;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Vars *fAC;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
} Moby;

extern s32 D_0021DDB4;
extern s32 D_0021DE10;
extern s32 D_0021EBD8;
extern s32 D_00222A98;
extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern void func_00473A88(Moby *, s32, s32);
extern s32 func_004E1F90(s32, s32, Moby *);
extern s32 func_L00_005A00F8(void);
extern void func_L01_003C9FC8(Moby *);
extern void func_L01_003CA330(Moby *);
extern void func_L01_003CA498(Moby *);
extern void func_L01_003CA520(Moby *);
extern void func_L01_003CA630(Moby *);
extern void func_L01_003CAD88(Moby *);
extern s32 func_L01_0056DB18(s32);
extern s32 func_L01_00626740(s32, void *);

/* Updates a gate that follows a route: notes whether the route is a closed loop, then opens and closes with its two
   switches, with other sounds in the last mission, and is drawn while it is in use. */
void func_L01_003C9D38(Moby *self) {
    Vars *vars = self->fAC;
    s32 state;

    if (self->f20 == 0) {
        func_L01_003CA520(self);
    }
    if ((D_0021DE10 == 0xE || D_0021DE10 == 0x22) && D_0021EBD8 == 0 && vars->f100 != NULL && vars->f100->f10 != NULL) {
        vu0_q saved[1];
        Path *path = vars->f100->f10;
        vu0_q *last = (vu0_q *)((path->f0 << 4) + (s32)path);
        vu0_q gap = vu0_sub_xyz(*last, path->f10[0]);
        vu0_q sum = vu0_dot_xyz(gap, gap);

        saved[0] = sum;
        if (vu0_read_x(sum) < 0.5f) {
            vars->f100->f18 = 1;
        } else {
            vars->f100->f18 = 0;
        }
    }
    state = self->f20;
    if (state == 1) {
        if (vars->f104 == -1 || func_L01_0056DB18(vars->f108) != 0) {
            func_L01_003C9FC8(self);
            if (D_0021DDB4 == 1 || func_L00_005A00F8() != 0) {
                func_004E1F90(1, 0x110, self);
            } else {
                func_004E1F90(1, 0, self);
            }
            func_00473A88(self, 2, -1);
        }
        func_004493E8(&D_00222A98, func_L01_003CA630, self);
    } else if (state == 2) {
        if (func_L01_00626740(0, self) == 0 && vars->fFC == 0) {
            if (D_0021DDB4 == 1 || func_L00_005A00F8() != 0) {
                func_004E1F90(0, 0x114, self);
            } else {
                func_004E1F90(0, 4, self);
            }
        }
        if (vars->fFC != 0 || (self->fBE & 4)) {
            func_L01_003CAD88(self);
            func_L01_003CA330(self);
            self->fBE &= ~4;
        }
        if (vars->f108 != -1 && func_L01_0056DB18(vars->f108) == 0) {
            func_L01_003CA498(self);
            func_00473A88(self, 1, -1);
        }
        func_004493E8(&D_00222A98, func_L01_003CA630, self);
    } else if (state == 3) {
        vars->f100->f0 = vu0_set_w(vars->f100->f0, vu0_w_bits(0));
    }
}
