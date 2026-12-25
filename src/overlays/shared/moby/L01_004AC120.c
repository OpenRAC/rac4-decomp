/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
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

extern s32 func_L01_005AB518(Moby *, vu0_q, vu0_q, f32);
extern s32 func_L01_005AFA00(Moby *, s32, f32);
extern void func_L01_004ABD38(Moby *, vu0_q);

/* Takes the drift offset out of the moby's position, moves it toward `target`, then applies the
   drift again around the old position. */
void func_L01_004AC120(Moby *moby, vu0_q position, vu0_q target, f32 amount)
{
    vu0_q old_position = moby->position;
    vu0_q origin = vu0_from_quad(old_position);
    vu0_q offset = moby->vars->offset;

    offset = vu0_scale_f(offset, vec_w(offset));
    moby->position = vu0_sub_xyz(origin, offset);
    func_L01_005AB518(moby, position, target, amount);
    func_L01_004ABD38(moby, old_position);
}

s32 func_L01_004ADCB0(Moby *object, s32 pathIndex, f32 amount);
