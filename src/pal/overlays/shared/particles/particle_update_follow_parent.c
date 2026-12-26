#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern void particle_free(void *);

// Follows the parent particle whose pointer is at +0x20 (vars[0]): frees itself when the parent is
// gone or has bit 0x80 of byte 1 set; otherwise copies the parent's position (+0x10) and byte 8, sets
// +0xC to the parent's +0xC * vars[1] + vars[2], advances vars[3] by vars[5] (below 0 it is set
// to 0 and nothing else changes; above 1 it is set to 1), and puts (parent byte 7 * vars[4] / 256 +
// vars[3]) * 256 in the top byte of +4.
void particle_update_follow_parent(u8 *p) {
    f32 *vars;

    if (p == NULL) {
        return;
    }
    vars = (f32 *)(p + 0x20);
    if (*(u8 **)(p + 0x20) == NULL || ((*(u8 **)(p + 0x20))[1] & 0x80)) {
        particle_free(p);
        return;
    }
    *(u128 *)(p + 0x10) = *(u128 *)(*(u8 **)(p + 0x20) + 0x10);
    p[8] = (*(u8 **)(p + 0x20))[8];
    *(f32 *)(p + 0xC) = *(f32 *)(*(u8 **)(p + 0x20) + 0xC) * vars[1] + vars[2];
    vars[3] += vars[5];
    if (vars[3] < 0.0f) {
        vars[3] = 0.0f;
        return;
    }
    if (vars[3] > 1.0f) {
        vars[3] = 1.0f;
    }
    *(u32 *)(p + 4) = (*(u32 *)(p + 4) & 0xFFFFFF)
                    | ((s32)(((*(u8 **)(p + 0x20))[7] * (vars[4] * 0.00390625f) + vars[3]) * 256.0f) << 24);
}
