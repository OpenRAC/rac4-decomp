/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"

typedef struct {
    u8 pad00[0x5E0];
    vu0_q offset;
} MovementVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    MovementVars *vars;
} Moby;

extern s32 func_L01_005AF8A8(Moby *, vu0_q, vu0_q, f32);
extern s32 func_L01_005AFA00(Moby *, s32, f32);
extern void func_L01_004AD7D8(Moby *, vu0_q);

void func_L01_004ADBC0(Moby *object, vu0_q position, vu0_q target, f32 amount)
{
    vu0_q previous = object->position;
    vu0_q origin = vu0_from_quad(previous);
    vu0_q offset = object->vars->offset;

    offset = vu0_scale_f(offset, vec_w(offset));
    object->position = vu0_sub_xyz(origin, offset);
    func_L01_005AF8A8(object, position, target, amount);
    func_L01_004AD7D8(object, previous);
}

s32 func_L01_004ADCB0(Moby *object, s32 pathIndex, f32 amount)
{
    vu0_q previous = object->position;
    vu0_q origin = vu0_from_quad(previous);
    vu0_q offset = object->vars->offset;
    s32 result;

    offset = vu0_scale_f(offset, vec_w(offset));
    object->position = vu0_sub_xyz(origin, offset);
    result = func_L01_005AFA00(object, pathIndex, amount);
    func_L01_004AD7D8(object, previous);
    return result;
}
