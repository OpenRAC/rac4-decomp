/* cflags: -ffast-math -Inonmatching/pal/shared */
/* Not matching yet: BYTES 2/120 (2 words differ). The third flag load and branch use a different register. */
/* Reproduce with python3 tools/check_func.py --version pal func_L01_0045C4C0
 * nonmatching/pal/shared/func_L01_0045C4C0.c --diff. */
#include "station_45c80.h"

extern void func_L01_005B94F0(void *object, s32 index, s32 enabled);
extern void func_00489290(void *object, s32 value);

void func_L01_0045C4C0(StationObject *object)
{
    StationVars *vars = object->vars;

    func_L01_005B94F0(object, 1, vars->f614 == 0);
    func_L01_005B94F0(object, 3, vars->f614 == 0);
    if (vars->f614 != 0) {
        vars->f348 = vars->f348 > 15.0f ? vars->f348 : 15.0f;
        func_00489290(object, 0);
    }
}
