#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x120];
    f32 stick_x;
    f32 stick_y;
    u8 pad1[0x2E08 - 0x128];
    f32 stick_amount;
    f32 stick_angle;
    u8 pad2[0x2E38 - 0x2E10];
    f32 f2E38;
    u8 pad3[0x2F00 - 0x2E3C];
    u8 *pad;
} Hero;

extern f32 func_L00_005BCEC8(f32, f32);
extern void hero_update_strafe_flag();
extern f32 vector_length_capped_one(void *, void *);
extern s32 hero_stick_input_skip_once;

// Runs `hero_update_strafe_flag`, then while `hero_stick_input_skip_once` is 0 copies two floats from the 0x2F00 block into the object and stores three results; otherwise clears `hero_stick_input_skip_once`.
void hero_update_stick_input(Hero *o) {
    hero_update_strafe_flag(o);
    if (hero_stick_input_skip_once != 0) {
        hero_stick_input_skip_once = 0;
    } else {
        o->stick_x = *(f32 *)(o->pad + 0x108);
        o->stick_y = -*(f32 *)(o->pad + 0x10C);
        o->f2E38 = vector_length_capped_one(o, &o->stick_x);
        o->stick_amount = vector_length_capped_one(o, &o->stick_x);
        o->stick_angle = func_L00_005BCEC8(o->stick_x, o->stick_y);
    }
}
