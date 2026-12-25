#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Context {
    u8 prefix[0x14];
    s32 index;
} Context;
typedef struct Manager {
    s32 first;
    Context *context;
} Manager;
typedef struct Rect {
    f32 x, y, z, w;
} Rect;

extern Manager gui_manager[];
extern void *func_005010E0(void);
extern s32 func_004490A8(s32);
extern void *func_00448A20(s32);
extern void gs_add_scissor(s32, s32, s32, s32);
extern f32 ui_screen_width, ui_screen_height, D_00220AEC, D_00220AF0;
extern Rect D_00335EE0[];
/* Keep the retail gp-relative load. The strong definition is in src/pal/game/ui/gui/00502BB8.c. */
s32 gui_clip_depth __attribute__((weak)) = 0;

/* Scales the current clip rectangle to screen units for the current view and sets it as the GS
   scissor. */
void gui_clip_apply(void)
{
    Manager *m = gui_manager;
    Context *state;
    f32 *v;
    Rect *t;

    if (!m->context)
        m = func_005010E0();
    state = m->context;
    v = func_00448A20(func_004490A8(state ? state->index : -1));
    t = &D_00335EE0[gui_clip_depth];
    gs_add_scissor((s32)(t->x * ui_screen_width + v[0] * D_00220AEC),
                  (s32)(t->z * ui_screen_width + v[0] * D_00220AEC),
                  (s32)(t->y * ui_screen_height + v[2] * D_00220AF0),
                  (s32)(t->w * ui_screen_height + v[2] * D_00220AF0));
}
