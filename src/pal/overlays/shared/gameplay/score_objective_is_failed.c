#include "pal/difficulty.h"
#include "names/pal/levels.h"

typedef struct Type2 {
    u8 pad0[0xAC];
    u8 *fAC;
} Type2;

extern s32 score_objective_is_over(void *arg0);

/* Compares the state value with the selected threshold. */
s32 score_objective_is_failed(Type2 *arg0)
{
    u8 *state;
    s32 *thresholds;

    if (score_objective_is_over(arg0) != 0) {
        state = arg0->fAC;
        thresholds = (s32 *)(state + 0x74);
        if (*(s32 *)(state + 0x88) < thresholds[D_0021DF64]) {
            return 1;
        }
    }
    return 0;
}
