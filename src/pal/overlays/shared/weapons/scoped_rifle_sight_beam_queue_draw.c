#include "common.h"
#include "pal/l01_callback_head.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
extern void scoped_rifle_sight_beam_draw(void);
extern void callback_list_append_pal(void *, void (*)(), s32);
void scoped_rifle_sight_beam_queue_draw(s32 arg0) {
    callback_list_append_pal(&draw_callbacks, scoped_rifle_sight_beam_draw, arg0);
}
