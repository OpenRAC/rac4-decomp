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
/* Computes the outline rectangle of a list from its row count, row height and header. */
void ui_list_get_rect(s32 context, f32 *x, f32 *y, f32 *width, f32 *height)
{
    f32 intermediate, header_height;
    State *list = &ui_lists[context];
    if (list->active)
        header_height = list->width * 0.48582998f;
    else
        header_height = 0.024038462f;
    intermediate = list->factor * (f32)list->frame;
    *height = intermediate;
    *height = intermediate + (f32)(list->frame + 1) * 0.0072115385f +
              (header_height + 0.024038462f) + 0.009615385f;
    *x = list->x;
    *y = list->y;
    *width = list->width + 0.0078125f;
}
