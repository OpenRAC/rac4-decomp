#include "common.h"
#include "names/core.h"

/* Multiplies the order+1 coefficients of coeff by successive powers of weight into out. */
void voice_weight_predictor(f32 *coeff, f32 *out, u32 order, f32 weight) {
    f32 factor = 1.0f;
    if ((s32)order >= 0) {
        order++;
        do {
            f32 value = *coeff++ * factor;
            factor *= weight;
            *out++ = value;
        } while (--order != 0);
    }
}
