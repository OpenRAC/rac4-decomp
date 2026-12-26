/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 col[2][4];
    u8 pad8[0x18];
    u32 size;
    u8 pad24[0xC];
} Ent;

extern Ent tactical_cells[];

/* Looks for the point of one of the two marks of a table entry that lies under a line from the
   entry's middle to the given position, and keeps the strongest one found. Returns 1 for a valid
   entry, 0 for the reserved id. */
s32 tactical_cell_get_mark_level(s32 arg, f32 *best, f32 *pos, s32 *index) {
    s32 i;
    u8 *c;
    f32 x;
    f32 y;
    f32 px;
    f32 py;
    f32 dot;
    f32 len;
    f32 radius;
    f32 level;
    u16 id = arg;
    f32 ax;
    f32 ay;

    /* FAKEMATCH: no code. The disc keeps the id in $t0 and gives $a0 to the table's address: global-alloc does that only when the raw parameter
     * is still alive in $a0 behind the andi. In plain C it dies in the andi, and the id takes $a0. */
    __asm__("" : : "r"(arg));
    if (id == 0x801) {
        return 0;
    }
    *best = 0.0f;
    ax = vu0_load_f(&pos[0]);
    x = ax - ((f32)(tactical_cells[id].size & 0x1FF) - 0.5f) * 2.0f;
    ay = pos[1];
    y = ay - ((f32)(tactical_cells[id].size >> 9) - 0.5f) * 2.0f;
    for (i = 0; i < 2; i++) {
        c = tactical_cells[id].col[i];
        level = c[3];
        if (level <= *best) {
            continue;
        }
        px = (f32)c[0] * 0.252f - 32.0f;
        py = (f32)c[1] * 0.252f - 32.0f;
        dot = px * x + py * y;
        if (dot < 0.0f) {
            continue;
        }
        len = x * x + y * y;
        if (len < dot) {
            continue;
        }
        radius = (f32)c[2] * 0.00098595990f;
        if (radius * (f32)c[2] < px * px + py * py - dot * dot / len) {
            continue;
        }
        *best = level;
        if (index) {
            *index = i;
        }
    }
    return 1;
}
