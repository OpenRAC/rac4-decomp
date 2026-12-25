/* Not matching yet: SIZE ours 864 / disc 884 (tools/try_func.py func_004B8C50 --diff). Not part of the build. */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Type1;

extern s32 func_0011D920(void *arg0, void *arg1, ...);
extern s32 func_0045E038(s32);
extern s32 func_00497848(s32);
extern s32 func_00498918(s32, s32);
extern s32 func_004A09E8(s32);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern void func_00501638(s32 *group, s32 type, s32 owner);
extern void func_00501730(s32 *group, s32 a, f32 value);
extern s32 func_00504238(s32 handle, f32 a, f32 b);
extern s32 func_00504E68(s32, s32, s32);
extern s32 func_00504F68(s32, s32);
extern s32 func_00505040(s32, s32);
extern s32 func_00505238(s32, s32);
extern s32 func_00505328(s32, u32);
extern s32 func_005056C8(s32 handle, s32 a, s32 b, s32 c, s32 d);
extern s32 func_005058E0(s32, f32, f32);
extern s32 func_00505B20(void);
extern s32 func_00505B70(s32 index, s32 handle);
extern void func_00505DD0(s32, s32);

extern s32 D_00221790;
extern Type1 D_003D9370[];
extern u8 D_00171D38[];
extern f32 D_003D1D98[][2];
extern char D_0021F888[];
extern char D_0030A130[];

// Builds the menu page: its title rows, its texts and thirteen icons.
void func_004B8C50(void)
{
    s32 a;
    s32 b;
    s32 i;
    s32 item;
    s32 s;
    s32 owner;
    char *buf;
    char *fmt;
    f32 scale;

    owner = func_00505B20();
    func_00501638(&D_00221790, 0x21, -1);
    func_00505B70(0xF, D_00221790);
    func_00501730(&D_00221790, -1, func_00497848(owner));
    func_00505238(func_004A1A60(&D_00221790, D_003D9370[0].f8), func_0045E038(0x15E3));
    func_00505238(func_004A1A60(&D_00221790, D_003D9370[1].f8), func_0045E038(0x2373));
    func_00505238(func_004A1A60(&D_00221790, D_003D9370[2].f8), func_0045E038(0x2374));
    func_00505238(func_004A1A60(&D_00221790, D_003D9370[3].f8), func_0045E038(0x2F1E));
    func_00505238(func_004A1A60(&D_00221790, D_003D9370[4].f8), func_0045E038(0x18F));
    func_00505238(func_004A1A60(&D_00221790, D_003D9370[5].f8), func_0045E038(0x507));
    a = func_00498918(1, 0);
    b = func_00498918(1, 2);
    func_005056C8(func_004A1A60(&D_00221790, 0x17), b, a, b, a);
    buf = D_0030A130;
    fmt = D_0021F888;
    s = func_0045E038(0x234F);
    func_0011D920(buf, fmt, s, func_0045E038(0x2350));
    func_00505238(func_004A1A60(&D_00221790, 0x13), (s32)buf);
    func_00505238(func_004A1A60(&D_00221790, 0x14), func_0045E038(0x112));
    for (i = 0; i < 13; i++) {
        item = func_004A1A60(&D_00221790, i + 0xB4);
        func_004A09E8(item);
        func_00504238(item, D_003D1D98[i][0], D_003D1D98[i][1]);
        switch (D_00171D38[0xBD]) {
        case 2:
            scale = 0.8f;
            break;
        case 3:
            scale = 0.8f;
            break;
        case 4:
            scale = 1.0f;
            break;
        case 5:
            scale = 1.0f;
            break;
        default:
            scale = 1.0f;
            break;
        }
        func_005058E0(item, scale, scale);
        func_00505040(item, 1);
        if (i < 5) {
            func_00504E68(item, 2, 3);
        } else {
            func_00504E68(item, 1, 3);
        }
        func_00504F68(item, 1);
        func_00505328(item, 0x80D0D0D0);
        func_00505DD0(D_00221790, item);
    }
}
