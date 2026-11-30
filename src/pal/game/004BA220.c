/* cflags: -Wuninitialized */
#include "pal/menu_context.h"

extern void func_0049D398(s32 slot, s32 item, s32 group);
extern void func_004BA898(void);
extern void func_00499CE0(s32 resource);
extern void func_0049B0D8(s32 slot);
extern void func_005014B0(s32 *object);
extern void func_004BA450(void);

void func_004BA220(void)
{
    s32 slot = func_00505B20();
    MenuContext *context = menu_context(slot);

    func_0049D398(slot, 0, D_002218B0__pal);
    func_004BA898();
    if (context->resource != 0) {
        func_00499CE0(context->resource);
        context->resource = 0;
    }
    func_0049B0D8(slot);
}

void func_004BA2A0(void *object)
{
    MenuContext *context = menu_context(func_00505B20());

    switch (context->mode) {
    case 1:
        context->mode = 0;
        break;
    case 2:
        func_005014B0((s32 *)object);
        break;
    case 0:
        func_004BA450();
        break;
    }
}
