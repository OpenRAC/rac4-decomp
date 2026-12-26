/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    f32 value[3];
} Layer;

typedef struct {
    u8 pad00[0x8C];
    u8 fadeRgb[2];
    u8 pad8E[0xB0 - 0x8E];
    Layer shrink[2];
    u8 padC8[0x10];
    f32 fadeIn[2];
    f32 fadeOut[2];
} Effect;

extern Effect screen_layer_settings;
/* Also defined in L00_00691168 and, weak, in L00_0068F4E8. */
Effect *D_002203B4 = &screen_layer_settings;
extern f32 screen_layer_previous_phases[2];
typedef struct { f32 value[2]; } Point;
extern Point screen_layer_tile_positions[][2];
extern Layer D_L00_00336570[];
extern Layer D_L00_00336588[];
extern s32 random_next_int(void);
extern u32 color_mix_pal(u32, u32, f32);

static inline f32 component(Layer *v, s32 index)
{
    return v->value[index];
}

static inline f32 corner(Point *p, s32 index)
{
    return p->value[index];
}

void screen_layer_move_tiles(s32 layer, f32 start[][2], f32 end[][2], u32 *colors)
{
    s32 i, j;
    f32 phase, previous, delta, blend;

    for (i = 0; i < 2; i++) {
        previous = screen_layer_previous_phases[layer];
        phase = previous + i * 1.5f;
        phase -= (s32)phase;
        previous += i * 1.5f;
        previous -= (s32)previous;
        if (fabs_asm(phase - previous) > 0.5f) {
            screen_layer_tile_positions[layer][i].value[0] = ((random_next_int() >> 16) & 0x7FFF) * (1.0f / 32768.0f);
            screen_layer_tile_positions[layer][i].value[1] = ((random_next_int() >> 16) & 0x7FFF) * (1.0f / 32768.0f);
        }
        for (j = 0; j < 2; j++) {
            start[i][j] = corner(&screen_layer_tile_positions[layer][i], j) + component(&D_L00_00336570[layer], j + 1) * 0.5f;
            end[i][j] = start[i][j] + component(&D_L00_00336588[layer], j + 1);
        }
        delta = (end[i][0] - start[i][0]) * 0.5f * D_002203B4->shrink[layer].value[0] * phase;
        start[i][0] += delta;
        end[i][0] -= delta;
        delta = (end[i][1] - start[i][1]) * 0.5f * D_002203B4->shrink[layer].value[0] * phase;
        start[i][1] += delta;
        end[i][1] -= delta;
        if (phase < D_002203B4->fadeIn[layer]) {
            blend = phase / D_002203B4->fadeIn[layer];
            if (D_002203B4->fadeRgb[layer])
                colors[i] = color_mix_pal(colors[i] & 0xFF000000, colors[i], blend);
            else
                colors[i] = color_mix_pal(colors[i] & 0xFFFFFF, colors[i], blend);
        } else if (phase > D_002203B4->fadeOut[layer]) {
            blend = (phase - D_002203B4->fadeOut[layer]) / (1.0f - D_002203B4->fadeOut[layer]);
            if (D_002203B4->fadeRgb[layer])
                colors[i] = color_mix_pal(colors[i], colors[i] & 0xFF000000, blend);
            else
                colors[i] = color_mix_pal(colors[i], colors[i] & 0xFFFFFF, blend);
        }
    }
}
