/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct { float a, b, c, d; } Type1;
int gui_clip_depth = 0;
extern Type1 D_00335ED0[];
/* `gui_clip_rect_intersect` and `gui_clip_reset` are src/game/ui/gui/gui_clip_rect_intersect.c's func_00501B48 and func_00501CB8 on PAL. */

/* These viewport helpers share the GP-resident view index. */
typedef struct {
    u8 prefix[0x14];
    s32 index;
} Context;
typedef struct {
    s32 first;
    Context *context;
} Manager;
typedef struct {
    f32 x, y, z, w;
} Rect;
extern Manager gui_manager[];
extern Manager *gui_manager_init(void);
extern s32 viewport_layout_for_view(s32);
extern void *viewport_get_record(s32);
extern f32 ui_screen_width, ui_screen_height;
extern Rect gui_clip_rects[];

extern void gui_clip_store_rect(f32, f32, f32, f32), gui_clip_apply(void);
extern s32 *hero_count_ptr;
extern u8 widescreen_enabled[];

void gui_clip_get_screen_bounds(s32 *x1, s32 *x2, s32 *y1, s32 *y2)
{
    Manager *manager;
    Rect *view;
    Rect *offset;
    s32 index;
    if (gui_manager[0].context)
        manager = gui_manager;
    else
        manager = gui_manager_init();
    index = -1;
    if (manager->context)
        index = manager->context->index;
    view = viewport_get_record(viewport_layout_for_view(index));
    offset = &gui_clip_rects[gui_clip_depth];
    *x1 = (s32)(offset->x * ui_screen_width + view->x * 512.0f);
    *x2 = (s32)(offset->z * ui_screen_width + view->x * 512.0f);
    *y1 = (s32)(offset->y * ui_screen_height + view->z * 448.0f);
    *y2 = (s32)(offset->w * ui_screen_height + view->z * 448.0f);
}
