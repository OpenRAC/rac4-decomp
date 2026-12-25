#include "common.h"

/* Accumulates a product of two lookup tables into the sub-object's counter, doubling it when the sub-object's flag is set. */
typedef struct Type2 {
    u8 f00[0x88];
    s32 score;
    s32 f8C;
    s16 double_points_time;
    u8 f94[0x2C];
} Type2;

typedef struct Type1 {
    u8 f00[0xAC];
    Type2 *fAC;
} Type1;

extern s32 D_003A4F70[];

s32 D_00222030[2] = {0, 0};

/* Adds the product of two table values to the score, doubled while the double-points timer runs. */
void func_L06_004C83E8(Type1 *moby, s32 segment, s32 step) {
    s32 points = D_00222030[segment] * D_003A4F70[step];
    Type2 *vars = moby->fAC;
    s32 double_time = vars->double_points_time;
    s32 score = vars->score;
    s32 doubled = points * 2;

    if (double_time != 0) {
        points = doubled;
    }
    vars->score = score + points;
}
