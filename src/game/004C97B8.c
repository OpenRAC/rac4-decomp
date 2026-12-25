#include "common.h"

extern void func_004CB440(void);
extern s32 func_004CAF90(s32);
extern s32 func_004CAF30(s32);
extern s32 func_004A1A60(s32 *, s32);
extern s32 func_00505238(s32, char *);
extern s32 func_00504F68(s32, s32);
extern s32 func_005054F8(s32, s32);
extern s32 func_00506120(s32, s32);
extern s32 func_00499CA0(void *, s32);
extern void func_0049D170(s32, s32, s32);
extern void func_0049D280(s32, s32);
extern void func_0049C400(s32, s32, s32, s32, s32);
extern void func_0049C248(s32, s32);
extern void func_0049C328(s32, s32, s32);
extern void func_0049C200(s32, s32);
extern void func_004CAEC8(s32);
extern void func_004D21F8(void);
extern void func_004CA888(void);

typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18, f1C;
} Rec;
typedef struct {
    u8 pad[0x34];
    Rec r[4];
} T171948;
typedef struct {
    char s[4][0x40];
    s32 h;
} Slot;
typedef struct { u8 b[8]; } Desc;
typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
} State;

extern T171948 D_00171948;
extern Rec D_003D2618[];
extern Desc D_001CDF50[];
extern Desc D_001CDB18[];
extern s32 D_002218F8;
extern Slot D_0030E5C8[];
extern State D_0030E9D8;
s32 D_0021FA28 = -1;

/* Builds the four slot panels of the memory card screen: names, hidden widgets, pictures, then the shared title pictures. */
void func_004C97B8(void) {
    s32 i;
    s32 title;
    Desc *desc;

    func_004CB440();
    D_0030E9D8.f4 = -1;
    if (D_0021FA28 == 0) {
        D_0030E9D8.f0 = 0x14;
    } else {
        D_0030E9D8.f0 = 4;
    }
    for (i = 0; i < 4; i++) {
        if (func_004CAF90(i) && D_0030E9D8.f4 == -1) {
            D_0030E9D8.f4 = i;
        }
        func_00505238(func_004A1A60(&D_002218F8, D_003D2618[i].f0), D_0030E5C8[i].s[0]);
        func_00505238(func_004A1A60(&D_002218F8, D_003D2618[i].f4), D_0030E5C8[i].s[1]);
        func_00505238(func_004A1A60(&D_002218F8, D_003D2618[i].f8), D_0030E5C8[i].s[2]);
        func_00505238(func_004A1A60(&D_002218F8, D_003D2618[i].fC), D_0030E5C8[i].s[3]);
        func_00504F68(func_004A1A60(&D_002218F8, D_003D2618[i].f0), 0);
        func_00504F68(func_004A1A60(&D_002218F8, D_003D2618[i].f4), 0);
        func_00504F68(func_004A1A60(&D_002218F8, D_003D2618[i].f8), 0);
        func_00504F68(func_004A1A60(&D_002218F8, D_003D2618[i].fC), 0);
        func_00504F68(func_004A1A60(&D_002218F8, D_003D2618[i].f1C), 0);
        func_00504F68(func_004A1A60(&D_002218F8, D_003D2618[i].f18), 0);
        D_0030E5C8[i].h =
            func_00499CA0(func_004CAF30(i) ? &D_001CDF50[D_00171948.r[i].f0 % 20] : &D_001CDF50[16 + i], -1);
        func_005054F8(func_004A1A60(&D_002218F8, D_003D2618[i].f10), 1);
        func_00506120(func_004A1A60(&D_002218F8, D_003D2618[i].f10), D_0030E5C8[i].h);
    }
    func_0049D170(0, 0, func_004A1A60(&D_002218F8, 0xC));
    func_0049D280(0, 1);
    title = D_002218F8;
    func_0049C400(0, 0, title, func_004A1A60(&D_002218F8, 0xC), 0);
    if (D_0030E9D8.f4 == -1) {
        func_0049C248(0, 0);
    } else {
        func_0049C328(0, 0, 1);
        func_0049C200(0, 0);
    }
    func_004CAEC8(D_0030E9D8.f4);
    desc = D_001CDB18;
    D_0030E9D8.f10 = func_00499CA0(desc, -1);
    func_005054F8(func_004A1A60(&D_002218F8, 7), 1);
    func_00506120(func_004A1A60(&D_002218F8, 7), D_0030E9D8.f10);
    D_0030E9D8.f14 = func_00499CA0(desc - 12, -1);
    func_005054F8(func_004A1A60(&D_002218F8, 1), 1);
    func_00506120(func_004A1A60(&D_002218F8, 1), D_0030E9D8.f14);
    func_004D21F8();
    func_004CA888();
}
