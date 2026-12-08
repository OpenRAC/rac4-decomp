/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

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

extern s32 func_00453508(s16 *);
extern void func_00490AC8(void *);

/* Follow the attached target, then advance the effect's lifetime. */
void func_L00_00612368(Effect *effect) {
    Attachment *attachment = &effect->attachment;

    if (attachment->attached == 1 && attachment->target != NULL) {
        vu0_q position;
        __asm__("vadd.xyz %0, %1, %2"
                : "=j"(position)
                : "0"(attachment->target->position), "j"(attachment->offset));
        effect->position = position;
    }
    if (effect->life != -1 && func_00453508(&effect->life)) {
        func_00490AC8(effect);
    }
}
