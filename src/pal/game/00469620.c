#include "common.h"

typedef struct {
    u8 b[8];
} Bytes8_469620;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    u8 e[8];
    s32 g;
    s32 flag;
} Sub_469620;

typedef struct {
    u8 pad[0x34];
    Sub_469620 s[5];
} Row_469620;

extern Row_469620 D_001719C8[];
extern s32 func_004694C8(u8 *);

void func_00469620(u8 *p, s32 j, s32 k) {
    D_001719C8[j].s[k].flag = func_004694C8(p) == 0;
    p += 0x10;
    D_001719C8[j].s[k].a = *(s32 *)p;
    p += 0xC;
    D_001719C8[j].s[k].b = *(s32 *)p;
    D_001719C8[j].s[k].c = p[0x26];
    p += 0x44;
    D_001719C8[j].s[k].d = *(s32 *)p;
    p += 0xC;
    *(Bytes8_469620 *)D_001719C8[j].s[k].e = *(Bytes8_469620 *)p;
    D_001719C8[j].s[k].g = *(s32 *)(p + 0x1C);
}
