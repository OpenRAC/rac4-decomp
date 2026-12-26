#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct State {
    u8 pad0[0x40];
    u8 x40;
    u8 x41;
    u8 x42;
    u8 x43;
    u8 pad44[0x264];
    s32 x2A8;
    s32 x2AC;
} State;

s32 D_0021F668 = 0;
extern State sound_system;

void sound_set_reverb_level(s32 a, s32 b, s32 c, s32 d, s32 e) {
    State *p;

    if (D_0021F668 != 0) {
        p = &sound_system;
        p->x2A8 = a;
        if (p->x40 != b) {
            p->x40 = b;
            p->x43 |= 1;
        }
        if (p->x2AC != c) {
            p->x2AC = c;
            p->x43 |= 4;
        }
        if (p->x41 != d || p->x42 != e) {
            p->x42 = e;
            p->x41 = d;
            p->x43 |= 2;
        }
    }
}
