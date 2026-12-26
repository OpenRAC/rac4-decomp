#include "common.h"
#include "pal/l01_callback_head.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
extern struct PalObjectCallbackNode *draw_callbacks;

typedef struct {
    char pad0[0x4];
    u8 *glow_points;
    f32 *point_scales;
    s32 point_count;
    char pad10[0x10];
    s32 f20;
} ScrollGlowVars;

typedef struct {
    char pad0[0x31];
    u8 is_drawn;
    char pad32[0x2];
    u16 f34;
    char pad36[0x76];
    ScrollGlowVars *pvars;
} MobyView;

extern void *particle_type_59_spawn(void *pos, s32 a1, s32 color, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3,
                               s32 s0, s32 s1, f32 f12, f32 f13, f32 f14);
extern void callback_list_append(struct PalObjectCallbackNode **a, void (*b)(void *), void *c);
extern void moby_scroll_glow_draw(void *);

/* If f34 and f31 are set, calls `particle_type_59_spawn` per fAC entry, then registers `moby_scroll_glow_draw`. */
void moby_scroll_glow_queue(MobyView *a0)
{
    ScrollGlowVars *p = a0->pvars;
    s32 i;

    if (a0->f34 != 0 && a0->is_drawn != 0) {
        for (i = 0; i < p->point_count; i++) {
            particle_type_59_spawn(p->glow_points + i * 16, (s32)a0, p->f20, -1, 0, 2, 0, -1, 0, 0,
                              p->point_scales[i] * 210000.0f, 0.2f, 1.0f);
        }
        callback_list_append(&draw_callbacks, moby_scroll_glow_draw, a0);
    }
}
