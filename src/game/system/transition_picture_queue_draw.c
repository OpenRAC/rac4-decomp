#include "common.h"
#include "names/game.h"

extern u8 D_221218;
extern void transition_picture_quad_draw(void);
extern void callback_list_append(void *, void (*)(void), u32);

// Registers `transition_picture_quad_draw` with the subsystem object at D_221218, passing ARG0 through.
void transition_picture_queue_draw(u32 arg0) {
    callback_list_append(&D_221218, transition_picture_quad_draw, arg0);
}
