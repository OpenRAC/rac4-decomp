#include "common.h"
#include "names/level_00.h"

typedef struct {
    s32 f0;
    f32 f4;
    s32 f8;
    s32 fC;
} Type1;

extern s32 is_multiplayer;
extern Type1 D_004CF778[];
s32 func_L00_005C88C0();
typedef struct {
    s32 f0[4];
    f32 f10[4];
} Type2;

Type2 *func_L00_007006D0(s32, s32);

// Look up a scaled float from a per-kind table, with a bonus above level 9.
f32 func_L00_006FFC68(s32 weapon, s32 level, s32 column, s32 scale) {
    f32 result;

    if (is_multiplayer == 1) {
        if (column == 0) {
            column = 2;
        } else if (column == 1) {
            column = 3;
        }
    }
    result = func_L00_007006D0(weapon, level)->f10[column] * (f32)scale;
    if (func_L00_005C88C0() != 0 && level >= 10) {
        result += (f32)(level - 9) * D_004CF778[weapon].f4;
    }
    return result;
}
