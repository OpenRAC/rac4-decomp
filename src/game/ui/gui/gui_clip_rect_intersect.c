/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct { float a, b, c, d; } ClipRect;
int gui_clip_depth = 0;
extern ClipRect gui_clip_stack[];
/* Shrinks the rectangle given by the four pointers (two minimums, two maximums) to its
   intersection with the current top of the clip stack. */
void gui_clip_rect_intersect(float *left, float *top, float *right, float *bottom) {
    ClipRect *p = &gui_clip_stack[gui_clip_depth];
    *left = p->a > *left ? p->a : *left;
    *top = p->b > *top ? p->b : *top;
    *right = p->c < *right ? p->c : *right;
    *bottom = p->d < *bottom ? p->d : *bottom;
}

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
extern f32 D_00220B7C, D_00220B80;
extern Rect gui_clip_rects[];

extern void gui_clip_store_rect(f32, f32, f32, f32), gui_clip_apply(void);
extern s32 *hero_count_ptr;
extern u8 widescreen_enabled[];
/* Resets the clip stack to the full view (0 to 1 when `widescreen_enabled` and the split setting are on,
   else the view's width) and applies it. */
void gui_clip_reset(void)
{
    Manager *m = gui_manager;
    char *state;
    char *p;
    if (!m->context)
        m = gui_manager_init();
    state = (char *)m->context;
    p = viewport_get_record(viewport_layout_for_view(state ? *(s32 *)(state + 0x14) : -1));
    gui_clip_depth = 0;
    if (*hero_count_ptr && widescreen_enabled[0])
        gui_clip_store_rect(0.0f, 0.0f, 1.0f, *(f32 *)(p + 0x14));
    else
        gui_clip_store_rect(0.0f, 0.0f, *(f32 *)(p + 0x10), *(f32 *)(p + 0x14));
    gui_clip_apply();
}
