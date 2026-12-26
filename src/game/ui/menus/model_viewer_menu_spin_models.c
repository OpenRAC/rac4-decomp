#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern f32 angle_add(f32, f32);
extern void gui_moby_animate_and_draw(void *);
extern void moby_update_pose(u8 *arg0);
extern void moby_update_bounds(void *object);
extern s32 gui_context_current(void);

typedef struct {
    u8 pad0[0x160];
    f32 spin_speed;
    u8 pad164[4];
} ModelViewerMenuPage;

typedef struct {
    u8 pad0[8];
    u8 *moby;
    u8 padC[0x18];
} ModelViewerEntry;

extern ModelViewerMenuPage model_viewer_menus_short[];
extern ModelViewerEntry model_viewer_entries_short[];

// For each of the six records of `model_viewer_entries_short` with a non-null object, scales its +0xF8 float by the current `model_viewer_menus_short` entry's +0x160 float and runs three per-object calls.
void model_viewer_menu_spin_models(void) {
    ModelViewerMenuPage *cur;
    u8 *obj;
    s32 i;

    cur = &model_viewer_menus_short[gui_context_current()];
    for (i = 0; i < 6; i++) {
        obj = model_viewer_entries_short[i].moby;
        if (obj != 0) {
            *(f32 *)(obj + 0xF8) = angle_add(*(f32 *)(obj + 0xF8), cur->spin_speed);
            gui_moby_animate_and_draw(obj);
            moby_update_pose(obj);
            moby_update_bounds(obj);
        }
    }
}
