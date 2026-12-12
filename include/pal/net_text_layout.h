#ifndef RAC4_PAL_NET_TEXT_LAYOUT_H
#define RAC4_PAL_NET_TEXT_LAYOUT_H

#include "common.h"

typedef struct {
    s16 f0;
    s16 f2;
    u16 f4;
    u8 pad6[6];
} NetTextLine;

typedef struct {
    void *f0;
} NetTextResources;

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    f32 f1C;
    u8 pad20[0x60];
    NetTextResources *f80;
    u8 pad84[0x30];
    u8 *fB4;
    s32 fB8;
    s32 fBC;
    u8 padC0[8];
    s32 fC8;
    s32 fCC;
    s32 fD0;
    s32 fD4;
    s32 fD8;
    s32 fDC;
    s32 fE0;
    s32 fE4;
    s32 fE8;
    s32 fEC;
    s32 fF0;
    s32 fF4;
    s32 fF8;
    s32 fFC;
    s32 f100;
    f32 f104;
    f32 f108;
    s32 f10C;
    u8 pad110[8];
    NetTextLine *f118;
    u8 pad11C[0x48];
    f32 f164;
} NetTextContext;

void func_01EFAA2C(NetTextContext *context, s32 display);
void func_01EFAFCC__pal(NetTextContext *context);
void func_01EFB300(NetTextContext *context);
void func_01EFB300__pal(NetTextContext *context);
void func_01EFB38C(NetTextContext *context);

#endif
