/* cflags: -Wuninitialized */
#include "common.h"

typedef struct {
    s32 phase;
    u8 pad04[0xC];
    s32 index;
    u8 pad14[0x60];
} MenuState;

typedef struct {
    s32 first;
    s32 second;
} Resource;

extern MenuState D_0030B7F8[];
extern Resource D_003D2340[];
extern s32 D_00221880;
extern s32 func_00505B20(void);
extern s32 func_004A1A60(s32 *group, s32 item);
extern s32 func_00505328(s32 handle, u32 color);

void func_004C3F68(void)
{
    u32 stateAddress = (u32)D_0030B7F8;
    u32 slot = (u32)func_00505B20();
    s32 handle;

    stateAddress -= 0u - slot * sizeof(MenuState);
    handle = func_004A1A60(&D_00221880, D_003D2340[((MenuState *)stateAddress)->index].first);
    func_00505328(handle, 0x80808080u);
}
