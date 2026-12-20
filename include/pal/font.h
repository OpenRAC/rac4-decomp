#ifndef PAL_FONT_H
#define PAL_FONT_H

#include "common.h"

typedef struct {
    s16 x;
    s16 y;
} FontSize16;

typedef struct {
    u8 count0;
    u8 count1;
    u8 pad02[0x2E];
    u8 f30[0x10];
    u8 f40[0x10];
    FontSize16 f50[0x10];
    s32 f90[0x10];
    s32 fD0[0x10];
} FontData;

typedef struct {
    u32 first;
    u32 metrics;
} FontGlyph;

typedef struct {
    s16 glyph;
    s8 adjust;
    u8 last;
} FontKern;

extern s32 D_0021DE98;
extern u8 D_0021EE98;
extern FontData *D_0021DF10;
extern FontGlyph *D_0021DF14;
extern FontKern *D_0021DF18;
extern FontData *D_0021DF20[3];
extern FontGlyph *D_0021DF30[3];
extern FontKern *D_0021DF40[3];
extern s32 D_0021DF4C;
extern s32 *D_0021ED64;
extern s32 *D_0021ED68;
extern s32 D_003D7CC0[];
extern s32 D_003D7C00[];

void func_00454878(void);
void func_00454AB0(void);
void func_00454B68(s32 font);
s32 func_00454C38(f32 *width, f32 *height, s32 mode);
s32 func_00454E18(const u8 *text, s32 length, f32 scale);
s32 func_00454F98(const u8 *text, s32 length, f32 scale);

#endif
