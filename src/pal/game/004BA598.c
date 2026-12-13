#include "common.h"
#include "pal/menu_context.h"
#include "ui_object.h"

extern void func_00502670(s32 *);
extern s32 func_00431308(u32);
extern s32 func_005052D0(s32, f32, f32);
extern s32 func_00506978(s32, f32, f32);
extern s32 func_00506E68(s32, s32);
extern s32 func_004A1720(s32);
extern s32 func_005060D8(s32, s32);
extern s32 func_005063C0(s32, u32);
extern s32 func_00505F00(s32, s32, s32);
extern s32 func_005062D0(u32, const char *);
extern const char *func_0045E850(s32);
extern void func_004BA498(void);
extern s32 func_00506C08(s32, s32);

void func_004BA598(void)
{
    s32 group;

    func_00502670(&D_002218B0__pal);
    func_00506B70(D_002218B0__pal);

    func_00431308(func_004A1A60(&D_002218B0__pal, 1));
    func_005052D0(func_004A1A60(&D_002218B0__pal, 1), 0.5f, 0.39f);
    func_00506978(func_004A1A60(&D_002218B0__pal, 1), 0.9f, 0.48f);
    group = D_002218B0__pal;
    func_00506E68(group, func_004A1A60(&D_002218B0__pal, 1));

    func_004A1720(func_004A1A60(&D_002218B0__pal, 100));
    func_005052D0(func_004A1A60(&D_002218B0__pal, 100), 0.5f, 0.18f);
    func_00506978(func_004A1A60(&D_002218B0__pal, 100), 1.2f, 1.2f);
    func_005060D8(func_004A1A60(&D_002218B0__pal, 100), 1);
    func_005063C0(func_004A1A60(&D_002218B0__pal, 100), 0x80D0D0D0);
    func_00505F00(func_004A1A60(&D_002218B0__pal, 100), 3, 3);
    func_005062D0(func_004A1A60(&D_002218B0__pal, 100), NULL);
    group = D_002218B0__pal;
    func_00506E68(group, func_004A1A60(&D_002218B0__pal, 100));

    func_004A1720(func_004A1A60(&D_002218B0__pal, 19));
    func_005052D0(func_004A1A60(&D_002218B0__pal, 19), 0.5f, 0.6f);
    func_00506978(func_004A1A60(&D_002218B0__pal, 19), 1.0f, 1.0f);
    func_005060D8(func_004A1A60(&D_002218B0__pal, 19), 1);
    func_005063C0(func_004A1A60(&D_002218B0__pal, 19), 0x80D0D0D0);
    func_00505F00(func_004A1A60(&D_002218B0__pal, 19), 3, 3);
    func_005062D0(func_004A1A60(&D_002218B0__pal, 19), func_0045E850(0x2F12));
    group = D_002218B0__pal;
    func_00506E68(group, func_004A1A60(&D_002218B0__pal, 19));

    func_004BA498();
    func_00506C08(15, D_002218B0__pal);
}
