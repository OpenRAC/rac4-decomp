/* cflags: -Inonmatching/pal/shared */
/* Not matching yet: SIZE ours 216 / disc 220. Packed coordinates spill to the stack instead of using prot3w and mtc1. */
/* Reproduce with python3 tools/check_func.py --version pal func_L01_0045D658
 * nonmatching/pal/shared/func_L01_0045D658.c --diff. */
#include "station_45c80.h"

typedef unsigned int StationQuadword __attribute__((mode(TI)));
typedef union StationPosition {
    StationQuadword packed;
    f32 lane[4];
} StationPosition;

extern u8 D_L01_0024B080[];
extern u8 D_L01_0024B0A0[];
extern u8 D_L01_0024B180[];
extern s32 func_L01_00576778(void *context, f32 x, f32 y, f32 scale);
extern s32 func_L01_00575728(void *context, void *element, f32 depth, s32 value);

void func_L01_0045D658(StationObject *object, s32 value)
{
    StationVars *vars = object->vars;
    StationPosition position;

    vars->f482 = 1;
    position.packed = *(const StationQuadword *)object->position;
    func_L01_00576778(D_L01_0024B180, position.lane[0], position.lane[1], 2.5f);
    func_L01_00575728(D_L01_0024B180, D_L01_0024B0A0, object->position[2], value);
    if (object->state == 1) {
        position.packed = *(const StationQuadword *)vars->position;
        func_L01_00576778(D_L01_0024B180, position.lane[0], position.lane[1], 2.5f);
        func_L01_00575728(D_L01_0024B180, D_L01_0024B080, object->position[2], value);
    }
}
