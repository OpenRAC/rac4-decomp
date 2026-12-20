#ifndef PAL_PLAYER_MARKER_H
#define PAL_PLAYER_MARKER_H

#include "vu0.h"

/* Every direct PAL caller passes 4 as the last integer argument.
 * The queue routine does not use it. */
void func_L01_0053C428(s32 player, void *object, u32 color, const vu0_q *pos,
                       s32 a4, s32 a5, s32 unused, f32 f10, f32 f1C, f32 f28,
                       f32 f30, f32 f34, f32 f38, f32 f3C);

#endif
