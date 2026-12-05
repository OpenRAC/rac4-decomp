/* cflags: -ffast-math */
/* PAL SCES_532.85 near miss.
 * SIZE 164/184. Scalar float loads replace the quadword load and register extraction. The clamp uses different float registers.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_004E57B8 nonmatching/pal/l01_dreadzone_station/func_L01_004E57B8.c --diff
 */
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern f32 func_00454208(f32, f32);
extern f32 func_00454370(f32, f32);
extern f32 func_00454328(f32, f32);

// Eases the yaw at vars+0x508 toward the heading from this object to vars+0x320.
void func_L01_004E57B8(u8 *obj) {
    u8 *vars = *(u8 **)(obj + 0xAC);
    u8 *other = *(u8 **)(vars + 0x320);
    f32 half = 1.5707964f;
    f32 dx = *(f32 *)(other + 0x10) - *(f32 *)(obj + 0x10);
    f32 dy = *(f32 *)(other + 0x14) - *(f32 *)(obj + 0x14);
    f32 angle = func_00454370(func_00454208(dx, dy), *(f32 *)(obj + 0xF8));

    angle = MIN(angle, half);
    angle = MAX(angle, -half);
    if ((*(u16 *)(obj + 0x34) & 0x8000) != 0) {
        angle = -angle;
    }
    angle = func_00454328(angle, *(f32 *)(vars + 0x508));
    angle = MIN(angle, half);
    angle = MAX(angle, -half);
    *(f32 *)(vars + 0x508) = angle;
}
