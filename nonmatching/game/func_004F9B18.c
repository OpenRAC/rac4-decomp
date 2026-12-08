/* SIZE ours 400 / disc 424. Dimension setup and the display state comparisons schedule differently. */
/* cflags: -mno-split-addresses */
/* venv/Scripts/python.exe -B tools/check_func.py --version us func_004F9B18 nonmatching/game/func_004F9B18.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x150];
    s16 width, height;
} Type1;

typedef struct {
    s32 f0, f4, oldWidth, oldHeight;
    f32 oldScaleX, oldScaleY;
    s32 width, height, logWidth, logHeight, widthBlocks;
    s32 screenWidth, screenHeight;
    s32 left, top, right, bottom;
    f32 scaleX, scaleY;
} Type2;

extern Type1 D_00206A40[];
extern Type2 D_00328A40[];
extern s32 D_001D3F40[], D_00221244, D_00221248;
extern void func_00448B40(s32, s32 *, s32 *, s32 *, s32 *);
extern void func_00448C10(s32, f32 *, f32 *);
extern void func_004F9CC0(void);
extern void func_004F9D38(void);
extern void func_004FAB80(void);
extern void func_004F8610(void);
extern void func_004FB210(void);

/* Refresh the display description and rebuild its packets when it changes. */
void func_004F9B18(void)
{
    Type2 *display = D_00328A40;
    s32 width = D_00206A40->width;
    s32 height = D_00206A40->height;
    s32 logHeight;

    display->width = width;
    display->height = height;
    display->logWidth = (width & (width - 1)) ?
        31 - plzcw_asm(width) : 30 - plzcw_asm(width);
    height = display->height;
    logHeight = (height & (height - 1)) ?
        31 - plzcw_asm(height) : 30 - plzcw_asm(height);
    display->widthBlocks = display->width >> 6;
    display->logHeight = logHeight;
    display->f0 = D_00221244;
    display->screenWidth = D_001D3F40[0];
    display->screenHeight = D_001D3F40[1];
    display->f4 = D_00221248;
    func_00448B40(display->f4, &display->left, &display->top, &display->right, &display->bottom);
    func_00448C10(display->f4, &display->scaleX, &display->scaleY);

    if (display->oldWidth != display->width || display->oldHeight != display->height ||
        display->oldScaleX != display->scaleX || display->oldScaleY != display->scaleY) {
        func_004F9CC0();
        func_004F9D38();
        func_004FAB80();
        func_004F8610();
        func_004FB210();
        display->oldWidth = display->width;
        display->oldHeight = display->height;
        display->oldScaleX = display->scaleX;
        display->oldScaleY = display->scaleY;
    }
}
