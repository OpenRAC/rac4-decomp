/* cflags: @stackargs -fno-opt-stack @divpad */
#include "common.h"
#include "stack_args.h"
#include "names/core.h"
#include "names/resident_data.h"

/* One decoded frame of parameters. */
typedef struct {
    f32 mid_period;
    f32 mid_strength;
    f32 period;
    f32 strength;
    f32 gain;
    f32 reflection_angles[12];
} Frame;

/* A reader of bits: the bytes, their number, and the places where the stream keeps its next byte and bit. */
typedef struct {
    u8 *base;
    u16 limit;
    u16 *pos;
    u8 *bit;
    s32 pad10;
} BitReader;

/* The bytes that a stream is read from: where they start, their number, and where the next bit is. */
typedef struct {
    u8 *base;
    u16 limit;
    u16 pos;
    u8 bit;
} Source;

typedef struct {
    s16 *pcm;
    s16 count;
    s16 pad6;
    Source source;
} Stream;

typedef struct {
    u8 pad0[0xC];
    f32 *work;
    u8 pad10[4];
    f32 *previous_levels;
    f32 *previous_phases;
    u8 pad1C[0x34 - 0x1C];
    f32 shift_scale;
    s16 shift_offset;
    s16 shift_start;
    u8 pad3C[0x5C - 0x3C];
    s16 is_first_half;
    u8 pad5E[0x6C - 0x5E];
    f32 previous_values[2];
} State;

typedef struct {
    u8 pad0[0x1C];
    State *state;
    u8 pad20[8];
    Stream *stream;
} Channel;

extern const s32 voice_param_bit_widths[];
extern void voice_read_bits(BitReader *, u8 *, s32);
extern void voice_decode_parameters(State *, s32 *, f32 *, Frame *);
extern void voice_build_spectral_envelope(f32 first, f32 *input, f32 *work, f32 rate, s16 offset, s16 start, s32, s32);
extern void voice_advance_synth(State *, Frame *, s16 *, s32 *, f32 *, s32 *);
extern void voice_copy_memory(void *, const void *, u32);

void voice_decode_three_frames(Channel *c0, Channel *c1, Channel *c2, f32 *a3, s32 *t0, s32 t1, s32 t2, s32 t3, f32 *b0, s32 *b1,
                   s32 b2, s32 b3, s32 b4, f32 *d0, s32 *d1, s32 d2, s32 d3, s32 d4) STACK_ARGS;

/* Decodes one frame on each of three channels: reads 17 parameters, rebuilds the spectrum and
   writes 80 samples, repeating the same bits for the second half of a frame. */
void voice_decode_three_frames(Channel *c0, Channel *c1, Channel *c2, f32 *a3, s32 *t0, s32 t1, s32 t2, s32 t3, f32 *b0, s32 *b1,
                   s32 b2, s32 b3, s32 b4, f32 *d0, s32 *d1, s32 d2, s32 d3, s32 d4) {
    s32 i;
    s32 n;
    State *s0 = c0->state;
    State *s1 = c1->state;
    State *s2 = c2->state;
    Stream *in0 = c0->stream;
    Stream *in1 = c1->stream;
    Stream *in2 = c2->stream;
    Source *from0 = &in0->source;
    Source *from1 = &in1->source;
    Source *from2 = &in2->source;
    s16 *pcm0 = in0->pcm;
    s16 *count0 = &in0->count;
    u16 *pos0 = &in0->source.pos;
    u8 *bit0 = &in0->source.bit;
    s16 *pcm1 = in1->pcm;
    s16 *count1 = &in1->count;
    u16 *pos1 = &in1->source.pos;
    u8 *bit1 = &in1->source.bit;
    s16 *pcm2 = in2->pcm;
    s16 *count2 = &in2->count;
    u16 *pos2 = &in2->source.pos;
    u8 *bit2 = &in2->source.bit;
    Frame f0, f1, f2;
    s32 words0[17], words1[17], words2[17];
    BitReader r0, r1, r2;
    u8 v0, v1, v2;
    u8 *base0 = from0->base;
    u16 limit0 = from0->limit;
    u8 *base1 = from1->base;
    u16 limit1 = from1->limit;
    u8 *base2 = from2->base;
    u16 limit2 = from2->limit;
    s32 at[1] = {0}; /* the samples written: each filter call adds 80 */
    f32 *work0 = s0->work;
    f32 *work1 = s1->work;
    f32 *work2 = s2->work;
    u16 oldpos0 = in0->source.pos;
    u16 oldpos1 = in1->source.pos;
    u16 oldpos2 = in2->source.pos;
    u8 oldbit0 = in0->source.bit;
    u8 oldbit1 = in1->source.bit;
    u8 oldbit2 = in2->source.bit;

    r0.limit = limit0;
    r0.base = base0;
    r0.pos = pos0;
    r0.bit = bit0;
    r1.limit = limit1;
    r1.base = base1;
    r1.pos = pos1;
    r1.bit = bit1;
    r2.limit = limit2;
    r2.base = base2;
    r2.pos = pos2;
    r2.bit = bit2;
    for (i = 0; i < 17; i++) {
        voice_read_bits(&r0, &v0, voice_param_bit_widths[i]);
        words0[i] = v0;
        voice_read_bits(&r1, &v1, voice_param_bit_widths[i]);
        words1[i] = v1;
        voice_read_bits(&r2, &v2, voice_param_bit_widths[i]);
        words2[i] = v2;
    }
    voice_decode_parameters(s0, words0, work0, &f0);
    voice_decode_parameters(s1, words1, work1, &f1);
    voice_decode_parameters(s2, words2, work2, &f2);
    for (n = 0; n < 80; n++) {
        pcm0[n] = (s32)(work0[n] + 0.5f);
    }
    if (s0->is_first_half == 1) {
        voice_build_spectral_envelope(f0.gain, f0.reflection_angles, s0->work, s0->shift_scale, s0->shift_offset, s0->shift_start, 0, 0);
    }
    if (s1->is_first_half == 1) {
        voice_build_spectral_envelope(f1.gain, f1.reflection_angles, s1->work, s1->shift_scale, s1->shift_offset, s1->shift_start, 0, 0);
    }
    if (s2->is_first_half == 1) {
        voice_build_spectral_envelope(f2.gain, f2.reflection_angles, s2->work, s2->shift_scale, s2->shift_offset, s2->shift_start, 0, 0);
    }
    voice_advance_synth(s0, &f0, pcm0, at, a3, t0);
    voice_advance_synth(s1, &f1, pcm1, at, b0, b1);
    voice_advance_synth(s2, &f2, pcm2, at, d0, d1);
    *count0 = 80;
    *count1 = 80;
    *count2 = 80;
    if (s0->is_first_half == 0) {
        s0->is_first_half = 1;
        voice_copy_memory(s0->previous_values, &f0.period, 8);
    } else {
        s0->is_first_half = 0;
        *pos0 = oldpos0;
        *bit0 = oldbit0;
    }
    if (s1->is_first_half == 0) {
        s1->is_first_half = 1;
        voice_copy_memory(s1->previous_values, &f1.period, 8);
    } else {
        s1->is_first_half = 0;
        *pos1 = oldpos1;
        *bit1 = oldbit1;
    }
    if (s2->is_first_half == 0) {
        s2->is_first_half = 1;
        voice_copy_memory(s2->previous_values, &f2.period, 8);
    } else {
        s2->is_first_half = 0;
        *pos2 = oldpos2;
        *bit2 = oldbit2;
    }
    voice_copy_memory(s0->previous_levels, work0 + 0x202, 0x104);
    voice_copy_memory(s0->previous_phases, work0 + 0x243, 0x104);
    voice_copy_memory(s1->previous_levels, work1 + 0x202, 0x104);
    voice_copy_memory(s1->previous_phases, work1 + 0x243, 0x104);
    voice_copy_memory(s2->previous_levels, work2 + 0x202, 0x104);
    voice_copy_memory(s2->previous_phases, work2 + 0x243, 0x104);
}
