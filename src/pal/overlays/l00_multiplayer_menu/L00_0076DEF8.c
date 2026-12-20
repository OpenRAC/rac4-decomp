/* C adapted from OpenRAC/rac3-decomp func_L39_006CDD90. */
#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} Message;

typedef struct {
    u8 pad0[0xA8];
    s8 fA8;
    s32 fAC;
} State;

typedef struct {
    u8 pad0[0x3C];
    State *f3C;
} Session;

extern Session *D_002234A4;

void func_L00_0076DEF8__pal(Message *arg0) {
    State *p = D_002234A4->f3C;
    p->fA8 = 0;
    p->fAC = arg0->f18;
}
