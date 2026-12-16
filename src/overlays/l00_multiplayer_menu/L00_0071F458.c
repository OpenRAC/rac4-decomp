#include "common.h"

typedef struct {
    s32 id;
    s32 text;
} Pair;

typedef struct {
    Pair p[5];
} Tab;

extern u8 *D_002233A4;
extern void *func_0011A518(void *, s32, s32);
extern s32 func_0045E038(s32);
extern s32 func_L00_0069D318(s32, s32);
extern void func_L00_0071B3C8(void *);
extern void func_L00_0071BE28(void *, s32, u32);
extern void func_L00_0071BEB8(void *, s32, s32, s32, u32);
extern s32 func_L00_00767A50(u8 *, s32);


void func_L00_0071F458(u8 *arg0) {
    s32 s0;
    s32 s1;
    s32 s2;
    u32 i;
    u8 *g;

    func_L00_0071BE28(arg0, 0x2E, 0xFFFFFFFF);
    func_L00_0071BEB8(arg0, 6, 1, 0x2B, 0x2A);
    func_L00_0071BEB8(arg0, 7, 2, 3, 0xFFFFFFFF);
    {
        Tab tbl;
        Tab tmp;

        func_0011A518(&tmp.p[0], 0, 8);
        tmp.p[0].id = 0x33;
        tmp.p[0].text = func_0045E038(0xFCF);
        func_0011A518(&tmp.p[1], 0, 8);
        tmp.p[1].id = 0x32;
        func_0011A518(&tmp.p[2], 0, 8);
        tmp.p[2].id = 0x31;
        func_0011A518(&tmp.p[3], 0, 8);
        tmp.p[3].id = 0x30;
        tmp.p[3].text = func_0045E038(0x124);
        func_0011A518(&tmp.p[4], 0, 8);
        tmp.p[4].id = 0x2F;
        tmp.p[4].text = func_0045E038(0xCD5);
        tbl = tmp;
        for (i = 0; i < 5; i++) {
            func_L00_0069D318(*(s32 *)(arg0 + 0x240) | tbl.p[i].id, tbl.p[i].text);
        }
    }
    func_L00_0071B3C8(arg0);
    s0 = func_0045E038(0x1011);
    ((void (*)(u8 *, s32, s32 *))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xB4)) + 0x58) + 0x80)))((*(u8 **)(arg0 + 0xB4)), 1, &s0);
    ((void (*)(u8 *, s32, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xB4)) + 0x58) + 0x20)))((*(u8 **)(arg0 + 0xB4)), 3, 0);
    s1 = func_0045E038(0x1012);
    ((void (*)(u8 *, s32, s32 *))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xBC)) + 0x58) + 0x80)))((*(u8 **)(arg0 + 0xBC)), 1, &s1);
    ((void (*)(u8 *, s32, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xBC)) + 0x58) + 0x20)))((*(u8 **)(arg0 + 0xBC)), 3, 0);
    s2 = func_0045E038(0x1013);
    ((void (*)(u8 *, s32, s32 *))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xC4)) + 0x58) + 0x80)))((*(u8 **)(arg0 + 0xC4)), 1, &s2);
    ((void (*)(u8 *, s32, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xC4)) + 0x58) + 0x20)))((*(u8 **)(arg0 + 0xC4)), 3, 0);
    ((void (*)(u8 *))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xC8)) + 0x58) + 0xE4)))((*(u8 **)(arg0 + 0xC8)));
    ((void (*)(u8 *, s32, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xC8)) + 0x58) + 0x20)))((*(u8 **)(arg0 + 0xC8)), 1, 0);
    ((void (*)(u8 *, s32, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xCC)) + 0x58) + 0x20)))((*(u8 **)(arg0 + 0xCC)), 1, 0);
    arg0[0x264] = 0;
    arg0[0x265] = 0;
    *(s32 *)(arg0 + 0x268) = 0;
    *(s32 *)(arg0 + 0x260) = 0;
    arg0[0x3B0] = 0;
    arg0[0x3B1] = 0;
    *(s32 *)(arg0 + 0x3B4) = 0;
    *(s32 *)(arg0 + 0x3AC) = 0;
    arg0[0x4FC] = 0;
    arg0[0x4FD] = 0;
    *(s32 *)(arg0 + 0x500) = 0;
    *(s32 *)(arg0 + 0x4F8) = 0;
    g = *(u8 **)(D_002233A4 + 0x3C);
    func_L00_00767A50(g, 0);
    if (g[0x30] != 0) {
        ((void (*)(u8 *, s32, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xC8)) + 0x58) + 0x20)))((*(u8 **)(arg0 + 0xC8)), 3, 0);
        ((void (*)(u8 *, s32, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(arg0 + 0xCC)) + 0x58) + 0x20)))((*(u8 **)(arg0 + 0xCC)), 3, 0);
    }
    arg0[0x264] = 1;
    arg0[0x3B0] = 1;
    arg0[0x4FC] = 1;
}
