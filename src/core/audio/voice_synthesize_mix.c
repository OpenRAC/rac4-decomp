/* cflags: @divpad -fno-opt-stack */
/* C adapted from OpenRAC/rac3-decomp voice_mix_harmonics. */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    void *state;
    s32 pad4[2];
    f32 *work;
    s32 pad10[3];
    f32 *phases;
    f32 *levels;
    s32 pad24[8];
    f32 volume;
} VoiceSynth;

extern s32 voice_vu_mode[];
extern f32 *voice_mix_sine_table[];
extern f32 *voice_cosine_table[];
extern const f32 voice_radians_to_table_index[];
extern void *voice_clear_memory(void *, s32, s32);
extern void voice_vu_inverse_fft(f32 *, f32 *, s32);
extern void voice_inverse_real_fft(f32 *, f32 *, s32);

/* Adds up the harmonics of three synths, each at its own frequency step, as a spectrum in the
 * scratchpad, turns it into samples and crossfades 80 of them into output; length sets the ramp.
 * The samples after those are kept in the first synth's work area for the next call. */
void voice_synthesize_mix(f32 stepA, s32 countA, f32 stepB, s32 countB, f32 stepC, s32 countC,
                   s32 length, s16 *output, VoiceSynth *synthA, VoiceSynth *synthB, VoiceSynth *synthC)
{
    f32 *real = (f32 *)0x700037D0;
    f32 *imag = (f32 *)0x70003BE0;
    f32 *phaseA = synthA->phases;
    f32 *levelA = synthA->levels;
    f32 *phaseB = synthB->phases;
    f32 *levelB = synthB->levels;
    f32 *phaseC = synthC->phases;
    f32 *levelC = synthC->levels;
    f32 *history;
    f32 volumeA;
    f32 volumeB;
    f32 volumeC;
    f32 frequencyBin = stepA;
    f32 oldWeight;
    f32 newWeight;
    f32 increment;
    f32 *even;
    f32 *odd;
    f32 sample;
    s32 i;
    s32 j;
    s32 bin;
    s32 angle;
    f32 amplitude;

    volumeA = synthA->volume * 0.5f;
    history = synthA->work;
    volumeB = synthB->volume * 0.5f;
    volumeC = synthC->volume * 0.5f;
    length >>= 1;
    voice_clear_memory(real, 0, 257 * sizeof(f32));
    voice_clear_memory(imag, 0, 257 * sizeof(f32));
    for (i = 0; i < countA; i++) {
        bin = (s32)(frequencyBin + 0.5f);
        amplitude = levelA[i] * volumeA;
        angle = (s32)(phaseA[i] * voice_radians_to_table_index[0] + 0.5f);
        angle &= 255;

        real[bin] = amplitude * voice_cosine_table[0][angle];
        imag[bin] = amplitude * voice_mix_sine_table[0][angle];
        frequencyBin += stepA;
    }
    frequencyBin = stepB;
    for (i = 0; i < countB; i++) {
        bin = (s32)(frequencyBin + 0.5f);
        amplitude = levelB[i] * volumeB;
        angle = (s32)(phaseB[i] * voice_radians_to_table_index[0] + 0.5f);
        angle &= 255;

        real[bin] += amplitude * voice_cosine_table[0][angle];
        imag[bin] += amplitude * voice_mix_sine_table[0][angle];
        frequencyBin += stepB;
    }
    frequencyBin = stepC;
    for (i = 0; i < countC; i++) {
        bin = (s32)(frequencyBin + 0.5f);
        amplitude = levelC[i] * volumeC;
        angle = (s32)(phaseC[i] * voice_radians_to_table_index[0] + 0.5f);
        angle &= 255;

        real[bin] += amplitude * voice_cosine_table[0][angle];
        imag[bin] += amplitude * voice_mix_sine_table[0][angle];
        frequencyBin += stepC;
    }
    if (voice_vu_mode[0] > 0) {
        voice_vu_inverse_fft(real, imag, 512);
    } else {
        voice_inverse_real_fft(real, imag, 512);
    }

    increment = length > 0 ? 1.0f / length : 0.0f;
    even = (f32 *)0x70003B30;
    odd = (f32 *)0x70003F40;
    newWeight = 0.0f;
    oldWeight = 1.0f;
    /* Each iteration writes an even and an odd sample. */
    j = 40;
    do {
        sample = *output * oldWeight + *even++ * newWeight;
        *output = (s16)(sample + 0.5f);
        output++;
        newWeight += increment;
        oldWeight -= increment;
        sample = *output * oldWeight + *odd++ * newWeight;
        *output = (s16)(sample + 0.5f);
        output++;
        newWeight += increment;
        oldWeight -= increment;
    } while (--j > 0);
    even = (f32 *)0x700037D0;
    odd = (f32 *)0x70003BE0;
    for (j = 0; j < 40; j++) {
        *history++ = *even++;
        *history++ = *odd++;
    }
}
