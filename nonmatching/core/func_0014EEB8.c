/* Not matching yet: BYTES 0/508, kept out of src/ by the build rules (hardcoded_addresses 5) (tools/try_func.py func_0014EEB8 --diff). Not part of the build. */
/* cflags: -fno-opt-stack -G0 */
/* The EE loads the VU0 microprogram counter in VI27, synchronizes the two
 * pipelines and launches the microprogram. PAL 0018BD64 through 0018BD7C.
 * No clobber list: an asm that is only ASM_OPERANDS makes cse flush its whole
 * table (gcc 2.95 cse_insn), so values such as n * 4 are computed again after
 * each launch, as PAL 001842A0 does. */
static __inline__ void runVoiceMicroprogram(s32 entry)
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
extern const f32 D_001A0008;
extern const f32 *D_0016F814;
extern const u8 D_00000000[];
extern const u8 D_7B0[];
extern void *func_001480F8(void *, s32, s32);
extern void func_0014F0B8(f32 *, f32 *);
extern void func_0014F150(const f32 *, f32, f32 *);
extern void *func_001481C0(void *, const void *, s32);
extern void func_001482D0(void *, const void *, s32);
extern void func_00147098(f32 *, f32 *, s32);
extern void func_00147E48(f32 *, f32 *, f32);
extern void func_0014F278(f32 *, s16, s16, f32 *, f32);

/* func_0014EEB8: Reconstruct 65 levels and phases in work from gain and the angles in
 * src. Remap frequencies using scale and offset from start onward. reserved0 and reserved1 are
 * unused. */
void func_0014EEB8(f32 gain, f32 *src, f32 *work, f32 scale, s16 offset, s16 start,
                   s32 reserved0, s32 reserved1)
{
    f32 *levels;
    f32 *phases;
    f32 *reflection;
    f32 *coeff;
    f32 *real = (f32 *)0x700037D0;
    f32 *imag = (f32 *)0x700038E0;
    s32 remaining;

    func_001480F8(work, 0, 0x90C);
    /* The level and phase arrays follow the synthesis workspace. */
    levels = work + 514;
    phases = work + 579;
    reflection = work;
    remaining = 12;
    do {
        u8 index = (u8)(*src++ * D_001A0008 + 0.5f);
        *reflection++ = D_0016F814[index];
    } while (--remaining);
    reflection = work;
    coeff = reflection + 56;
    func_0014F0B8(reflection, coeff);
    work = reflection + 12;
    func_0014F150(coeff, gain, work);
    func_001481C0((void *)0x11004000, work, 44 * sizeof(f32));
    runVoiceMicroprogram(((s32)D_7B0 - (s32)D_00000000) >> 3);
    func_001482D0(real, (void *)0x11004000, 256);
    func_001482D0(imag, (void *)0x11004400, 256);
    func_00147098(real, imag, 64);
    func_00147E48(real, reflection, gain);
    func_0014F278(real, offset, start, reflection, scale);
    func_001481C0(levels, real, 65 * sizeof(f32));
    func_001481C0(phases, imag, 65 * sizeof(f32));
}
