#ifndef MOBY_YAW_H
#define MOBY_YAW_H

#include "common.h"
#include "vu0.h"

extern f32 func_004539F0(f32, f32);
extern f32 func_00453B58(f32, f32);
extern f32 func_00453B10(f32, f32);

/* Share the yaw update while keeping the two fixed state field offsets. */
#define EASE_MOBY_YAW(object, yawOffset) \
{ \
    u8 *moby = (object); \
    u8 *vars = *(u8 **)(moby + 0xAC); \
    f32 *yaw = (f32 *)(vars + (yawOffset)); \
    vu0_q origin = *(vu0_q *)(moby + 0x10); \
    f32 ox = vec_x(origin); \
    f32 oy = vec_y(origin); \
    u8 *target = *(u8 **)(vars + 0x320); \
    f32 hi = 1.5707963705062866f; \
    f32 lo = -hi; \
    vu0_q position = *(vu0_q *)(target + 0x10); \
    f32 tx = vec_x(position); \
    f32 ty = vec_y(position); \
    f32 heading = func_004539F0(tx - ox, ty - oy); \
    f32 angle = func_00453B58(heading, *(f32 *)(moby + 0xF8)); \
 \
    angle = angle > hi ? hi : angle; \
    angle = angle < lo ? lo : angle; \
    if (*(u16 *)(moby + 0x34) & 0x8000) { \
        angle = -angle; \
    } \
    angle = func_00453B10(angle, *yaw); \
    angle = angle > hi ? hi : angle; \
    angle = angle < lo ? lo : angle; \
    *yaw = angle; \
}

#endif
