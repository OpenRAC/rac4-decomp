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

/* Labels in the VU0 program, by their address there: its start, the 256 point entry (also
 * at 0) and the entry for the other size. */
extern u8 voice_vu_program_origin[];
extern u8 voice_vu_program_origin_view[];
extern u8 voice_vu_fft_entry[];
extern void voice_vu_wait_dma(void);
extern s32 voice_copy_memory(s32, f32 *, s32);
extern void voice_vu_read_data(f32 *, s32, s32);

/* Transform count complex values in real and imag on VU0: copy them to its data memory, run
 * the program's entry for that size and copy the result back. */
void voice_vu_complex_fft(f32 *real, f32 *imag, s32 count)
{
    s32 entry;

    voice_vu_wait_dma();
    voice_copy_memory(0x11004000, real, count * 4);
    voice_copy_memory(0x11004400, imag, count * 4);
    if (count == 256) {
        entry = ((s32)voice_vu_program_origin_view - (s32)voice_vu_program_origin) >> 3;
    } else {
        entry = ((s32)voice_vu_fft_entry - (s32)voice_vu_program_origin) >> 3;
    }
    start_vu0_program(entry);
    voice_vu_read_data(real, 0x11004000, count * 4);
    voice_vu_read_data(imag, 0x11004400, count * 4);
}
