/* cflags: -ffast-math */
/* PAL SCES_532.85 near miss.
 * SIZE 80/84. Fast math produces the retail clamp but replaces the divide with reciprocal multiplication.
 * Reproduce: python3 tools/check_func.py --version pal func_L06_00401AE8 nonmatching/pal/l06_temple_of_shaar/func_L06_00401AE8.c --diff
 */
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern f32 func_L05_00641248(u8 *, s32);

// Target in 0..1 from the value func_L05_00641248 reads at moby+0x10: (v - 20) / 10.
f32 func_L06_00401AE8(u8 *moby) {
    f32 v = (func_L05_00641248(moby + 0x10, 0) - 20.0f) / 10.0f;

    return MAX(MIN(v, 1.0f), 0.0f);
}
