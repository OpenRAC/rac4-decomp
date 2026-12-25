/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct { float a, b, c, d; } Type1;
int gui_clip_depth = 0;
extern Type1 D_00335ED0[];
/* func_00502BB8 and func_00502D28 are src/game/ui/gui/00501B48.c's func_00501B48 and func_00501CB8 on PAL. */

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
extern Manager *func_00502150(void);
extern s32 func_004490A8(s32);
extern void *func_00449060(s32);
extern f32 ui_screen_width, ui_screen_height;
extern Rect D_00335EE0[];

extern void func_00502C10(f32, f32, f32, f32), gui_clip_apply(void);
extern s32 *hero_count_ptr;
extern u8 D_00171E6B[];

void func_00502E90(s32 *x1, s32 *x2, s32 *y1, s32 *y2)
{
    Manager *manager;
    Rect *view;
    Rect *offset;
    s32 index;
    if (gui_manager[0].context)
        manager = gui_manager;
    else
        manager = func_00502150();
    index = -1;
    if (manager->context)
        index = manager->context->index;
    view = func_00449060(func_004490A8(index));
    offset = &D_00335EE0[gui_clip_depth];
    *x1 = (s32)(offset->x * ui_screen_width + view->x * 512.0f);
    *x2 = (s32)(offset->z * ui_screen_width + view->x * 512.0f);
    *y1 = (s32)(offset->y * ui_screen_height + view->z * 448.0f);
    *y2 = (s32)(offset->w * ui_screen_height + view->z * 448.0f);
}
