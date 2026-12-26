#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 prefix[0x14];
    f32 x, y, width, factor;
    u8 gap[0xC];
    s32 frame;
    u8 gap34[0x10];
    u8 active;
    u8 tail[0x1BB];
} State;
extern State ui_lists[];
/* Computes the rectangle of one row of a list. */
void ui_list_get_row_rect(s32 context, s32 row, f32 *x, f32 *y, f32 *width, f32 *height)
{
    State *list = &ui_lists[context];
    f32 header_height;
    f32 value;

    f32 a, b, c;
    s32 frame;
    if (list->active)
        header_height = list->width * 0.48582998f;
    else
        header_height = 0.024038462f;
    frame = list->frame;
    a = list->factor * (f32)frame;
    b = (f32)(frame + 1) * 0.0072115385f;
    c = header_height + 0.024038462f;
    *width = list->width;
    *height = list->factor;
    *x = list->x;
    value = (list->y - ((a + b + c) * 0.5f)) + (header_height + 0.0072115385f);
    *y = value;
    value = value + *height * 0.5f;
    *y = value;
    *y = value + (*height + 0.0072115385f) * (f32)row;
}
