#include "common.h"
#include "names/level_01.h"

typedef struct PalDrawParameters PalDrawParameters;

typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 pad09[3];
    u32 f0C;
    u8 pad10[0x30];
} PalDrawRecord;

typedef struct {
    u8 pad00[0x34];
    const PalDrawParameters *f34[4];
    u8 pad44[0x1C];
    PalDrawRecord f60[4][2];
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *fAC;
} Moby;

extern void func_004512D0(s32, s32 *, s32, s32, s32);
extern s32 draw_camera;
extern PalDrawParameters D_003A6790;
extern PalDrawParameters D_003A67F0;

u32 D_002215F0[2] = { 0x80805040, 0x40007EFF };
u32 D_002215F8[2] = { 0x40803020, 0x20000080 };

/* Initialize a pair of render records and apply their per-record settings. */
static inline void init_draw_pair(PalDrawRecord *records, const u32 *first, const u32 *second,
                                 const PalDrawParameters *parameters)
{
    s32 i;

    func_004512D0((s32)&draw_camera, (s32 *)records, 2, (s32)parameters, 1);
    for (i = 0; i < 2; i++) {
        records[i].f08 = 0;
        records[i].f0C = 0;
        records[i].f00 = first[i];
        records[i].f04 = second[i];
    }
}

/* Sets up the four record pairs of the moby's data, alternating between two presets. */
void func_L01_0044BC50(Moby *moby)
{
    Vars *vars = moby->fAC;
    s32 i;

    for (i = 0; i < 4; i++) {
        vars->f34[i] = (i & 1) ? &D_003A6790 : &D_003A67F0;
        init_draw_pair(vars->f60[i], D_002215F0, D_002215F8, vars->f34[i]);
    }
}
