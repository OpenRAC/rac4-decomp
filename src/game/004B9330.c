#include "common.h"

typedef struct {
    s32 mode;
    s32 selection;
    s32 displayMode;
    s32 resource;
} MenuContext;

extern s32 D_002217B0;
extern s32 D_002217B8;
extern s32 func_00505B20(void);

static inline MenuContext *menu_context(s32 slot)
{
    return (MenuContext *)((u32)&D_002217B8 + ((u32)slot << 4));
}

extern void func_0049D398(s32 slot, s32 item, s32 group);
extern void func_004B99A8(void);
extern void func_00499CE0(s32 resource);
extern void func_0049B0D8(s32 slot);
extern void func_005014B0(s32 *object);
extern void func_004B9560(void);

void func_004B9330(void)
{
    s32 slot = func_00505B20();
    MenuContext *context = menu_context(slot);

    func_0049D398(slot, 0, D_002217B0);
    func_004B99A8();
    if (context->resource != 0) {
        func_00499CE0(context->resource);
        context->resource = 0;
    }
    func_0049B0D8(slot);
}

void func_004B93B0(void *object)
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
        func_004B9560();
        break;
    }
}
