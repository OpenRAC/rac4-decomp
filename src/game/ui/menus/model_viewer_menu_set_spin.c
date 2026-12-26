#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct ModelMoby {
    u8 pad[0xF8];
    s32 unkF8;
} ModelMoby;
typedef struct ModelViewerPage {
    u8 pad[0x15D];
    u8 unk15D;
    u8 pad15E[2];
    f32 spin_speed;
    u8 tail[4];
} ModelViewerPage;
typedef struct Slot {
    u8 pad[8];
    ModelMoby *obj;
    u8 tail[0x18];
} Slot;
extern ModelViewerPage model_viewer_menus[];
extern Slot model_viewer_entries[];
extern s32 gui_context_current(void);
extern void gui_moby_animate_and_draw(ModelMoby *);
extern void moby_update_pose(ModelMoby *);
extern void moby_update_bounds(ModelMoby *);
/* Changes the model spin speed: 1 and 2 step it up or down within a limit, 3 stops it, 4 also
   marks a flag and resets the angle of all six models. */
void model_viewer_menu_set_spin(s32 action)
{
    ModelViewerPage *page = &model_viewer_menus[gui_context_current()];
    f32 max_speed = 0.09817477f;
    f32 step = 0.024543693f;
    ModelMoby *moby;
    s32 i;
    switch (action) {
    case 1:
        page->spin_speed += step;
        if (max_speed < page->spin_speed)
            page->spin_speed = max_speed;
        break;
    case 2:
        page->spin_speed -= step;
        if (page->spin_speed < -max_speed)
            page->spin_speed = -max_speed;
        break;
    case 3:
        page->spin_speed = 0.0f;
        break;
    case 4:
        page->unk15D = 1;
        page->spin_speed = 0.0f;
        for (i = 0; i < 6; i++) {
            moby = model_viewer_entries[i].obj;
            if (moby != 0) {
                moby->unkF8 = 0;
                gui_moby_animate_and_draw(moby);
                moby_update_pose(moby);
                moby_update_bounds(moby);
            }
        }
        break;
    }
}
