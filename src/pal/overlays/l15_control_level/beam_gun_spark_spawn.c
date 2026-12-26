/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q position;
    f32 f10, f14, f18;
    s32 f1C, remaining, duration;
    f32 f28;
    u8 pad2C[0x3C - 0x2C];
    s32 type;
    u8 pad40[0x10];
} EffectSlot;

extern void *func_L15_004D71F0(void);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);

void beam_gun_spark_spawn(vu0_q position) {
    union {
        vu0_q vector;
        f32 lanes[4];
    } copy;
    EffectSlot *slot;
    s32 duration;
    f32 scale;

    slot = func_L15_004D71F0();
    if (slot != NULL) {
        copy.vector = vu0_copy(position);
        slot->position = copy.vector;
        slot->f10 = rand_range(0.0100000007f, 0.0200000014f);
        slot->f14 = rand_range(0.000200000009f, 0.000400000019f);
        scale = rand_range(0.25f, 0.75f);
        slot->f1C = 0;
        slot->f18 = scale;
        duration = rand_int(17, 50);
        slot->remaining = duration;
        slot->duration = duration;
        slot->f28 = rand_range(0.175f, 0.25f);
        slot->type = 2;
    }
}
