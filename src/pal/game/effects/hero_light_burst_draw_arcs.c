/* cflags: -fno-sched-interblock */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    f32 position[4];
    u8 pad10[0x5C];
    void *owner;
    s32 done;
    u8 pad74[0xC];
} Emitter;

typedef struct {
    u8 pad0[0x30];
    Emitter emitter;
} Spark;

extern Spark hero_light_burst_arcs[];
extern void electric_arc_draw(void *owner, Spark *spark);
extern f32 rand_range(f32 first, f32 last);
extern void draw_billboard(const f32 *position, s32 texture, u32 color, s32 style, f32 size, f32 depth, f32 rotation);

// For each of the 12 entries of `hero_light_burst_arcs` whose emitter owner is the argument, calls `electric_arc_draw`(owner, entry),
// then, if the emitter's done word is 0, draws three `draw_billboard` sprites at the emitter position sized
// `rand_range`(low, high) * 5.
void hero_light_burst_draw_arcs(void *owner) {
    Spark *spark;
    Emitter *emitter;
    s32 i;

    for (i = 11; i >= 0; i--) {
        spark = &hero_light_burst_arcs[11 - i];
        emitter = &spark->emitter;
        if (emitter->owner == owner) {
            electric_arc_draw(owner, spark);
            if (emitter->done == 0) {
                draw_billboard(emitter->position, 0x31, 0x3F7F0000, 1,
                              rand_range(0.125f, 0.25f) * 5.0f, 1.25f, 0.0f);
                draw_billboard(emitter->position, 0x31, 0x5F7F7F7F, 1,
                              rand_range(0.0625f, 0.125f) * 5.0f, 1.24f, 0.0f);
                draw_billboard(emitter->position, 0xB, 0x103F0000, 1,
                              rand_range(0.15f, 0.35f) * 5.0f, 1.23f, 0.0f);
            }
        }
    }
}
