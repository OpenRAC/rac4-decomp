#include "common.h"
#include "names/levels.h"

extern void light_cone_draw_shadow(void *);
extern void bridge_part_draw_growing_beam(void *);
extern void light_beam_draw_to_point(void *);
extern void light_beam_draw_between_mobys(void *);
extern void light_beam_draw_aimed(void *);

// Per-frame update by the state byte at +0x20: state 10 runs two calls, states
// below 2 do nothing, other states run four calls plus a fifth from state 8 up.
void bridge_part_draw_beams(void *object) {
    u8 state = *(u8 *)(object + 0x20);
    if (state == 10) {
        light_cone_draw_shadow(object);
        bridge_part_draw_growing_beam(object);
        return;
    }
    if (state < 2) return;
    light_cone_draw_shadow(object);
    light_beam_draw_to_point(object);
    light_beam_draw_between_mobys(object);
    light_beam_draw_aimed(object);
    if (*(u8 *)(object + 0x20) >= 8) bridge_part_draw_growing_beam(object);
}
