/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q rows[4];
    vu0_q inverse[4];
} Cuboid;

typedef struct {
    u8 pad0[0x12];
    s16 f12;
    u8 pad14[0x20 - 0x14];
    s32 *f20;
    u8 pad24[0x30 - 0x24];
} Path;

typedef struct {
    u8 pad0[0x20];
    Path paths[1];
} Paths;

typedef struct {
    u8 pad0[0x54];
    s32 f54;
    u8 pad58[0x64 - 0x58];
    f32 f64;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *fAC;
} Moby;

Moby *D_00220B70 = 0;
s32 D_00220B78 = 0;
u8 D_00220B7C = 0;
extern vu0_q D_003A0C10[4];
extern vu0_q D_003A0C50[4];
vu0_q *D_00220BA8 = D_003A0C10;
vu0_q *D_00220BAC = D_003A0C50;
extern vu0_q *D_00222B10;
extern struct {
    u32 *colors;
    f32 (*uv)[2];
} D_00222B14;
extern Paths *D_00222C18;
extern Cuboid *D_00222DA0;
extern s32 D_00390250[];
extern u8 D_00390450[];
extern u8 D_003AC8C0[];

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_0044DAB0(void *, s32);

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Draws a quad at every marked place of the current path, with a larger shape for mode 1 once the value of the path has reached 1. */
void func_L01_003CD018(s32 mode) {
    vu0_q *corners;
    Path *path;
    Vars *vars;
    s32 i;
    s32 k;

    if (D_00220B70 != 0) {
        vars = D_00220B70->fAC;
        if (D_00220B7C != 0) {
            func_0044D2B8(&D_00222B10, 0xC, 1, 1);
            func_0044D538(&D_00222B10, 0x16);
            D_00222B14.colors[0] = 0x80808080;
            D_00222B14.colors[1] = 0x80808080;
            D_00222B14.colors[2] = 0x80808080;
            D_00222B14.colors[3] = 0x80808080;
            func_00453718(D_00222B14.uv, entry(D_003AC8C0, 3), 0x20);
            path = &D_00222C18->paths[vars->f54];
            if (mode != 1 || vars->f64 < 1.0f) {
                corners = D_00220BA8;
            } else {
                corners = D_00220BAC;
            }
            for (i = 0; i < D_00220B78; i++) {
                if (D_00390450[i] != 0) {
                    Cuboid *cuboid = &D_00222DA0[path->f20[D_00390250[i]]];
                    for (k = 0; k < 4; k++) {
                        D_00222B10[k] = vu0_turn_point(corners[k], cuboid->rows, cuboid->rows[3]);
                    }
                    func_0044DAB0(&D_00222B10, 1);
                }
            }
        }
    }
}
