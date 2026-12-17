#include "common.h"

typedef struct {
    u8 pad0[0x1A9];
    u8 mode;
} Rules;

typedef struct {
    u8 pad0[0x418];
    s16 x418[20];
    s16 x440[60];
    u8 x4B8[20];
    f32 x4CC[40];
    s16 x56C[1];
} Scores;

extern Rules *D_0021DFE8;
extern Scores D_354630;

s32 func_00546BC0(s32 i) {
    s32 m = D_0021DFE8->mode;
    s32 v;

    if (m != 0) {
        v = D_354630.x418[i] - D_354630.x440[i];
        if (m == 3) {
            v = 0;
        }
        return v + D_354630.x4B8[i] * 10 + (s32)D_354630.x4CC[i];
    }
    return D_354630.x56C[i];
}
