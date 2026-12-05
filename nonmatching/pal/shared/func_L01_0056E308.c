/* cflags: -O1 */
/* PAL SCES_532.85 near miss.
 * BYTES 8/84 (4 words differ). The final two flag-byte loads use a different register and the compiler emits
 * a conditional move.
 * Checks the countdown and whether completed bits cover the required mask. Zero required bits additionally
 * need the empty-ready flag, and every successful result requires the enabled flag. All 13 PAL bodies are
 * byte-identical and have no relocations.
 * Run python3 tools/check_func.py --version pal func_L01_0056E308
 * nonmatching/pal/shared/func_L01_0056E308.c --diff from the official clone.
 */
#include "common.h"

typedef struct {
    u8 pad000[0x174];
    u32 required;
    u32 complete;
    u8 pad17c[0x20];
    s32 timer;
    u8 pad1a0[0x3B];
    u8 empty_ready;
    u8 enabled;
} ReadinessState;

s32 func_L01_0056E308(void *object)
{
    ReadinessState *state = object;
    s32 result;
    u32 complete;

    if (state == NULL) {
        return 0;
    }
    result = 0;
    if (state->timer > 0) {
        goto done;
    }
    complete = state->complete & state->required;
    if (complete != state->required) {
        goto done;
    }
    if (complete == 0 && state->empty_ready == 0) {
        goto done;
    }
    if (state->enabled != 0) {
        result = 1;
    }
done:
    return result;
}
