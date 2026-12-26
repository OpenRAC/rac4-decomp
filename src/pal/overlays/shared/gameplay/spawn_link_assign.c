#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    void *f00;
    u32 f04;
    void *f08;
    void *f0C;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u8 f20;
    u8 f21;
    u8 f22;
} ObjectState;

extern void *func_0045D090(void *object);

/* Fills a moby's spawn link record with its encounter, wave and spawn slot, state 2, and marks
   it active. */
void spawn_link_assign(void *object, void *encounter, void *wave, void *slot)
{
    ObjectState *state = func_0045D090(object);

    if (object != NULL && state != NULL) {
        u8 mode = 2;
        state->f00 = encounter;
        state->f08 = wave;
        state->f0C = slot;
        state->f21 = mode;
        state->f04 = 0;
        state->f10 = 0;
        state->f14 = 0;
        state->f18 = 0;
        state->f1C = 0;
        state->f20 = 0;
        state->f22 = 1;
    }
}
