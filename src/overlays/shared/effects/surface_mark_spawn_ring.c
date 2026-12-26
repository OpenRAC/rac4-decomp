#include "common.h"
#include "names/levels.h"
extern void ring_effect_spawn(s32, s32, s32, s32, f32, f32, f32, f32, f32, f32);
/* Calls a shared routine with first and second and fixed constants: count 12, color 0x7F061827 and six
   scale factors. */
void surface_mark_spawn_ring(s32 first, s32 second) {
    ring_effect_spawn(first, second, 12, 0x7F061827, 2.0f, 1.0f, 0.7f, 1.01f, 1.1f, 0.991f);
}
