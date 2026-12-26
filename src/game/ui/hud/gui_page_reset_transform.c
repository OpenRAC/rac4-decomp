#include "common.h"
#include "names/game.h"

typedef struct GuiTransform {
    float offset_x, offset_y, scale_x, scale_y, f10, f14;
} GuiTransform;
/* Reset the pointed rectangle parameters. */
void gui_page_reset_transform(GuiTransform **p)
{
    GuiTransform s;
    s.offset_x = 0.0f;
    s.offset_y = 0.0f;
    s.scale_x = 1.0f;
    s.scale_y = 1.0f;
    s.f10 = 0.0f;
    s.f14 = 0.0f;
    **p = s;
}
