#include "common.h"
#include "names/game.h"

extern u8 D_00222A98;
extern void transition_picture_quad_draw(void);
extern void callback_list_append(void *, void (*)(void), u32);

// Registers `transition_picture_quad_draw` with the subsystem object at D_00222A98, passing ARG0 through.
void func_L01_00643820(u32 arg0) {
    callback_list_append(&D_00222A98, transition_picture_quad_draw, arg0);
}
