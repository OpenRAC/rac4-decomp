#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u32 f0[16];
    f32 f40;
    void *f44;
    void *f48;
    void *f4C;
    s16 f50;
    f32 f54;
    s16 f58;
    s16 f5A;
    s16 f5C;
    s16 f5E;
} TrailStyle;

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    TrailStyle f8[4];
} WrenchTrails;

extern u8 D_L01_003A6D30[];
extern u8 D_L01_003A74E0[];
extern u8 D_L01_003A7D10[];
extern u8 D_L01_003A8540[];
void *D_L01_00221888 = D_L01_003A6D30;
void *D_L01_0022188C = D_L01_003A74E0;
void *D_L01_00221890 = D_L01_003A7D10;
void *D_L01_00221894 = D_L01_003A8540;
s32 wrench_trail_alpha = 0x80;
extern WrenchTrails wrench_trails;
extern u8 D_L01_003A7110[];
extern u8 D_L01_003A72F0[];
extern u8 D_L01_003A7900[];
extern u8 D_L01_003A7B00[];
extern u8 D_L01_003A8130[];
extern u8 D_L01_003A8330[];
extern u8 D_L01_003A8810[];
extern u8 D_L01_003A89D0[];

/* Fills the header and four records of `wrench_trails` with grey colour words built from `wrench_trail_alpha`, floats, pointers and s16 parameters. */
void wrench_trails_init(void)
{
    WrenchTrails *p = &wrench_trails;
    u32 half = wrench_trail_alpha << 23 | 0x808080;
    u32 full = wrench_trail_alpha << 24 | 0x808080;

    p->f0 = 0x1D;
    p->f2 = 0;
    p->f4 = 0xD;
    p->f6 = 0xE;

    p->f8[0].f0[0] = half;
    p->f8[0].f0[1] = half;
    p->f8[0].f0[2] = 0;
    p->f8[0].f0[3] = 0;
    p->f8[0].f0[4] = full;
    p->f8[0].f0[5] = full;
    p->f8[0].f0[6] = half;
    p->f8[0].f0[7] = half;
    p->f8[0].f0[8] = half;
    p->f8[0].f0[9] = full;
    p->f8[0].f0[10] = half;
    p->f8[0].f0[11] = full;
    p->f8[0].f0[12] = 0;
    p->f8[0].f0[13] = half;
    p->f8[0].f0[14] = 0;
    p->f8[0].f0[15] = half;
    p->f8[0].f40 = 2.3076923f;
    p->f8[0].f44 = D_L01_00221888;
    p->f8[0].f48 = D_L01_003A7110;
    p->f8[0].f4C = D_L01_003A72F0;
    p->f8[0].f50 = 0x1E;
    p->f8[0].f54 = 0.033333335f;
    p->f8[0].f58 = 0x15;
    p->f8[0].f5A = 8;
    p->f8[0].f5C = 0x1F;
    p->f8[0].f5E = 5;

    p->f8[1].f0[0] = half;
    p->f8[1].f0[1] = half;
    p->f8[1].f0[2] = 0;
    p->f8[1].f0[3] = 0;
    p->f8[1].f0[4] = full;
    p->f8[1].f0[5] = full;
    p->f8[1].f0[6] = half;
    p->f8[1].f0[7] = half;
    p->f8[1].f0[8] = half;
    p->f8[1].f0[9] = half;
    p->f8[1].f0[10] = 0;
    p->f8[1].f0[11] = 0;
    p->f8[1].f0[12] = full;
    p->f8[1].f0[13] = full;
    p->f8[1].f0[14] = half;
    p->f8[1].f0[15] = half;
    p->f8[1].f40 = 2.6666667f;
    p->f8[1].f44 = D_L01_0022188C;
    p->f8[1].f48 = D_L01_003A7900;
    p->f8[1].f4C = D_L01_003A7B00;
    p->f8[1].f50 = 0x20;
    p->f8[1].f54 = 0.03125f;
    p->f8[1].f58 = 5;
    p->f8[1].f5A = 4;
    p->f8[1].f5C = 0;
    p->f8[1].f5E = 0x1F;

    p->f8[2].f0[0] = 0;
    p->f8[2].f0[1] = half;
    p->f8[2].f0[2] = 0;
    p->f8[2].f0[3] = half;
    p->f8[2].f0[4] = half;
    p->f8[2].f0[5] = full;
    p->f8[2].f0[6] = half;
    p->f8[2].f0[7] = full;
    p->f8[2].f0[8] = half;
    p->f8[2].f0[9] = 0;
    p->f8[2].f0[10] = half;
    p->f8[2].f0[11] = 0;
    p->f8[2].f0[12] = full;
    p->f8[2].f0[13] = half;
    p->f8[2].f0[14] = full;
    p->f8[2].f0[15] = half;
    p->f8[2].f40 = 4.0f;
    p->f8[2].f44 = D_L01_00221890;
    p->f8[2].f48 = D_L01_003A8130;
    p->f8[2].f4C = D_L01_003A8330;
    p->f8[2].f50 = 0x20;
    p->f8[2].f54 = 0.03125f;
    p->f8[2].f58 = 9;
    p->f8[2].f5A = 0x1A;
    p->f8[2].f5C = 0xD;
    p->f8[2].f5E = 0x19;

    p->f8[3].f0[0] = full;
    p->f8[3].f0[1] = full;
    p->f8[3].f0[2] = 0;
    p->f8[3].f0[3] = 0;
    p->f8[3].f0[4] = full;
    p->f8[3].f0[5] = 0;
    p->f8[3].f0[6] = full;
    p->f8[3].f0[7] = 0;
    p->f8[3].f0[8] = full;
    p->f8[3].f0[9] = full;
    p->f8[3].f0[10] = 0;
    p->f8[3].f0[11] = 0;
    p->f8[3].f0[12] = 0;
    p->f8[3].f0[13] = full;
    p->f8[3].f0[14] = 0;
    p->f8[3].f0[15] = full;
    p->f8[3].f40 = 5.0909090f;
    p->f8[3].f44 = D_L01_00221894;
    p->f8[3].f48 = D_L01_003A8810;
    p->f8[3].f4C = D_L01_003A89D0;
    p->f8[3].f50 = 0x1C;
    p->f8[3].f54 = 0.035714287f;
}
