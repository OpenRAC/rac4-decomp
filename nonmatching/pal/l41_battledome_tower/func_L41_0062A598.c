/* cflags: -ffast-math */
/* PAL SCES_532.85 near miss.
 * SIZE 252/288. The compiler emits reciprocal multiplication instead of the retail float divide in the clamp.
 * Reproduce: python3 tools/check_func.py --version pal func_L41_0062A598 nonmatching/pal/l41_battledome_tower/func_L41_0062A598.c --diff
 */
extern s32 D_00344C38[];
extern u8 D_0036E150[];
extern u8 D_0036D600[];
extern u8 *D_0021E078;
extern void func_005482D8(s32);

/* Folds one sample into the two level meters, then clears the 16-byte record. */
void func_L41_0062A598(s32 arg0, s32 arg1) {
    u8 *rec;
    f32 *hi;
    f32 *lo;
    f32 delta;
    f32 limit;
    u8 gate;

    if (D_00344C38[arg0] == 0) {
        return;
    }
    rec = D_0036E150 + (arg0 << 4);
    if (*(s32 *)rec <= 0) {
        return;
    }
    delta = (f32)(arg1 - *(s32 *)(rec + 4)) / 1000.0f;
    hi = (f32 *)(D_0036D600 + (arg0 << 2) + 0x4F4);
    lo = (f32 *)(D_0036D600 + (arg0 << 2) + 0x4CC);
    *hi = *hi + delta;
    *lo = *hi;
    gate = D_0021E078[0x1D];
    if (gate != 0) {
        limit = (f32)gate * 30.0f;
        *hi = *hi < limit ? *hi : limit;
        *hi = *hi > 0.0f ? *hi : 0.0f;
        *lo = *lo < limit ? *lo : limit;
        *lo = *lo > 0.0f ? *lo : 0.0f;
    }
    func_005482D8(arg0);
    *(s32 *)(rec + 8) = 0;
    *(s32 *)(rec + 0xC) = 0;
    *(s32 *)rec = 0;
}
