/* Not matching yet: BYTES 14/504 (tools/try_func.py func_004D01E8 --diff). Not part of the build. */
#include "common.h"

extern u32 func_00499CA0(void *descriptor, s32 sectorBase);
extern void func_0049C290(s32 param, s32 count);
extern void func_0049C400(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void func_0049D170(s32 param_a, s32 param_b, s32 source);
extern void func_0049D280(s32 player, s32 count);
extern void func_004A1240(void *list, s32 index);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern void func_004D0EA8(void);
extern s32 func_005054F8(u32 id, s32 amount);
extern s32 func_00505B20(void);
extern s32 func_00506120(u32 id, u32 value);

extern u8 D_0021DE30[];
extern u8 D_0021DE40[];
extern u8 D_1CDAD8[];
extern s32 D_2219A0;
extern u8 D_31A960[];

void func_004D01E8(void) {
    s32 owner;
    u8 *entry;
    u8 *p;
    u8 *base;
    s32 temp_s1;
    s32 n;
    u8 *src;
    u8 *dst;

    owner = func_00505B20();
    entry = D_31A960 + owner * 0x1A4;
    func_004D0EA8();
    *(s32 *)(entry + 0x0) = 1;
    *(s32 *)(entry + 0x4) = 0;
    func_0049D170(owner, 0, func_004A1A60(&D_2219A0, 0xA));
    func_0049D280(owner, 1);
    temp_s1 = D_2219A0;
    func_0049C400(owner, 0, temp_s1, func_004A1A60(&D_2219A0, 0xA), 0);
    func_0049C290(owner, 1);
    p = entry + 0x138;
    if (*(s32 *)(p + 0x50) > 0) {
        func_004A1240(p, 0);
    }
    base = D_1CDAD8;
    *(s32 *)(entry + 0xC) = func_00499CA0(base, -1);
    func_005054F8(func_004A1A60(&D_2219A0, 2), 1);
    func_00506120(func_004A1A60(&D_2219A0, 2), *(s32 *)(entry + 0xC));
    base += 8;
    *(s32 *)(entry + 0x10) = func_00499CA0(base, -1);
    func_005054F8(func_004A1A60(&D_2219A0, 7), 1);
    func_00506120(func_004A1A60(&D_2219A0, 7), *(s32 *)(entry + 0x10));
    *(s32 *)(entry + 0x14) = func_00499CA0(base - 0x28, -1);
    func_005054F8(func_004A1A60(&D_2219A0, 1), 1);
    func_00506120(func_004A1A60(&D_2219A0, 1), *(s32 *)(entry + 0x14));
    *(s32 *)(entry + 0x8) = 7;
    src = D_0021DE30;
    dst = D_0021DE40;
    n = 0xD;
    do {
        *dst++ = *src++;
    } while (--n != -1);
}
