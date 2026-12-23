/* cflags: -fno-opt-stack */
#include "common.h"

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
extern u8 D_00000000[];
extern u8 D_00000000_[];
extern u8 D_00000850[];
extern void func_00147708(void);
extern s32 func_001481C0(s32, f32 *, s32);
extern void func_001482D0(f32 *, s32, s32);

/* Transform count complex values in real and imag on VU0: copy them to its data memory, run
 * the program's entry for that size and copy the result back. */
void func_00147300(f32 *real, f32 *imag, s32 count)
{
    s32 entry;

    func_00147708();
    func_001481C0(0x11004000, real, count * 4);
    func_001481C0(0x11004400, imag, count * 4);
    if (count == 256) {
        entry = ((s32)D_00000000_ - (s32)D_00000000) >> 3;
    } else {
        entry = ((s32)D_00000850 - (s32)D_00000000) >> 3;
    }
    start_vu0_program(entry);
    func_001482D0(real, 0x11004000, count * 4);
    func_001482D0(imag, 0x11004400, count * 4);
}
