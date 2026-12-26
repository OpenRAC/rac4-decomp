/* cflags: -Wuninitialized */
#include "common.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"
extern void pulsing_beam_draw(void *);
extern void callback_list_append(void *, void (*)(void *), void *);
extern s32 draw_callbacks;
/* Sets the moby's update distance to 0xFF and queues its beam for drawing. */
void pulsing_beam_update(void *moby) {
    *(u8 *)((u8 *)moby + 48) = 0xFF;
    callback_list_append(&draw_callbacks, pulsing_beam_draw, moby);
}
