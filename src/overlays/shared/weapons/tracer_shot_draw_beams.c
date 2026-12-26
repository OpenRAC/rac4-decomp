#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern void beam_draw(void *a, u128 b);
extern void beam_draw_double(void *a, u128 b);

// Calls two helpers with the object and the 128-bit value at offset 0x20 of its sub-object.
void tracer_shot_draw_beams(void *arg0) {
    u8 *sub = *(u8 **)((u8 *)arg0 + 0xAC);
    beam_draw(arg0, *(u128 *)(sub + 0x20));
    beam_draw_double(arg0, *(u128 *)(sub + 0x20));
}
