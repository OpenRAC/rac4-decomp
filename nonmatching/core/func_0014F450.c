/* Not matching yet: BYTES 0/1200, kept out of src/ by the build rules (hardcoded_addresses 6) (tools/try_func.py func_0014F450 --diff). Not part of the build. */
/* cflags: -fno-opt-stack -G0 */
typedef struct {
    f32 angle;
    f32 previous;
    f32 frequency;
} SynthPhase;
typedef struct {
    SynthPhase *phase;
    void *allocation;
    f32 *base;
    f32 *work;
    f32 *window;
    f32 *previousLevel;
    f32 *previousPhase;
    f32 *phases;
    f32 *levels;
    s32 pad24;
    f32 gain;
    f32 pitchScale;
    f32 pitchBias;
    f32 stretch;
    s16 offset;
    s16 start;
    f32 rate;
    f32 voicing;
    f32 volume;
    f32 duration;
    f32 position;
    s32 pad50;
    s32 counter;
    s32 pad58;
    s16 first;
    s16 pad5E;
    s16 limit;
    s16 pad62;
    s32 active;
    s32 voice;
    f32 lastPeriod;
    f32 lastStrength;
} VoiceSynth;
extern const f32 D_001A0008;
extern void *func_001480F8(void *, s32, s32);
extern s32 D_0016F750;
extern f32 *D_0016F81C;
extern f32 *D_0016F818;
extern void func_00147A60(f32 *, f32 *, s32);
extern void func_00147030(f32 *, f32 *, s32);

/* func_0014F450: Combine the three synths at their respective steps and harmonic counts.
 * Invert the spectrum and crossfade 80 samples into output using length to set the ramp. */
void func_0014F450(f32 stepA, s32 countA, f32 stepB, s32 countB, f32 stepC, s32 countC,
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
    func_001480F8(real, 0, 257 * sizeof(f32));
    func_001480F8(imag, 0, 257 * sizeof(f32));
    for (i = 0; i < countA; i++) {
        bin = (s32)(frequencyBin + 0.5f);
        amplitude = levelA[i] * volumeA;
        angle = (s32)(phaseA[i] * D_001A0008 + 0.5f);
        angle &= 255;

        real[bin] = amplitude * D_0016F81C[angle];
        imag[bin] = amplitude * D_0016F818[angle];
        frequencyBin += stepA;
    }
    frequencyBin = stepB;
    for (i = 0; i < countB; i++) {
        bin = (s32)(frequencyBin + 0.5f);
        amplitude = levelB[i] * volumeB;
        angle = (s32)(phaseB[i] * D_001A0008 + 0.5f);
        angle &= 255;

        real[bin] += amplitude * D_0016F81C[angle];
        imag[bin] += amplitude * D_0016F818[angle];
        frequencyBin += stepB;
    }
    frequencyBin = stepC;
    for (i = 0; i < countC; i++) {
        bin = (s32)(frequencyBin + 0.5f);
        amplitude = levelC[i] * volumeC;
        angle = (s32)(phaseC[i] * D_001A0008 + 0.5f);
        angle &= 255;

        real[bin] += amplitude * D_0016F81C[angle];
        imag[bin] += amplitude * D_0016F818[angle];
        frequencyBin += stepC;
    }
    if (D_0016F750 > 0) {
        func_00147A60(real, imag, 512);
    } else {
        func_00147030(real, imag, 512);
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
