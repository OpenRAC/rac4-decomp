#include "common.h"
#include "pal/l01_object_callback.h"

typedef struct {
    u8 pad00[0x26E];
    u8 countdown;
    u8 pad26F[0x282 - 0x26F];
    u8 timers[2];
} CallbackState;

extern s32 func_L01_004FFD18(void *object);
extern void func_L01_004FFEC0(void *object);

void func_L01_004FFD68(void *object, CallbackState *state)
{
    u8 *timer;

    if (!func_L01_004FFD18(object))
        return;

    if (state->countdown) {
        state->countdown--;
        timer = state->timers;
        do {
            if (*timer)
                (*timer)--;
            timer++;
        } while ((s32)timer < (s32)(state->timers + 2));
    }

    func_004493E8(&D_L01_00222B98, func_L01_004FFEC0, object);
}
