#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} Entry_658558;

typedef struct {
    u8 pad[0xCC10];
    Entry_658558 e[0x80];
} State_1C20C0;

extern State_1C20C0 D_001C20C0[];
extern u8 D_00171228[];

s32 func_L01_00658558(u32 i) {
    State_1C20C0 *s;
    u8 *q;

    if (i >= 0x80) {
        return 0;
    }
    s = D_001C20C0;
    if (s->e[i].a <= 0 || s->e[i].b <= 0) {
        return 0;
    }
    q = D_00171228;
    if (q[0x12] != 0) {
        return 0;
    }
    *(u32 *)(q + 0xC) = i;
    q[0x16] = 1;
    return 1;
}

