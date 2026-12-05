/* cflags: -Inonmatching/pal/shared */
/* Not matching yet: SIZE ours 164 / disc 160. Extra por before the quadword store and different argument scheduling. */
/* Reproduce with python3 tools/check_func.py --version pal func_L01_0045D738
 * nonmatching/pal/shared/func_L01_0045D738.c --diff. */
#include "station_45c80.h"

typedef int Quadword __attribute__((mode(TI)));
extern void func_0046D258(void *object, s32 bone, Quadword *position);
extern void func_00495C00(const Quadword *position, const Quadword *offset,
                        s32 count, s32 flag0, u32 color0, u32 color1,
                        s32 flag1, f32 x, f32 y, f32 z);

void func_L01_0045D738(StationObject *object)
{
    StationVars *vars = object->vars;
    Quadword position;
    Quadword offset;
    f32 scale = 1.0f - vars->f608 / 100.0f;

    func_0046D258(vars->actor, 3, &position);
    scale *= 210000.0f;
    offset = 0;
    func_00495C00(&position, &offset, 2, 0, 0x80204080, 0x80204080,
                  0, scale, scale, 0.0f);
}
