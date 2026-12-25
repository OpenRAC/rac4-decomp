#include "common.h"
#include "vu0.h"

#include "pal/display_00206AC0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0, f4, oldWidth, oldHeight;
    f32 oldScaleX, oldScaleY;
    s32 width, height, logWidth, logHeight, widthBlocks;
    s32 screenWidth, screenHeight;
    s32 left, top, right, bottom;
    f32 scaleX, scaleY;
} DisplayState;

extern DisplayState D_00328A40;
extern s32 screen_info[], D_00221344, D_00221348;
extern void viewport_get_rect(s32, s32 *, s32 *, s32 *, s32 *);
extern void func_00449250(s32, f32 *, f32 *);
extern void func_004FAD40(void);
extern void func_004FADB8(void);
extern void func_004FBC00(void);
extern void func_004F9690(void);
extern void func_004FC290(void);

/* Refresh the display description and rebuild its packets when it changes. */
void func_004FAB98(void)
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
    D_00328A40.f0 = D_00221344;
    D_00328A40.screenWidth = screen_info[0];
    D_00328A40.screenHeight = screen_info[1];
    D_00328A40.f4 = D_00221348;
    viewport_get_rect(D_00328A40.f4, &D_00328A40.left, &D_00328A40.top, &D_00328A40.right, &D_00328A40.bottom);
    func_00449250(D_00328A40.f4, &D_00328A40.scaleX, &D_00328A40.scaleY);

    if (D_00328A40.oldWidth != D_00328A40.width || D_00328A40.oldHeight != D_00328A40.height ||
        D_00328A40.oldScaleX != D_00328A40.scaleX || D_00328A40.oldScaleY != D_00328A40.scaleY) {
        func_004FAD40();
        func_004FADB8();
        func_004FBC00();
        func_004F9690();
        func_004FC290();
        D_00328A40.oldWidth = D_00328A40.width;
        D_00328A40.oldHeight = D_00328A40.height;
        D_00328A40.oldScaleX = D_00328A40.scaleX;
        D_00328A40.oldScaleY = D_00328A40.scaleY;
    }
}
