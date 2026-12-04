/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * SIZE ours 112 / disc 116. The only missing instruction is a NOP before div.s in all seven PAL placements.
 * Uses the difficulty-indexed percentage and scale to calculate the threshold, then tests that the pending
 * count is nonpositive and the main count is below it. Removing only the retail NOP at +0x3C for diagnosis
 * matches every remaining word. All seven data relocations match the PAL D_0021DF64 binding to 0021DFEC.
 * Run python3 tools/check_func.py --version pal func_L01_004B07F0
 * nonmatching/pal/shared/func_L01_004B07F0.c --diff.
 */
#include "common.h"

typedef struct {
    u8 pad00[0x8C];
    s32 percentage[5];
    s32 scale;
    u8 padA4[4];
    s32 count;
    s32 pending;
} ThresholdState;

typedef struct {
    u8 pad00[0xAC];
    ThresholdState *state;
} ThresholdObject;

extern s32 D_0021DF64;

/* Test whether the object's count is below the scaled difficulty threshold. */
s32 func_L01_004B07F0(ThresholdObject *object)
{
    ThresholdState *state = object->state;
    s32 limit = (s32)((f32)state->scale * (f32)state->percentage[D_0021DF64] / 100.0f + 0.5f);
    if (state->pending <= 0) {
        if (state->count < limit) {
            return 1;
        }
    }
    return 0;
}
