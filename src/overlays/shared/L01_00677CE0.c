#include "common.h"

typedef struct {
    u8 pad0[0x31];
    u8 failed;
} Run;

typedef struct {
    u8 pad0[0x2654];
    f32 time;
    u8 pad2658[0x266D - 0x2658];
    u8 skip_time;
    u8 pad266E[0x2EF0 - 0x266E];
    Run *run;
} Score;

extern f32 D_00222B8C;
extern f32 D_00222B88;
extern s32 D_0021E824;
extern s32 D_0021E828;
extern f32 func_L01_00677C40(Run *);

s32 func_L01_00677CE0(Score *s) {
    s32 invalid = 0;
    s32 stars;

    if (s->run == 0 || s->run->failed != 0) {
        invalid = 1;
    }
    if (s->run != 0) {
        if (s->skip_time) {
            *(s32 *)&s->time = 0;
        } else {
            s->time = func_L01_00677C40(s->run);
        }
    }
    stars = 5;
    if (0.99f <= D_00222B8C || 0.99f <= D_00222B88 || (!invalid && 5.0f < s->time)) {
        return 1;
    }
    if (0.93f <= D_00222B8C) {
        stars = 4;
    }
    if (0.98f <= D_00222B8C) {
        stars--;
    }
    if (D_0021E824 == 1) {
        stars--;
    }
    if (D_0021E824 == 0 && D_0021E828 == 1) {
        stars -= 2;
    }
    if (10.0f <= s->time) {
        stars--;
    }
    if (25.0f <= s->time) {
        stars--;
    }
    return stars > 0 ? stars : 1;
}
