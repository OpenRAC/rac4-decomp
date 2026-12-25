/* Not matching yet: BYTES 22/420 (9 words differ) (tools/try_func.py func_L08_004D0E00 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf11 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q last;
    vu0_q *point;
    s32 pad14[3];
} Node;

typedef struct {
    s32 path;
    u8 pad4[0x1AC];
    struct Chain {
        Node nodes[2];
        s32 f40;
        s32 count;
        u8 pad48[0x198];
    } chains[3];
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xE0];
} Path;

extern Path *D_00222694;

extern void func_0046C978(Moby *, s32, vu0_q *);

/* Whether a and b differ in x, y or z by more than the tolerance. */
static __inline__ s32 differs(vu0_q a, vu0_q b, vu0_q tolerance) {
    s32 flags;

    a = vu0_sub_xyz(a, b);
    __asm__("vabs.xyz %0, %0" : "+j"(a));
    __asm__("vsubx.xyz $vf0, %1, %2x\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2.ni %0, $vi17" : "=r"(flags) : "j"(a), "j"(tolerance));
    flags |= flags >> 4;
    return (flags & 0xE) != 0xE;
}

typedef struct { u8 pad0[0x1B0]; Node node; } Row;
static __inline__ void remember(Row *row, vu0_q *point) { if (differs(row->node.last, *point, vu0_lit_x(0.0f))) row->node.last = *point; }


/* Refreshes the object's three chains of points: the first node follows a joint, the second stands on the path
 * a little above it, and every node remembers where it was last. */
void func_L08_004D0E00(Moby *moby) {
    Vars *vars = moby->vars;
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < vars->chains[i].count; j++) {
            if (j == 0) {
                func_0046C978(moby, i + 2, vars->chains[i].nodes[0].point);
            } else if (j == 1) {
                *vars->chains[i].nodes[1].point = D_00222694[vars->path].pos;
                *vars->chains[i].nodes[1].point = vu0_sub_z(*vars->chains[i].nodes[1].point, vu0_lit_x(1.7f));
                *vars->chains[i].nodes[1].point = vu0_add_z(*vars->chains[i].nodes[1].point, vu0_lit_x(2.8f));
            }
            remember((Row *)(i * 0x1E0 + (u8 *)vars + j * 0x20), vars->chains[i].nodes[j].point);
        }
    }
}
