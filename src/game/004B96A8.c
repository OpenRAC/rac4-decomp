#include "common.h"
#include "pal/menu_context.h"
#include "ui_object.h"

extern s32 D_002217B0;

extern void func_00501600(s32 *);
extern s32 func_00430E80(u32);
extern s32 func_00504238(s32, f32, f32);
extern s32 func_005058E0(s32, f32, f32);
extern s32 func_00505DD0(s32, s32);
extern s32 func_004A09E8(s32);
extern s32 func_00505040(s32, s32);
extern s32 func_00505328(s32, u32);
extern s32 func_00504E68(s32, s32, s32);
extern s32 func_00505238(u32, const char *);
extern const char *func_0045E038(s32);
extern void func_004B95A8(void);
extern s32 func_00505B70(s32, s32);

void func_004B96A8(void)
{
    s32 group;

    func_00501600(&D_002217B0);
    func_00506B70(D_002217B0);

    func_00430E80(func_004A1A60(&D_002217B0, 1));
    func_00504238(func_004A1A60(&D_002217B0, 1), 0.5f, 0.39f);
    func_005058E0(func_004A1A60(&D_002217B0, 1), 0.9f, 0.48f);
    group = D_002217B0;
    func_00505DD0(group, func_004A1A60(&D_002217B0, 1));

    func_004A09E8(func_004A1A60(&D_002217B0, 100));
    func_00504238(func_004A1A60(&D_002217B0, 100), 0.5f, 0.18f);
    func_005058E0(func_004A1A60(&D_002217B0, 100), 1.2f, 1.2f);
    func_00505040(func_004A1A60(&D_002217B0, 100), 1);
    func_00505328(func_004A1A60(&D_002217B0, 100), 0x80D0D0D0);
    func_00504E68(func_004A1A60(&D_002217B0, 100), 3, 3);
    func_00505238(func_004A1A60(&D_002217B0, 100), NULL);
    group = D_002217B0;
    func_00505DD0(group, func_004A1A60(&D_002217B0, 100));

    func_004A09E8(func_004A1A60(&D_002217B0, 19));
    func_00504238(func_004A1A60(&D_002217B0, 19), 0.5f, 0.6f);
    func_005058E0(func_004A1A60(&D_002217B0, 19), 1.0f, 1.0f);
    func_00505040(func_004A1A60(&D_002217B0, 19), 1);
    func_00505328(func_004A1A60(&D_002217B0, 19), 0x80D0D0D0);
    func_00504E68(func_004A1A60(&D_002217B0, 19), 3, 3);
    func_00505238(func_004A1A60(&D_002217B0, 19), func_0045E038(0x2F12));
    group = D_002217B0;
    func_00505DD0(group, func_004A1A60(&D_002217B0, 19));

    func_004B95A8();
    func_00505B70(15, D_002217B0);
}
