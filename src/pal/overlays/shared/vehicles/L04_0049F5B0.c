/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x47];
    u8 state;
    u8 pad68[0x44];
    u8 *vars;
    u8 padB0[0x40];
    f32 pitch;
    f32 roll;
} Moby;

extern s32 current_level;
extern s32 D_0021E714[1];
extern s32 D_0021E718;
extern u8 D_L00_00222390[4];
extern u8 D_L04_003A4640[];
extern s32 func_00453CE8(void *);
extern s32 func_00453D80(void *);
extern s32 func_0045E1E0__pal(s16, s16, s32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_L01_006B7330(void *, Moby *, s32, void *);
extern void func_L04_00499920(Moby *);
extern void func_L04_0049A1D0(Moby *, void *, s32, s32, s32);
extern void func_L04_0049E458(void *, s32);
extern void func_L04_0049E548(void *, s32);
extern void func_L04_0049E640(Moby *);
extern void walker_throw_foot_dust(Moby *);
extern void func_L04_0049ECA8(Moby *);
extern void func_L04_0049EF88(Moby *);

/* Lets the object sink and tilt while its timer runs, with a sound and a shake at the start, then moves its parts. */
void func_L04_0049F5B0(Moby *moby) {
    u8 *vars = moby->vars;
    u8 *data = *(u8 **)(vars + 0x2D0);
    s32 time;

    if (moby->state == 0xB || (moby->state == 9 && (*(u16 *)(vars + 0x314) & 8))) {
        if (moby->state == 0xB) {
            time = *(s32 *)(data + 0x2C8);
            func_00453CE8(data + 0x2C8);
        } else {
            time = *(vars + 0x2D6);
            func_00453D80(vars + 0x2D6);
        }
        if (time >= 0x94) {
            if (time == 0x96) {
                func_004E2EF0(0xD, 0, moby);
                if (D_0021E714[0] == 0 && D_0021E718 == 0 && current_level == 4) {
                    func_0045E1E0__pal(0x26C1, 0x6A, 2);
                }
            }
            func_00472EB8(-1.5f, 1.5f);
            func_00472EB8(-1.5f, 1.5f);
            func_00472EB8(-1.0f, 0.0f);
            func_L04_0049A1D0(moby, D_L00_00222390, 2, 0x14, 1);
        }
        moby->pitch += 0.0034906587f;
        moby->roll += 0.0034906587f;
        moby->position = vu0_sub_z(moby->position, vu0_const_x(0x3C449BA7));
        *(s32 *)(data + 0x2F0) = 0;
        qzero(data + 0x250);
    }
    func_L04_0049ECA8(moby);
    func_L04_00499920(moby);
    func_L04_0049E640(moby);
    walker_throw_foot_dust(moby);
    func_L04_0049EF88(moby);
    func_L04_0049E458(vars, 0);
    func_L04_0049E458(vars, 1);
    func_L04_0049E548(vars, 2);
    func_L04_0049E548(vars, 3);
    func_L01_006B7330(data, moby, 5, D_L04_003A4640);
}
