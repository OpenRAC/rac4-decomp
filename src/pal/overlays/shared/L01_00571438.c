/* cflags: -fno-schedule-insns */
#include "common.h"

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

/* Initialize the state supplied by the object. */
void func_L01_00571438(void *object, void *arg1, void *arg2, void *arg3)
{
    ObjectState *state = func_0045D090(object);

    if (object != NULL && state != NULL) {
        u8 mode = 2;
        state->f22 = 1;
        state->f00 = arg1;
        state->f08 = arg2;
        state->f0C = arg3;
        state->f21 = mode;
        state->f04 = 0;
        state->f10 = 0;
        state->f14 = 0;
        state->f18 = 0;
        state->f1C = 0;
        state->f20 = 0;
    }
}
