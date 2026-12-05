/* PAL SCES_532.85 near miss.
 * SIZE 344/348. The absolute value is scheduled in the call delay slot. The entry also uses a branch-likely with the register restore in its delay slot.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_004E6BF0 nonmatching/pal/l01_dreadzone_station/func_L01_004E6BF0.c --diff
 */
extern s32 D_0021DE40;
extern f32 func_L01_004E6DB8(u8 *);
extern u32 func_00454480(u32 from, u32 to, f32 blend);
extern f32 func_00454328(f32 angle, f32 step);
extern f32 func_00475FB0(f32 first, f32 last, f32 fraction);
extern void func_004767E0(s32 a, s32 b, s32 c, f32 d, f32 e, f32 f, f32 g);

// Pulses object+0x60 between a kind color pair, then eases yaw when kind is not 1.
void func_L01_004E6BF0(u8 *obj) {
    u8 *vars;
    u8 kind;
    u32 from;
    u32 to;
    f32 turned;
    f32 ratio;
    f32 step;

    if (*(u8 *)(obj + 0x31) == 0) {
        return;
    }
    vars = *(u8 **)(obj + 0xAC);
    func_L01_004E6DB8(obj);
    kind = *(u8 *)(obj + 0x20);
    if (kind == 3) {
        from = 0xFF00FF00;
        to = 0x4F004F00;
    } else if (kind == 2) {
        from = 0xFF7FFF7F;
        to = 0x4F4F4F4F;
    } else {
        from = 0x4F0000FF;
        to = 0x1F00004F;
    }
    *(u32 *)(obj + 0x60) = func_00454480(from, to, __builtin_fabsf(1.0f - (f32)(D_0021DE40 % 50) / 25.0f));
    if (*(u8 *)(obj + 0x20) == 1) {
        return;
    }
    turned = func_00454328(*(f32 *)(obj + 0xF8), 50.265484f);
    ratio = func_L01_004E6DB8(obj);
    ratio = func_00475FB0(0.0f, 1440.0f, ratio);
    step = 0.010053097f;
    func_004767E0((s32)(obj + 0xF8), (s32)(vars + 0xF0), -1, turned, step, step,
                  ratio * 0.017453292f * 0.020000001f);
}
