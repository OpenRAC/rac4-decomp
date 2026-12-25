/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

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
extern void func_L00_00575880(Moby *);
extern void func_L01_003E9EB8(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern Moby *func_L01_003E7248(vu0_q *, vu0_q *, s32, s32, vu0_q *, s32, s32, s32, s32);
extern void moby_delete(Moby *);
extern void func_L01_003EA180(void);
extern void callback_list_append(void *, void (*)(void), Moby *);

/* Updates a timed emitter object: it fires once at age 6, lives 20 frames and counts its age. */
void func_L01_003E9D50(Moby *moby) {
    u8 *vars = moby->vars;
    s32 state = moby->state;
    vu0_q start;
    Moby *shot;

    switch (state) {
    case 0:
        *(f32 *)(vars + 0x4C) = 2.0f;
        func_L00_00575880(moby);
        func_L01_003E9EB8(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        *(f32 *)(vars + 0x4C) += 0.33333334f;
        if (moby->age == 6) {
            start = vu0_add_xyz(moby->pos, vu0_scale_xyz(moby->forward, vu0_const_x(0x40880000)));
            shot = func_L01_003E7248(&start, &moby->forward, *(s32 *)(vars + 0x38), *(s32 *)(vars + 0x3C), &moby->forward, 1, 0,
                                     vars[0x22] != 0, *(s32 *)(vars + 0x44));
            if (shot != 0) {
                *(s32 *)(shot->vars + 0x48) = state;
            }
        }
        if (moby->age >= 20) {
            moby_delete(moby);
            return;
        }
        func_L01_003E9EB8(moby);
        callback_list_append(&draw_callbacks, func_L01_003EA180, moby);
        break;
    }
    if (moby->age < 0xFFFF) {
        moby->age++;
    }
}
