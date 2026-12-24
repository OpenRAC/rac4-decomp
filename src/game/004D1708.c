#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Entry;

extern s32 func_00499CA0(void *, s32);
extern void func_0049C290(s32, s32);
extern void func_0049C400(s32, s32, s32, s32, s32);
extern void func_0049D280(s32, s32);
extern void func_004A0BE8(void *, s8);
extern void func_004A0BF0(void *, s32, s32);
extern void func_004A1140(void *, void *, s32, void *, s32, s32);
extern void func_004A1240(void *, s32);
extern void func_004A1440(void *, void *, s32);
extern s32 func_004A1A60(s32 *, s32);
extern void func_004D1B00(void);
extern void func_004D1EF8(void);
extern s32 func_00505B20(void);
extern s32 func_00505DD0(s32, s32);
extern s32 func_00506120(s32, s32);
extern void func_0049D170(s32, s32, s32);
extern s32 func_004D2058(s32);
extern s32 func_004D2070(s32);
extern s32 func_004D2088(s32);
extern s32 func_005054F8(s32, s32);

extern u8 D_001CDAF8[];
extern s32 D_002219C0;
extern u8 D_0031B050[];
extern Entry D_0031B5C0[];

/* Builds the nine-entry menu list of the current screen and caches the textures it draws. */
void func_004D1708(void)
{
    s32 i;
    s32 index;
    s32 *state;
    u8 *obj;
    Entry *e;
    s32 key;
    u8 *p;

    i = 0;
    index = func_00505B20();
    state = (s32 *)(D_0031B050 + index * 0x15C);
    func_004D1EF8();
    obj = (u8 *)state + 0xF0;
    state[0] = 1;
    state[1] = 0;
    func_004A1140(obj, state + 6, 9, func_004D1B00, 0x27, 1);
    func_00505DD0(D_002219C0, *(s32 *)(obj + 0x2C));
    func_004A0BF0(obj, func_004A1A60(&D_002219C0, 0xA), 1);
    func_004A0BE8(obj, 1);
    func_0049D170(index, 0, func_004A1A60(&D_002219C0, 0xD));
    func_0049D280(index, 1);
    key = D_002219C0;
    func_0049C400(index, 0, key, func_004A1A60(&D_002219C0, 0xD), 0);
    func_0049C290(index, 1);
    e = D_0031B5C0;
    do {
        func_004A1440((u8 *)state + 0xF0, e, -1);
        e->f4 = func_004D2058(i);
        e->f8 = func_004D2070(i);
        e->fC = func_004D2088(i);
        i++;
        e++;
    } while (i < 9);
    p = (u8 *)state + 0xF0;
    if (*(s32 *)(p + 0x50) > 0) {
        func_004A1240(p, 0);
    }
    state[3] = func_00499CA0(D_001CDAF8, -1);
    func_005054F8(func_004A1A60(&D_002219C0, 4), 1);
    func_00506120(func_004A1A60(&D_002219C0, 4), state[3]);
    func_005054F8(func_004A1A60(&D_002219C0, 0xB), 1);
    state[5] = func_00499CA0(D_001CDAF8 - 0x40, -1);
    func_005054F8(func_004A1A60(&D_002219C0, 1), 1);
    func_00506120(func_004A1A60(&D_002219C0, 1), state[5]);
    state[2] = 7;
}
