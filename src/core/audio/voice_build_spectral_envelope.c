/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Start the VU0 microprogram at entry: its program counter goes through VI27, with the
 * pipelines synchronized first. The compiler cannot emit any of these. */
static __inline__ void start_vu0_program(s32 entry)
{
    __asm__(
        ".set push\n\t"
        ".set noreorder\n\t"
        "ctc2.ni %0, $vi27\n\t"
        "sync.p\n\t"
        "sync\n\t"
        "sync.p\n\t"
        "vnop\n\t"
        "vcallmsr $vi27\n\t"
        "vnop\n\t"
        ".set pop\n"
        : : "r"(entry));
}

/* The VU0 program's start and its entry for this transform, by their address there. */
extern u8 voice_vu_program_origin[];
extern u8 voice_spectral_envelope_entry[];
extern f32 *D_0016F814[];
extern f32 voice_radians_to_table_index[];
extern void *voice_clear_memory(void *, s32, s32);
extern void voice_reflection_to_predictor(f32 *, f32 *);
extern void voice_predictor_to_cepstrum(f32 *, f32, f32 *);
extern void voice_copy_memory(s32, const void *, u32);
extern void voice_vu_read_data(void *, s32, u32);
extern void voice_unpack_real_spectrum(f32 *, f32 *, s32);
extern void voice_adjust_spectrum(f32 *, f32 *, f32);
extern void voice_shift_spectrum(f32 *, s16, s16, f32 *, f32);

/* Turns twelve coefficients from 0 to 1 into the 65 values of an envelope: looks each up in a table, makes a filter of
 * them, transforms its first 44 terms on VU0 in scratchpad memory and leaves both halves of the result in work. */
void voice_build_spectral_envelope(f32 *input, f32 *work, s16 offset, s16 start, f32 first, f32 rate) {
    f32 *real;
    f32 *imaginary;
    f32 *out;
    f32 *filter;
    f32 *terms;
    f32 scale;
    s32 count;
    s32 at;

    voice_clear_memory(work, 0, 0x90C);
    real = work + 0x202;
    imaginary = work + 0x243;
    scale = voice_radians_to_table_index[0];
    out = work;
    count = 12;
    do {
        at = (s32)D_0016F814[0]; /* FAKEMATCH: one variable for the table here and the program's entry below; with two lives it leaves local-alloc, which takes $v0 first for the entry. */
        *out++ = ((f32 *)at)[(u8)(s32)(*input++ * scale + 0.5f)];
    } while (--count != 0);
    out = work;
    filter = out + 0x38;
    voice_reflection_to_predictor(out, filter);
    terms = out + 0xC;
    voice_predictor_to_cepstrum(filter, first, terms);
    voice_copy_memory(0x11004000, terms, 0xB0);
    at = ((s32)voice_spectral_envelope_entry - (s32)voice_vu_program_origin) >> 3;
    start_vu0_program(at);
    voice_vu_read_data((void *)0x700037D0, 0x11004000, 0x100);
    voice_vu_read_data((void *)0x700038E0, 0x11004400, 0x100);
    voice_unpack_real_spectrum((f32 *)0x700037D0, (f32 *)0x700038E0, 0x40);
    voice_adjust_spectrum((f32 *)0x700037D0, out, first);
    voice_shift_spectrum((f32 *)0x700037D0, offset, start, out, rate);
    voice_copy_memory((s32)real, (void *)0x700037D0, 0x104);
    voice_copy_memory((s32)imaginary, (void *)0x700038E0, 0x104);
}
