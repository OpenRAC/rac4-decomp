/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q points[2];
    s32 times[2];
    s32 current;
    s32 pad2C;
    vu0_q velocity;
    vu0_q acceleration;
    vu0_q pad50[2];
    vu0_q position;
    vu0_q pad80;
    vu0_q lastPosition;
    vu0_q padA0[5];
    f32 *minDistance;
    s32 time;
    s32 padF8;
    s32 lastTime;
    u8 pad100[0x48];
    s32 flags;
    u8 pad14C[0xC];
    s32 seenTime;
    s32 markTime;
    vu0_q mark;
} PathFilter;

extern f32 seconds_per_frame;
extern f32 points_corner_angle(vu0_q *, vu0_q *, vu0_q *);
extern void motion_fit_end_derivatives(vu0_q *, vu0_q *, vu0_q *, vu0_q *, vu0_q *, s32 *, s32 *, s32 *);

/* Scales v by a float. */
static __inline__ vu0_q vec_scale(vu0_q v, f32 scale) {
    vu0_q factor;
    s64 bits = *(s32 *)&scale;
    __asm__("qmtc2 %2, %1\n\tvmulx.xyz %0, %0, %1x" : "+j"(v), "=&j"(factor) : "r"(bits));
    return v;
}

/* Feeds a timed position sample into the two-sample path filter and updates its velocity and acceleration. */
void position_filter_add_sample(PathFilter *self, vu0_q *position, s32 time) {
    s32 next;
    s32 current;
    s32 *timePtr;
    s32 *currentTime;
    s32 *nextTime;
    vu0_q *currentPoint;
    vu0_q *nextPoint;
    f32 distance;

    if (time >> 9 != self->seenTime >> 9 && self->seenTime != -1 && (time & 0x1FF) < 0x100) {
        self->mark = *position;
        self->markTime = time + 0xF5;
    }
    current = self->current;
    timePtr = &time;
    next = current + 1;
    next %= 2;
    currentTime = &self->times[current];
    currentPoint = &self->points[current];
    nextPoint = &self->points[next];
    nextTime = &self->times[next];
    self->seenTime = time;
    if (time < *currentTime) {
        return;
    }
    if (time < *nextTime) {
        s32 oldTime = *nextTime;
        vu0_q oldPoint;
        *nextTime = time;
        time = oldTime;
        oldPoint = *nextPoint;
        *nextPoint = *position;
        *position = oldPoint;
    }
    distance = points_corner_angle(currentPoint, nextPoint, position);
    if ((self->flags & 4) || distance < *self->minDistance) {
        f32 rate = 1.0f / ((f32)(time - *nextTime) / (seconds_per_frame * 1000.0f));
        self->velocity = vu0_sub_xyz(*position, *nextPoint);
        self->velocity = vec_scale(self->velocity, rate);
        qzero(&self->acceleration);
    } else {
        motion_fit_end_derivatives(&self->velocity, &self->acceleration, currentPoint, nextPoint, position, currentTime, nextTime, timePtr);
    }
    *currentPoint = *position;
    *currentTime = time;
    self->current = (self->current + 1) % 2;
    self->position = self->lastPosition = *position;
    self->lastTime = *timePtr;
    self->time = *timePtr;
}
