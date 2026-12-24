/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 f0, f1;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x44];
    u8 f64, f65;
    u8 pad66[0x42];
    void *fA8;
    Vars *fAC;
    u8 padB0[0xC];
    s16 fBC;
} Moby;

extern void func_L41_003E2C68(Moby *);
extern Moby *func_0046B930(s32, s32);
extern void func_0047B9B8(void *, void *);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern void func_004706F0(Moby *);

/* Makes one of these objects on the ground below a point. */
Moby *func_L41_003E29F8(vu0_q position, s32 kind, s32 count) {
    Vars *vars;
    Moby *moby = func_0046B930(0x2075, 0x2A0);

    if (moby != NULL) {
        func_0047B9B8(moby, NULL);
        moby->fBC = 0x266E;
        moby->f64 = 0xF;
        moby->f65 = 0x1E;
        moby->fA8 = func_L41_003E2C68;
        moby->f10 = vu0_set_z(position, vu0_float_x(func_00473FE8(position, 0, 0, 1.0f, 32.0f) + 0.15f));
        vars = moby->fAC;
        if (vars != NULL) {
            vars->f0 = kind;
            vars->f1 = count;
        }
        func_004706F0(moby);
    }
    return moby;
}
