/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x3C];
    void (*change)(u8 *, s32, s32, s32, s32);
} Vt;

/* Stores the target point with the given w, the kind and clears its timer; enters state 0x64 unless already in 0x64 to 0x67. */
void hero_begin_teleport(u8 *hero, vu0_q *point, s32 kind, f32 w) {
    vu0_q *target = (vu0_q *)(hero + 0x1C10);

    *target = *point;
    *(s32 *)(hero + 0x1C30) = kind;
    *target = vu0_set_w(*target, vu0_w_float(w));
    *(s32 *)(hero + 0x1C34) = 0;
    if ((u32)(*(s32 *)(hero + 0x25CC) - 0x64) >= 4) {
        (*(Vt **)(hero + 0x14))->change(hero, 0x64, 2, 0, 1);
    }
}
