/* Not matching yet: SIZE ours 1568 / disc 1564 (tools/try_func.py func_L00_00704208 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "vu0.h"

typedef struct {
    vu0_q points[2];
    s32 times[2];
    s32 current;
    s32 pad2C;
    vu0_q velocity;
    vu0_q acceleration;
    vu0_q outVelocity;
    vu0_q outAcceleration;
    vu0_q position;
    vu0_q target;
    vu0_q lastPosition;
    vu0_q padA0[5];
    f32 *limits;
    s32 time;
    s32 targetTime;
    s32 lastTime;
    u8 pad100[0x10];
    vu0_q savedPoints[2];
    s32 savedTimes[2];
    s32 saved;
    s32 pad13C;
    s32 savedUntil;
    s32 pad144;
    s32 flags;
} PathFilter;

extern f32 D_0021DDF4;
extern f32 func_L00_00704A50(vu0_q *, vu0_q *, vu0_q *);
extern void func_L00_00704B58(vu0_q *, vu0_q *, vu0_q *, vu0_q *, vu0_q *, s32 *, s32 *, s32 *);
extern void func_L00_00704DA8(vu0_q *, s32 *, s32, vu0_q *, vu0_q, vu0_q *, s32, s32, f32);
extern void func_L00_00704E48(vu0_q *, s32 *, s32, vu0_q *, vu0_q *, s32 *, s32 *, f32, f32);
extern void func_L00_00704EC0(vu0_q *, vu0_q *, vu0_q *, vu0_q *, vu0_q *, s32 *, s32 *, s32 *);
extern void func_L00_00705110(vu0_q *, vu0_q *, vu0_q *, s32 *, s32 *);

static __inline__ vu0_q scale2(vu0_q v, f32 scale) {
    vu0_q r, f;
    s64 bits = *(s32 *)&scale;
    __asm__("qmtc2 %2, %1\n\tvmulx.xyz %0, %0, %1x" : "=j"(r), "=&j"(f) : "r"(bits), "0"(v));
    return r;
}
static __inline__ vu0_q sub2(vu0_q a, vu0_q b) {
    vu0_q r;
    __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "0"(a), "j"(b));
    return r;
}
static __inline__ vu0_q float_x(f32 value) {
    vu0_q x;
    __asm__("move %0, %1" : "=r"(x) : "r"(value));
    return x;
}
static __inline__ void sub_from(vu0_q *v, vu0_q b) {
    vu0_q a = *v;
    __asm__("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
    *v = a;
}

/* The other of the two save slots. */
static __inline__ s32 otherSlot(s32 slot) {
    return (slot + 1) % 2;
}

/* Feeds a timed position sample into the two-sample path filter, holding samples back in the save slots, and updates its velocity and acceleration. */
void func_L00_00704208(PathFilter *self, vu0_q *position, s32 time, s32 force) {
    s32 sampleTime;
    s32 *currentTime;
    s32 *nextTime;
    vu0_q *currentPoint;
    vu0_q *nextPoint;
    f32 distance;
    u8 stopped;

    sampleTime = time;
    currentTime = &self->times[self->current];
    currentPoint = &self->points[self->current];
    nextPoint = &self->points[(self->current + 1) % 2];
    nextTime = &self->times[(self->current + 1) % 2];
    if (time < *currentTime) {
        return;
    }
    if (time < *nextTime) {
        vu0_q oldPoint;
        sampleTime = *nextTime;
        *nextTime = time;
        oldPoint = *nextPoint;
        *nextPoint = *position;
        *position = oldPoint;
    }
    distance = func_L00_00704A50(currentPoint, nextPoint, position);
    stopped = (self->flags & 4) || distance < self->limits[0];
    if (force == 0) {
        s32 busy = self->flags & 0x40;
        if (busy || (stopped && self->lastTime < *nextTime)) {
            s32 slot = self->saved;
            s32 *times = self->savedTimes;
            s32 other = otherSlot(slot);
            if (!busy) {
                s32 *saved;
                *(self->savedPoints + slot) = *position;
                saved = &times[self->saved];
                *saved = time;
                self->flags |= 0x40;
                self->savedUntil = *nextTime;
            } else {
                s32 *saved;
                *(self->savedPoints + other) = *position;
                saved = &times[(self->saved + 1) % 2];
                *saved = time;
            }
            return;
        }
    }
    if (force != 0) {
        s32 *times = self->savedTimes;
        s32 *first = &times[self->saved];
        s32 *second = &times[(self->saved + 1) % 2];
        if (*first < *second) {
            f32 savedDistance = func_L00_00704A50(nextPoint, position, &self->savedPoints[(self->saved + 1) % 2]);
            if (!(self->flags & 4) && self->limits[0] <= savedDistance) {
                s32 *saved;
                *currentPoint = *nextPoint;
                distance = savedDistance;
                stopped = 0;
                *nextPoint = *position;
                *position = *(self->savedPoints + (self->saved + 1) % 2);
                *currentTime = *nextTime;
                *nextTime = sampleTime;
                saved = &times[(self->saved + 1) % 2];
                sampleTime = *saved;
                *saved = 0;
                self->flags &= ~0x40U;
            } else {
                self->savedUntil = sampleTime;
                self->saved = (self->saved + 1) % 2;
            }
        } else {
            self->flags &= ~0x40U;
        }
    }
    self->position = self->lastPosition;
    self->time = self->lastTime;
    if (stopped) {
        f32 rate;
        func_L00_00704E48(&self->target, &self->targetTime, self->lastTime, nextPoint, position, nextTime, &sampleTime, self->limits[2], self->limits[3]);
        rate = 1.0f / ((f32)(sampleTime - *nextTime) / (D_0021DDF4 * 1000.0f));
        self->velocity = vu0_sub_xyz(*position, *nextPoint);
        self->velocity = vu0_scale_f(self->velocity, rate);
        qzero(&self->acceleration);
    } else {
        func_L00_00704B58(&self->velocity, &self->acceleration, currentPoint, nextPoint, position, currentTime, nextTime, &sampleTime);
        func_L00_00704DA8(&self->target, &self->targetTime, self->lastTime, &self->velocity, self->acceleration, position, *nextTime, sampleTime, self->limits[4]);
    }
    if ((self->flags & 2) || self->limits[1] < distance) {
        self->flags = (self->flags & ~1U) | 0x10;
        func_L00_00705110(&self->outVelocity, &self->lastPosition, &self->target, &self->lastTime, &self->targetTime);
        qzero(&self->outAcceleration);
    } else {
        vu0_q *from;
        vu0_q *to;
        s32 *fromTime;
        s32 *toTime;
        if ((self->flags & 1) && self->lastTime < sampleTime) {
            self->flags |= 0x20;
        }
        if (self->lastTime > sampleTime) {
            from = nextPoint;
            to = &self->lastPosition;
            fromTime = nextTime;
            toTime = &self->lastTime;
        } else if (*currentTime < self->lastTime) {
            from = currentPoint;
            to = &self->lastPosition;
            fromTime = currentTime;
            toTime = &self->lastTime;
        } else {
            from = &self->lastPosition;
            to = currentPoint;
            fromTime = &self->lastTime;
            toTime = currentTime;
        }
        self->flags &= ~1U;
        self->flags &= ~0x10U;
        func_L00_00704EC0(&self->outVelocity, &self->outAcceleration, from, to, &self->target, fromTime, toTime, &self->targetTime);
        if (self->lastTime <= *currentTime) {
            self->outVelocity = sub2(self->outVelocity, vu0_scale_xyz(self->outAcceleration, float_x((f32)(*currentTime - self->lastTime) / (D_0021DDF4 * 1000.0f))));
        }
    }
    *currentPoint = *position;
    *currentTime = time;
    self->current = (self->current + 1) % 2;
}
