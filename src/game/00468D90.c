/* NTSC-U save-slot record import. Layout derived from OpenRAC PAL src/pal/game/00469620.c at 3181de05; U.S. bindings verified separately. */
#include "common.h"

typedef struct {
    u8 b[8];
} Bytes8_468D90;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    u8 e[8];
    s32 g;
    s32 flag;
} Sub_468D90;

typedef struct {
    u8 pad[0x34];
    Sub_468D90 s[5];
} Row_468D90;

extern Row_468D90 D_00171948[];
extern s32 func_00468C38(u8 *);

void func_00468D90(u8 *p, s32 j, s32 k) {
    D_00171948[j].s[k].flag = func_00468C38(p) == 0;
    p += 0x10;
    D_00171948[j].s[k].a = *(s32 *)p;
    p += 0xC;
    D_00171948[j].s[k].b = *(s32 *)p;
    D_00171948[j].s[k].c = p[0x26];
    p += 0x44;
    D_00171948[j].s[k].d = *(s32 *)p;
    p += 0xC;
    *(Bytes8_468D90 *)D_00171948[j].s[k].e = *(Bytes8_468D90 *)p;
    D_00171948[j].s[k].g = *(s32 *)(p + 0x1C);
}
