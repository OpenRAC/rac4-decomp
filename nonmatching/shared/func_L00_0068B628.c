/* Not matching yet: SIZE ours 876 / disc 900 (tools/try_func.py func_L00_0068B628 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z;
} Point;

typedef struct {
    u8 pad0[0x8C];
    u8 fade_alpha[0x24];
    Point speed[2];
    u8 padC8[0x10];
    f32 fade_in_end[2];
    f32 fade_out_start[2];
} Effect;

Effect *D_002202F8 = 0;
extern f32 D_002230B0[];
extern f32 D_00336500[][2][2];
extern f32 D_00336570[][3];
extern f32 D_00336588[][3];
extern s32 func_001633D0(void);
extern u32 func_00453C68(u32, u32, f32);

/* Moves the two layers of a scrolling effect: new random points when one wraps, both ends pushed by the speed and the colour faded. */
void func_L00_0068B628(s32 n, f32 (*starts)[2], f32 (*ends)[2], u32 *colors) {
    s32 i, j;

    for (i = 0; i < 2; i++) {
        f32 t = D_002230B0[n] + (f32)i * 1.5f;
        f32 last = t;
        t -= (f32)(s32)t;
        last -= (f32)(s32)last;

        if (fabsf(t - last) > 0.5f) {
            D_00336500[n][i][0] = (f32)((func_001633D0() >> 16) & 0x7FFF) * (1.0f / 32768.0f);
            D_00336500[n][i][1] = (f32)((func_001633D0() >> 16) & 0x7FFF) * (1.0f / 32768.0f);
        }
        for (j = 0; j < 2; j++) {
            f32 x = D_00336500[n][i][j];
            x += D_00336570[n][j + 1] * 0.5f;
            starts[i][j] = x;
            ends[i][j] = x + D_00336588[n][j + 1];
        }
        {
            f32 step = (ends[i][0] - starts[i][0]) * 0.5f * D_002202F8->speed[n].x * t;
            starts[i][0] += step;
            ends[i][0] -= step;
            step = (ends[i][1] - starts[i][1]) * 0.5f * D_002202F8->speed[n].x * t;
            starts[i][1] += step;
            ends[i][1] -= step;
        }
        if (t < D_002202F8->fade_in_end[n]) {
            f32 f = t / D_002202F8->fade_in_end[n];
            u32 color;
            if (D_002202F8->fade_alpha[n]) {
                color = colors[i];
                colors[i] = func_00453C68(color & 0xFF000000, color, f);
            } else {
                color = colors[i];
                colors[i] = func_00453C68(color & 0xFFFFFF, color, f);
            }
        } else if (D_002202F8->fade_out_start[n] < t) {
            f32 f = (t - D_002202F8->fade_out_start[n]) / (1.0f - D_002202F8->fade_out_start[n]);
            if (D_002202F8->fade_alpha[n]) {
                colors[i] = func_00453C68(colors[i], colors[i] & 0xFF000000, f);
            } else {
                colors[i] = func_00453C68(colors[i], colors[i] & 0xFFFFFF, f);
            }
        }
    }
}
