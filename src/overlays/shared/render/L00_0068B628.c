/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    f32 x, y, z;
} Point;

typedef struct {
    f32 x, y;
} Vec2;

/* Three numbers of one layer. */
typedef struct {
    f32 v[3];
} Row;

typedef struct {
    u8 pad0[0x8C];
    u8 fade_alpha[0x24];
    Point speed[2];
    u8 padC8[0x10];
    f32 fade_in_end[2];
    f32 fade_out_start[2];
} Effect;

extern Effect D_004CD450;
/* The settings in use. */
Effect *D_002202F8 = &D_004CD450;
extern f32 D_002230B0[2];
extern Vec2 D_00336500[][2];
extern Row D_00336570[];
extern Row D_00336588[];
extern s32 func_001633D0(void);
extern u32 color_mix(u32, u32, f32);

/* Reads one of three numbers. */
static __inline__ f32 get(const Row *row, s32 j) {
    return row->v[j];
}

/* Reads one coordinate of a point. */
static __inline__ f32 lane(const Vec2 *v, s32 j) {
    return (&v->x)[j];
}

/* Moves the two layers of a scrolling effect: new random points when one wraps, both ends pushed by the speed and the colour faded. */
void func_L00_0068B628(s32 n, f32 (*starts)[2], f32 (*ends)[2], u32 *colors) {
    s32 i, j;

    for (i = 0; i < 2; i++) {
        f32 t, last;

        last = D_002230B0[n] + (f32)i * 1.5f;
        last -= (s32)last;
        t = D_002230B0[n] + (f32)i * 1.5f;
        t -= (s32)t;

        if (fabs_asm(t - last) > 0.5f) {
            D_00336500[n][i].x = (f32)((func_001633D0() >> 16) & 0x7FFF) * (1.0f / 32768.0f);
            D_00336500[n][i].y = (f32)((func_001633D0() >> 16) & 0x7FFF) * (1.0f / 32768.0f);
        }
        for (j = 0; j < 2; j++) {
            f32 x = lane(&D_00336500[n][i], j);
            x += get(&D_00336570[n], j + 1) * 0.5f;
            starts[i][j] = x;
            ends[i][j] = x + get(&D_00336588[n], j + 1);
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
            if (D_002202F8->fade_alpha[n]) {
                colors[i] = color_mix(colors[i] & 0xFF000000, colors[i], f);
            } else {
                colors[i] = color_mix(colors[i] & 0xFFFFFF, colors[i], f);
            }
        } else if (D_002202F8->fade_out_start[n] < t) {
            f32 f = (t - D_002202F8->fade_out_start[n]) / (1.0f - D_002202F8->fade_out_start[n]);
            if (D_002202F8->fade_alpha[n]) {
                colors[i] = color_mix(colors[i], colors[i] & 0xFF000000, f);
            } else {
                colors[i] = color_mix(colors[i], colors[i] & 0xFFFFFF, f);
            }
        }
    }
}
