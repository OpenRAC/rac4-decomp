/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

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
extern void explosive_shot_emitter_rings_spawn(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern Moby *explosive_shot_spawn(vu0_q *, vu0_q *, s32, s32, vu0_q *, s32, s32, s32, s32);
extern void moby_delete_pal(Moby *);
extern void explosive_shot_glow_draw(Moby *);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);

/* Updates a timed emitter object: it fires once at age 6, lives 17 frames and counts its age. */
void explosive_shot_emitter_update(Moby *moby) {
    u8 *vars = moby->vars;
    s32 state = moby->state;
    vu0_q start;
    Moby *shot;

    switch (state) {
    case 0:
        *(f32 *)(vars + 0x4C) = 2.0f;
        func_L01_003EA750(moby);
        explosive_shot_emitter_rings_spawn(moby);
        func_00474368(moby, 1, -1);
        break;
    case 1:
        *(f32 *)(vars + 0x4C) += 0.40000004f;
        if (moby->age == 6) {
            start = vu0_add_xyz(moby->pos, vu0_scale_xyz(moby->forward, vu0_const_x(0x40880000)));
            shot = explosive_shot_spawn(&start, &moby->forward, *(s32 *)(vars + 0x38), *(s32 *)(vars + 0x3C), &moby->forward, 1, 0,
                                     vars[0x22] != 0, *(s32 *)(vars + 0x44));
            if (shot != 0) {
                *(s32 *)(shot->vars + 0x48) = state;
            }
        }
        if (moby->age >= 17) {
            moby_delete_pal(moby);
            return;
        }
        explosive_shot_emitter_rings_spawn(moby);
        callback_list_append_pal(&draw_callbacks, explosive_shot_glow_draw, moby);
        break;
    }
    if (moby->age < 0xFFFF) {
        moby->age++;
    }
}
