#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 draw_callbacks;
extern void scoped_rifle_sight_beam_draw(void);
extern void callback_list_append(void *, void (*)(void), u32);

// Registers `scoped_rifle_sight_beam_draw` with the subsystem object at `draw_callbacks`, passing ARG0 through.
void scoped_rifle_sight_beam_queue_draw(u32 arg0) {
    callback_list_append(&draw_callbacks, scoped_rifle_sight_beam_draw, arg0);
}
