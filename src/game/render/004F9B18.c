#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 fields[0x150];
    s16 width;
    s16 height;
} Display;
extern Display display_settings;

typedef struct {
    s32 f0, f4, oldWidth, oldHeight;
    f32 oldScaleX, oldScaleY;
    s32 width, height, logWidth, logHeight, widthBlocks;
    s32 screenWidth, screenHeight;
    s32 left, top, right, bottom;
    f32 scaleX, scaleY;
} DisplayState;

extern DisplayState D_00328A40;
extern s32 screen_info[], D_00221244, D_00221248;
extern void viewport_get_rect(s32, s32 *, s32 *, s32 *, s32 *);
extern void func_00448C10(s32, f32 *, f32 *);
extern void func_004F9CC0(void);
extern void func_004F9D38(void);
extern void func_004FAB80(void);
extern void func_004F8610(void);
extern void func_004FB210(void);

/* Refresh the display description and rebuild its packets when it changes. */
void func_004F9B18(void)
{
    s32 width, height;
    s32 logWidth, logHeight;

    D_00328A40.width = display_settings.width;
    D_00328A40.height = display_settings.height;
    width = D_00328A40.width;
    logWidth = (width & (width - 1)) ?
        31 - plzcw_asm(width) : 30 - plzcw_asm(width);
    height = D_00328A40.height;
    D_00328A40.logWidth = logWidth;
    logHeight = (height & (height - 1)) ?
        31 - plzcw_asm(height) : 30 - plzcw_asm(height);
    D_00328A40.widthBlocks = D_00328A40.width >> 6;
    D_00328A40.logHeight = logHeight;
    D_00328A40.f0 = D_00221244;
    D_00328A40.screenWidth = screen_info[0];
    D_00328A40.screenHeight = screen_info[1];
    D_00328A40.f4 = D_00221248;
    viewport_get_rect(D_00328A40.f4, &D_00328A40.left, &D_00328A40.top, &D_00328A40.right, &D_00328A40.bottom);
    func_00448C10(D_00328A40.f4, &D_00328A40.scaleX, &D_00328A40.scaleY);

    if (D_00328A40.oldWidth != D_00328A40.width || D_00328A40.oldHeight != D_00328A40.height ||
        D_00328A40.oldScaleX != D_00328A40.scaleX || D_00328A40.oldScaleY != D_00328A40.scaleY) {
        func_004F9CC0();
        func_004F9D38();
        func_004FAB80();
        func_004F8610();
        func_004FB210();
        D_00328A40.oldWidth = D_00328A40.width;
        D_00328A40.oldHeight = D_00328A40.height;
        D_00328A40.oldScaleX = D_00328A40.scaleX;
        D_00328A40.oldScaleY = D_00328A40.scaleY;
    }
}
