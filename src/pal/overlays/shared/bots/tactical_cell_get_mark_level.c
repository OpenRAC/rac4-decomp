/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 x;
    u8 y;
    u8 radius;
    u8 strength;
} Spot;

typedef struct {
    Spot spots[8];
    u32 cell;
    u8 pad24[0xC];
} Record;

extern Record tactical_cells[];

/* How strongly the spots of a grid cell light the point, 0 to 255; the index of the strongest spot goes to found.
 * Returns 0 for the end mark 0x801. */
s32 tactical_cell_get_mark_level(s32 handle, f32 *strength, vu0_q *point, s32 *found)
{
    s32 index = handle & 0xFFFF;
    f32 x, y, dx, dy;
    s32 i;

    if (index == 0x801)
        return 0;

    *strength = 0.0f;
    x = vu0_lane_x(*point);
    dx = x - 2.0f * ((f32)(tactical_cells[index].cell & 0x1FF) - 0.5f);
    y = vu0_lane_y(*point);
    dy = y - 2.0f * ((f32)(tactical_cells[index].cell >> 9) - 0.5f);
    for (i = 0; i < 2; i++) {
        f32 value = tactical_cells[index].spots[i].strength;
        f32 sx, sy, dot, square, radius;

        if (value <= *strength)
            continue;
        sx = tactical_cells[index].spots[i].x * 0.252f - 32.0f;
        sy = tactical_cells[index].spots[i].y * 0.252f - 32.0f;
        dot = sx * dx + sy * dy;
        if (dot < 0.0f)
            continue;
        square = dx * dx + dy * dy;
        if (square < dot)
            continue;
        radius = tactical_cells[index].spots[i].radius;
        if (radius * 0.0009859599f * radius < sx * sx + sy * sy - dot * dot / square)
            continue;
        *strength = value;
        if (found != NULL)
            *found = i;
    }
    return 1;
}
