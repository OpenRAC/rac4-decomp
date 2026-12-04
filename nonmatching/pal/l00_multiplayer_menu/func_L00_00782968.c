/* cflags: -fno-opt-stack */
/* PAL SCES_532.85 near miss.
 * BYTES 13/260. The saved registers for the object and color are reversed, changing their slots and the prologue and epilogue.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00782968 nonmatching/pal/l00_multiplayer_menu/func_L00_00782968.c --diff
 */
extern s32 func_L00_007825A0(s32);
extern void func_00455288(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);
extern f32 D_L00_00220494;
extern f32 D_L00_00220498;
extern f32 D_L00_002204B4;
extern f32 D_L00_002204B8;
extern f32 D_L00_002204D0;
extern char D_L00_00221A68[];
extern char D_L00_00221A70[];

typedef struct {
    s32 f0;
    f32 f4;
} Type1;

/* Draw "(*)" or "( )" at the scaled position when the gate returns zero. */
void func_L00_00782968(Type1 *obj, s32 a1, u32 packed, s32 a3, s32 arg4, s32 marked, s32 arg6,
        s32 arg7, s32 draw_a2, s32 arg9, s32 arg10, s32 early, f32 x, f32 y) {
    f32 scale;
    char *text;

    if (func_L00_007825A0(early) != 0) {
        return;
    }
    text = marked != 0 ? D_L00_00221A68 : D_L00_00221A70;
    scale = obj->f4;
    y = y * scale;
    x = x * scale;
    func_00455288(
        (f32)(s32)(x * D_L00_002204B4),
        (f32)(s32)((y - D_L00_002204D0) * D_L00_002204B8),
        D_L00_00220494, packed, (s32)text, draw_a2, D_L00_00220498, 1, 0, 0, 0.0f, 0.0f);
}
