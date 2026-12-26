/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"

#include "vu0.h"
#include "names/levels.h"

struct Moby;

typedef struct {
    vu0_q direction;
    struct Moby *source;
    s32 flags;
    u8 pad18;
    u8 f19;
    u8 pad1A[2];
    f32 damage;
    s32 active;
} DamageRecord;

/* Initialize the buffer with an object pointer and two input values. */
void damage_record_init_level(void *out, struct Moby *moby, s32 mode, f32 value)
{
    DamageRecord *state = out;

    state->source = moby;
    state->flags = mode;
    state->damage = value;
    qzero(&state->direction);
    state->active = 0;
    state->f19 = 0;
}
