/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
extern f32 angle_sub_directed(f32, f32, s32);
extern f32 angle_add(f32, f32);
/* Turns *angle toward angle a by at most max_step, in the direction mode asks for, and returns the
   remaining turn. */
f32 angle_approach_directed(f32 target, f32 max_step, f32 *angle, s32 mode)
{
    f32 turn = angle_sub_directed(target, *angle, mode);
    turn = turn > max_step ? max_step : turn;
    turn = turn < -max_step ? -max_step : turn;
    *angle = angle_add(*angle, turn);
    return angle_sub_directed(target, *angle, mode);
}
