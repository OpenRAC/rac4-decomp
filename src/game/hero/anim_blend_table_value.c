#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x648];
    s32 flags;
    u8 pad64C[0xC];
    f32 frame;
    f32 step;
} Obj;

/* Blends the table entries of the current and previous animation frame by the last step. */
f32 anim_blend_table_value(Obj *obj, f32 *table, s32 length) {
    f32 frame = obj->frame;
    f32 frac = frame - cvtsw_asm(cvtws_asm(frame));
    s32 key = (s32)frame;
    s32 last = length - 1;
    s32 prev = (key + last) % length;
    if (obj->flags & 2) {
        prev = last;
    }
    return frac * table[key] + (obj->step - frac) * table[prev];
}
