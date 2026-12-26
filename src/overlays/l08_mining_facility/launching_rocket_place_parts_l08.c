/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    u8 *vars;
    u8 padB0[0x40];
    vu0_q rotation;
} Moby;

extern f32 angle_add(f32, f32);

/* Places the eight parts of an object on it and turns each one 45 degrees further. */
void launching_rocket_place_parts_l08(Moby *o) {
    Moby **parts = (Moby **)(o->vars + 0x5C0);
    s32 i;

    for (i = 0; i < 8; i++) {
        if (parts[i] != 0) {
            parts[i]->position = o->position;
            parts[i]->rotation = o->rotation;
            parts[i]->position = vu0_add_z(parts[i]->position, vu0_lit_x(1.7f));
            ((f32 *)&parts[i]->rotation)[2] = angle_add(((f32 *)&parts[i]->rotation)[2], i * 45.0f * 0.017453292f);
        }
    }
}
