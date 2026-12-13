/* PAL SCES_532.85 near miss. BYTES 24/252 (7 words differ).
 * First differing words at +0xBC, +0xC0, +0xC4, +0xC8.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_0014F278 nonmatching/pal/core/func_0014F278.c --diff
 */
#include "common.h"

void func_0014F278(f32 *input, s16 offset, s16 prefix, f32 *output, f32 scale) {
    f32 inputSum = 0.0f;
    f32 outputSum = 0.0f;
    f32 *inputCursor;
    f32 *outputCursor;
    f32 correction;
    s32 i;

    if (scale == 1.0f && offset == 0 && prefix == 0) {
        return;
    }
    i = 0;
    inputCursor = input;
    outputCursor = output;
    for (; i < 65; i++) {
        if (i >= prefix) {
            s32 mapped = (s32)((u32)(s32)((f32)i * scale) + (u32)(s32)offset);

            *outputCursor = input[mapped];
            if (mapped < 65) {
                *outputCursor = input[mapped];
            } else {
                *outputCursor = input[64];
            }
        } else {
            *outputCursor = *inputCursor;
        }
        {
            f32 currentInput = *inputCursor;
            f32 currentOutput = *outputCursor;

            inputSum += currentInput;
            outputSum += currentOutput;
        }
        inputCursor++;
        outputCursor++;
    }
    correction = (inputSum - outputSum) / (f32)i;
    for (i = 64; i >= 0; i--) {
        f32 value = *output;

        output++;
        *input = value + correction;
        input++;
    }
}
