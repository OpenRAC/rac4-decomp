/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_01.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x6A - 0x21];
    u16 age;
    u8 pad6C[0xAC - 0x6C];
    u8 *vars;
    u8 padB0[0xE0 - 0xB0];
    vu0_q forward;
} Moby;

extern s32 draw_callbacks;
extern void func_L01_003EA750(Moby *);
extern void func_L01_003EA758(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern Moby *func_L01_003E7AA8(vu0_q *, vu0_q *, s32, s32, vu0_q *, s32, s32, s32, s32);
extern void func_0046C6B0(Moby *);
extern void func_L01_003EAA20(Moby *);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);

/* Updates a timed emitter object: it fires once at age 6, lives 17 frames and counts its age. */
void func_L01_003EA5F0(Moby *moby) {
    u8 *vars = moby->vars;
    s32 state = moby->state;
    vu0_q start;
    Moby *shot;

    switch (state) {
    case 0:
        *(f32 *)(vars + 0x4C) = 2.0f;
        func_L01_003EA750(moby);
        func_L01_003EA758(moby);
        func_00474368(moby, 1, -1);
        break;
    case 1:
        *(f32 *)(vars + 0x4C) += 0.40000004f;
        if (moby->age == 6) {
            start = vu0_add_xyz(moby->pos, vu0_scale_xyz(moby->forward, vu0_const_x(0x40880000)));
            shot = func_L01_003E7AA8(&start, &moby->forward, *(s32 *)(vars + 0x38), *(s32 *)(vars + 0x3C), &moby->forward, 1, 0,
                                     vars[0x22] != 0, *(s32 *)(vars + 0x44));
            if (shot != 0) {
                *(s32 *)(shot->vars + 0x48) = state;
            }
        }
        if (moby->age >= 17) {
            func_0046C6B0(moby);
            return;
        }
        func_L01_003EA758(moby);
        func_00449A28(&draw_callbacks, func_L01_003EAA20, moby);
        break;
    }
    if (moby->age < 0xFFFF) {
        moby->age++;
    }
}
