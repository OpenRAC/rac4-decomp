/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    f32 lift;
    f32 ease_time;
    f32 base_height;
} Type2;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Type2 *pvars;
} Type1;

extern f32 math_ease_cosine(f32 value);

// Sets the object's position z to fAC->f8 + `math_ease_cosine`(fAC->f4) * fAC->f0.
void toggle_object_apply_height(Type1 *object)
{
    Type2 *params = object->pvars;
    f32 z = params->base_height + math_ease_cosine(params->ease_time) * params->lift;
    vu0_q zv;
    vu0_q pos;
    /* qmtc2 takes a 64-bit GPR: widen the bits of z to 64 bits. */
    __asm__("qmtc2 %1, %0" : "=j"(zv) : "r"((s64)*(s32 *)&z));
    __asm__("vaddx.z %0, $vf0, %1x" : "=j"(pos) : "j"(zv), "0"(object->position));
    object->position = pos;
}
