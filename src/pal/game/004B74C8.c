#include "common.h"

typedef void (*MenuCallback)(s32);

typedef struct {
    u8 pad00[8];
    s32 selection;
    u8 pad0C[0x1F8 - 0xC];
} MenuState;

extern MenuState D_003099F0[];
extern s32 D_0021DE98;
extern char *func_0045E850(s32);
extern void func_004A0F28(s32, s32);
extern void func_004B6CE8(s32);
extern void func_004B6D08(s32, const char *, MenuCallback, s32);
extern void func_004B6D60(s32, MenuCallback, const char *);
extern void func_004B7AF0(s32);
extern void func_004B8180(s32);
extern void func_004B8288(s32);
extern void func_004B82E0(s32);
extern void func_004B8338(s32);
extern void func_004B8390(s32);
extern void func_004B83E8(s32);

static __inline__ s32 menuFlag(u8 enabled)
{
    return enabled != 0;
}

void func_004B74C8(s32 index)
{
    const char *label;

    func_004A0F28(index, D_003099F0[index].selection);
    func_004B6CE8(index);
    label = func_0045E850(0x2383);
    func_004B6D08(index, label, func_004B82E0, menuFlag(D_0021DE98 != 15 && D_0021DE98 != 35));
    func_004B6D08(index, func_0045E850(0x3469), func_004B8180, 1);
    func_004B6D08(index, func_0045E850(0x31CE), func_004B8390, 1);
    func_004B6D08(index, func_0045E850(0x01C1), func_004B8288, 1);
    func_004B6D08(index, func_0045E850(0x139E), func_004B8338, 1);
    func_004B6D08(index, func_0045E850(0x31CF), func_004B83E8, 1);
    func_004B6D08(index, func_0045E850(0x362D), func_004B7AF0, 1);
    func_004B6D60(index, func_004B7AF0, func_0045E850(0x237C));
}
