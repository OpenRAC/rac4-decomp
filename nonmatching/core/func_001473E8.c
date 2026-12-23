/* Not matching yet: BYTES 0/484, kept out of src/ by the build rules (hardcoded_addresses 4) (tools/try_func.py func_001473E8 --diff). Not part of the build. */
/* cflags: -fno-opt-stack */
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
 * at 0), the entry for the other size and the real spectrum pass. */
extern u8 D_00000000[];
extern u8 D_00000000_b[];
extern u8 D_00000850[];
extern u8 D_00000DD8[];
extern f32 D_0019EE20[];
extern f32 D_0019F220[];
extern s32 func_001481C0(s32, f32 *, s32);
extern void func_001482D0(f32 *, s32, s32);

/* Transform n packed pairs in re and im on VU0: run the complex transform, then the real
 * spectrum pass with its own coefficients, copy the result back, put the default coefficients
 * back and set the first, middle and last bins. */
void func_001473E8(f32 *re, f32 *im, s32 n)
{
    s32 entry;
    f32 dcReal, dcImag, midReal, midImag;

    if (n == 256) {
        entry = ((s32)D_00000000_b - (s32)D_00000000) >> 3;
    } else {
        entry = ((s32)D_00000850 - (s32)D_00000000) >> 3;
    }
    func_001481C0(0x11004000, re, n * 4);
    func_001481C0(0x11004400, im, n * 4);
    start_vu0_program(entry);
    entry = ((s32)D_00000DD8 - (s32)D_00000000) >> 3;
    dcReal = ((f32 *)0x11004000)[0];
    midReal = ((f32 *)0x11004000)[n >> 1];
    dcImag = ((f32 *)0x11004400)[0];
    midImag = ((f32 *)0x11004400)[n >> 1];
    func_001481C0(0x11004800, D_0019EE20, n * 4);
    start_vu0_program(entry);
    func_001482D0(re, 0x11004000, n * 4);
    func_001482D0(im, 0x11004400, n * 4);
    func_001481C0(0x11004800, D_0019F220, 0x400);
    re[0] = dcReal + dcImag;
    re[n] = dcReal - dcImag;
    im[0] = 0;
    im[n] = 0;
    re[n >> 1] = midReal;
    im[n >> 1] = -midImag;
}
