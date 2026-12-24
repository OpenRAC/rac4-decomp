/* Not matching yet: SIZE ours 552 / disc 568 (tools/try_func.py func_L41_003E27B8 --diff). Not part of the build. */
/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00565D30;
extern f32 D_L39_0024B550;
extern f32 D_L39_0024B554;
extern s32 func_0047BDC0(V4_00565D30 *, V4_00565D30 *, f32);
extern void func_0041B500(V4_00565D30 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void func_L41_003E27B8(V4_00565D30 *pos, f32 size, s32 b, s32 color) {
    V4_00565D30 v90;
    V4_00565D30 vA0;

    v90 = *pos;
    v90.w = 0.5f;
    if (func_0047BDC0(&v90, &vA0, 96.0f) > 0) {
        if (vA0.x < D_L39_0024B550 * D_L39_0024B550) {
            func_0041B500(pos, 0, 5, 0, 5, 5, 0, 0, size * 0.4f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x10000, 0, color, color, color, color, color, color, color, color, color, 0);
        } else if (vA0.x < D_L39_0024B554 * D_L39_0024B554) {
            func_0041B500(pos, 0, 2, 0, 0, 3, 0, 0, size * 0.4f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x10000, 0, color, color, color, color, color, color, color, color, color, 0);
        } else {
            func_0041B500(pos, 0, 0, 0, 0, 2, 0, 0, size * 0.4f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x10000, 0, color, color, color, color, color, color, color, color, color, 0);
        }
    }
}
