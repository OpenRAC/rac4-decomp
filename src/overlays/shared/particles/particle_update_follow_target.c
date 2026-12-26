/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    vu0_q f0;
    vu0_q position;
} Target;

typedef struct {
    vu0_q offset;
    s32 attached;
    Target *target;
} Attachment;

typedef struct {
    u8 pad0[0xA];
    s16 life;
    u8 padC[4];
    vu0_q position;
    Attachment attachment;
} Effect;

extern s32 timer_tick_short(s16 *);
extern void particle_free(void *);

/* Follow the attached target, then advance the effect's lifetime. */
void particle_update_follow_target(Effect *effect) {
    Attachment *attachment = &effect->attachment;

    if (attachment->attached == 1 && attachment->target != NULL) {
        vu0_q position;
        __asm__("vadd.xyz %0, %1, %2"
                : "=j"(position)
                : "0"(attachment->target->position), "j"(attachment->offset));
        effect->position = position;
    }
    if (effect->life != -1 && timer_tick_short(&effect->life)) {
        particle_free(effect);
    }
}
