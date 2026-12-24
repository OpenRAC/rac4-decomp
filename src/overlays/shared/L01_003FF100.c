/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct Vars {
    u8 pad00[0x120];
    vu0_q f120;
    void *f130;
    void *f134;
    s32 f138;
    s32 f13C;
    u8 pad140[4];
    s32 f144;
    u8 pad148[8];
    s32 f150;
    u8 pad154[6];
    s16 f15A;
    u8 pad15C[4];
    s32 f160;
    u8 pad164[4];
    s32 f168;
    s32 f16C;
    u8 pad170[0x2C];
    void *f19C;
    u8 pad1A0[0x84];
    s32 f224;
    u8 pad228[4];
    u8 f22C;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xD];
    s16 f2E;
    u8 pad30[4];
    u16 f34;
    u8 pad36[0x76];
    Vars *vars;
    u8 padB0[0xC];
    s16 oClass;
    u8 padBE[2];
    vu0_q rot[3];
} Moby;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    void (*fC)(Moby *);
} Hook;

typedef struct {
    u8 pad000[0x301];
    u8 f301;
    u8 pad302[2];
} Entry;

extern s32 D_0021DE10;
extern s32 D_0021DF64;
extern s32 D_0021E878;
extern Entry D_001F87F0[];
extern u8 D_00242360[];
extern Hook *func_0046D428(s32, s32, s32);
extern void func_0046BDD0(Moby *);
extern void func_L01_00588B08(Moby *);
extern s32 func_00472590(s32, s32);
extern s32 func_00472560(s32);
extern s32 func_004776D8(void *);
extern vu0_q func_0047ACC0(vu0_q, s32);
extern void func_0047AF68(vu0_q *, vu0_q, vu0_q *);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, Moby *, s32);
extern Moby *func_L01_003D3EB0(Moby *, s32);
extern void func_L01_003FF468(Moby *);

static __inline__ vu0_q along_up(vu0_q *m, f32 length) {
    return vu0_resize_copy(m[2], length);
}

/* Sets up a crate: removes it (running a class hook first) when its reward is already taken or it
 * belongs to an older visit, or starts its delayed state. Otherwise it picks a random turn, drops it
 * onto the ground under custom gravity, settles the stack and sets the values of its class. */
s32 func_L01_003FF100(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q first[3];
    vu0_q start;
    vu0_q end;

    if (moby->oClass == 0x1F7 && vars->f22C && ((D_001F87F0 + (D_0021DE10 - 1) % 20)->f301 >> vars->f22C & 1)) {
        Hook *hook = func_0046D428(0x2682, 0, 0x28);

        if (hook && hook->fC) {
            hook->fC(moby);
        }
        func_0046BDD0(moby);
        return 0;
    }
    if (D_0021DF64 < vars->f150) {
        func_0046BDD0(moby);
        return 0;
    }
    if (vars->f224) {
        moby->f2E = 0x7F80;
        moby->state = 7;
        func_L01_00588B08(moby);
        return 0;
    }
    vars->f168 = func_00472590(0xF0, 0x168);
    if (func_00472560(2)) {
        vars->f16C = -1;
    } else {
        vars->f16C = 1;
    }
    if (vars->f130 && !func_004776D8(vars->f130)) {
        vars->f130 = 0;
    }
    if (vars->f134 && !func_004776D8(vars->f134)) {
        vars->f134 = 0;
    }
    qzero_r(&vars->f120);
    moby->state = 1;
    vars->f138 = 0;
    if (moby->oClass == 0x1FF) {
        vars->f144++;
    }
    if (D_0021E878) {
        moby->f34 |= 0x100;
        func_0047AF68(moby->rot, func_0047ACC0(moby->pos, 0), first);
        start = along_up(moby->rot, 0.5f);
        end = along_up(moby->rot, -4.0f);
        end = vu0_add_xyz(end, moby->pos);
        start = vu0_add_xyz(start, moby->pos);
        if (func_00441088(&start, &end, 2, moby, 0)) {
            vu0_q next[3];

            moby->pos = *(vu0_q *)D_00242360;
            func_0047AF68(moby->rot, func_0047ACC0(moby->pos, 0), next);
        }
        vars->f160 = 1;
    }
    if (vars->f160 == 0) {
        vars->f13C |= 0x14;
        if (((u8)vars->f13C ^ 1) & 1) {
            func_L01_003FF468(moby);
        }
    }
    vars->f19C = 0;
    if (moby->oClass == 0x1FF) {
        vars->f15A = 0x64;
    } else if (moby->oClass == 0x1F5) {
        vars->f19C = func_L01_003D3EB0(moby, 0);
    }
    return 1;
}
