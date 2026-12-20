#ifndef PAL_EFFECT_00493E80_H
#define PAL_EFFECT_00493E80_H

#include "vu0.h"

/* Returns the new particle or NULL if allocation fails. */
extern u8 *func_00493E80(vu0_q *position, s32 type, f32 start, f32 end, u32 color,
                         s32 mode, s32 side, vu0_q direction, f32 rotation, s32 count);

#endif
