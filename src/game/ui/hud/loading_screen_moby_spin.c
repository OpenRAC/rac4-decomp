#include "common.h"
#include "names/game.h"

typedef struct { u8 pad00[0xF8]; f32 angle; } SpinMoby;
extern SpinMoby *hud_moby_get(s32 index);
extern f32 angle_add(f32 angle, f32 delta);
extern void gui_moby_animate_and_draw(SpinMoby *object);
extern void moby_update_pose(SpinMoby *object);
extern void moby_update_bounds(SpinMoby *object);

/* Turns the moby returned by `hud_moby_get`(0) by 2*pi/256 and updates it. */
void loading_screen_moby_spin(void)
{
    SpinMoby *moby = hud_moby_get(0);
    moby->angle = angle_add(moby->angle, 0.02454369328916072845458984375f);
    gui_moby_animate_and_draw(moby);
    moby_update_pose(moby);
    moby_update_bounds(moby);
}
