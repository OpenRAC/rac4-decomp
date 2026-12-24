/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef vu0_q vu0_v4;
extern f32 D_0021DDF4;
typedef struct S_0061F5A0 {
    vu0_q q00[2];
    s32 i20[2];
    s32 i28;
    u8 pad2C[4];
    vu0_q q30;
    vu0_q q40;
    vu0_q q50;
    vu0_q q60;
    vu0_q q70;
    vu0_q q80;
    vu0_q q90;
    u8 padA0[0x50];
    f32 *pF0;
    s32 iF4;
    s32 iF8;
    s32 iFC;
    u8 pad100[0x10];
    vu0_q q110[2];
    s32 i130[2];
    s32 i138;
    u8 pad13C[4];
    s32 i140;
    u8 pad144[4];
    s32 i148;
} S_0061F5A0;
extern f32 func_L00_00704A50(vu0_q *, vu0_q *, vu0_q *);
extern void func_L00_00704E48(f32 *out, s32 *outi, s32 base, f32 *a, f32 *b, s32 *p1, s32 *p2, f32 unused, f32 minv);
extern void func_L00_00704B58(vu0_v4 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, s32 *, s32 *, s32 *);
extern void func_L00_00704DA8(vu0_v4 *, s32 *, s32, vu0_v4 *, vu0_v4, vu0_v4 *, s32, s32, f32);
extern void func_L00_00705110(void *, void *, void *, s32 *, s32 *);
extern void func_L00_00704EC0(f32 *, f32 *, f32 *, f32 *, f32 *, s32 *, s32 *, s32 *);
static __inline__ s32 other_slot_0061F5A0(s32 i) {
    return (i + 1) % 2;
}

void func_L00_00704208(S_0061F5A0 *track, vu0_q *sample, s32 time, s32 force) {
    vu0_v4 tmp;
    s32 t;
    s32 *older_time;
    s32 *newer_time;
    vu0_q *older;
    vu0_q *newer;
    f32 angle;
    u8 straight;

    t = time;
    older_time = &track->i20[track->i28];
    older = &track->q00[track->i28];
    newer = &track->q00[(track->i28 + 1) % 2];
    newer_time = &track->i20[(track->i28 + 1) % 2];
    if (time < *older_time) {
        return;
    }
    if (time < *newer_time) {
        t = *newer_time;
        *newer_time = time;
        tmp = *(vu0_v4 *)newer;
        *newer = *sample;
        *(vu0_v4 *)sample = tmp;
    }
    angle = func_L00_00704A50(older, newer, sample);
    straight = (track->i148 & 4) || angle < track->pF0[0];
    if (force == 0) {
        s32 pending = track->i148 & 0x40;
        if (pending || (straight && track->iFC < *newer_time)) {
            s32 i = track->i138;
            s32 *pending_times = track->i130;
            s32 n = other_slot_0061F5A0(i);
            if (!pending) {
                s32 *p;
                *(track->q110 + i) = *sample;
                p = &pending_times[track->i138];
                *p = time;
                track->i148 |= 0x40;
                track->i140 = *newer_time;
            } else {
                s32 *p;
                *(track->q110 + n) = *sample;
                p = &pending_times[(track->i138 + 1) % 2];
                *p = time;
            }
            return;
        }
    }
    if (force != 0) {
        s32 *pending_times = track->i130;
        s32 *time_a = &pending_times[track->i138];
        s32 *time_b = &pending_times[(track->i138 + 1) % 2];
        if (*time_a < *time_b) {
            f32 d2 = func_L00_00704A50(newer, sample, &track->q110[(track->i138 + 1) % 2]);
            if (!(track->i148 & 4) && track->pF0[0] <= d2) {
                s32 *p;
                *older = *newer;
                angle = d2;
                straight = 0;
                *newer = *sample;
                *sample = *(track->q110 + (track->i138 + 1) % 2);
                *older_time = *newer_time;
                *newer_time = t;
                p = &pending_times[(track->i138 + 1) % 2];
                t = *p;
                *p = 0;
                track->i148 &= ~0x40U;
            } else {
                track->i140 = t;
                track->i138 = (track->i138 + 1) % 2;
            }
        } else {
            track->i148 &= ~0x40U;
        }
    }
    track->q70 = track->q90;
    track->iF4 = track->iFC;
    if (straight) {
        f32 f;
        func_L00_00704E48((f32 *)&track->q80, &track->iF8, track->iFC, (f32 *)newer, (f32 *)sample, newer_time, &t, track->pF0[2], track->pF0[3]);
        f = 1.0f / ((f32)(t - *newer_time) / (D_0021DDF4 * 1000.0f));
        track->q30 = vu0_sub_xyz(*sample, *newer);
        track->q30 = vu0_scale_f(track->q30, f);
        qzero_r(&track->q40);
    } else {
        func_L00_00704B58((vu0_v4 *)&track->q30, (vu0_v4 *)&track->q40, (vu0_v4 *)older, (vu0_v4 *)newer, (vu0_v4 *)sample, older_time, newer_time, &t);
        tmp = *(vu0_v4 *)&track->q40;
        func_L00_00704DA8((vu0_v4 *)&track->q80, &track->iF8, track->iFC, (vu0_v4 *)&track->q30, tmp, (vu0_v4 *)sample, *newer_time, t, track->pF0[4]);
    }
    if ((track->i148 & 2) || track->pF0[1] < angle) {
        track->i148 = (track->i148 & ~1U) | 0x10;
        func_L00_00705110(&track->q50, &track->q90, &track->q80, &track->iFC, &track->iF8);
        qzero_r(&track->q60);
    } else {
        vu0_q *a;
        vu0_q *b;
        s32 *time_a;
        s32 *time_b;
        if ((track->i148 & 1) && track->iFC < t) {
            track->i148 |= 0x20;
        }
        if (track->iFC > t) {
            a = newer;
            b = &track->q90;
            time_a = newer_time;
            time_b = &track->iFC;
        } else if (*older_time < track->iFC) {
            a = older;
            b = &track->q90;
            time_a = older_time;
            time_b = &track->iFC;
        } else {
            a = &track->q90;
            b = older;
            time_a = &track->iFC;
            time_b = older_time;
        }
        track->i148 &= ~1U;
        track->i148 &= ~0x10U;
        func_L00_00704EC0((f32 *)&track->q50, (f32 *)&track->q60, (f32 *)a, (f32 *)b, (f32 *)&track->q80, time_a, time_b, &track->iF8);
        if (track->iFC <= *older_time) {
            f32 f = (f32)(*older_time - track->iFC) / (D_0021DDF4 * 1000.0f);
            track->q50 = vu0_sub_xyz(track->q50, vu0_scale_xyz(track->q60, vu0_float_x(f)));
        }
    }
    *older = *sample;
    *older_time = time;
    track->i28 = (track->i28 + 1) % 2;
}
