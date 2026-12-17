#include "common.h"

typedef struct {
    s32 f0;
    s32 start;
    u8 pad8[8];
    s32 x10;
    s32 left;
    u8 pad18[8];
    s32 widths[11];
} Entry;

typedef struct {
    u8 pad0[0x22];
    s16 current;
    u8 pad24[0x390 - 0x24];
    s32 font;
} Header;

extern Header D_0023A740;
extern Entry D_0023AAD8[];
extern s32 D_001D3F40[];
s32 D_0021E450 = 0;

extern s32 func_004469E8(s32, s32 *, s32 *);
extern s32 func_L00_005AB248(s32);
extern void func_004E7990(s32, u64, s32);
extern s32 func_L00_005A8E28(s32 *, s32);
extern void func_00449E98(s32, s32, s32, s32, u64);
extern void func_004576A0(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00455E78(void *, s32, s32, s32, s64, f32, f32);
extern s32 func_00453C68(s32, s32, f32);

/* Draw a column background, shadow and centered text with an opacity ramp. */
void func_L00_005AADD0(s32 column, f32 opacity)
{
    s32 index;
    s32 offset;
    u8 buf[0x20];
    s32 text;
    s32 left;
    s32 inset;
    s32 width;
    s32 prefix;
    s32 height;

    if (!func_004469E8(column, &index, &offset)) {
        return;
    }
    text = func_L00_005AB248(D_0023AAD8[index].start + offset);
    if (!text) {
        return;
    }
    func_004E7990(0x47, 0x33001, 0);
    prefix = func_L00_005A8E28(D_0023AAD8[D_0023A740.current].widths, column);
    left = D_0023AAD8[D_0023A740.current].left + prefix;
    func_00449E98(left + 2, left + D_0023AAD8[D_0023A740.current].widths[column] - 2, 0, D_001D3F40[0], (s32)(opacity * 96.0f) << 24);
    height = D_001D3F40[0] + 2;
    inset = (s32)(D_001D3F40[0] * 0.03f);
    width = D_0023AAD8[D_0023A740.current].widths[column];
    func_004576A0(buf, left, left + width, inset + 2, height - inset, D_001D3F40[0] / 2 + 2, left + width / 2 + 1, D_0023A740.font, 3);
    func_00455E78(buf, func_00453C68(0, -0x80000000, opacity), text, -1, 0x80000000LL, 1.0f, 1.0f);
    func_004576A0(buf, left, left + D_0023AAD8[D_0023A740.current].widths[column], inset, D_001D3F40[0] - inset, D_001D3F40[0] / 2, left + D_0023AAD8[D_0023A740.current].widths[column] / 2, D_0023A740.font, 3);
    func_00455E78(buf, func_00453C68(D_0021E450 & 0xFFFFFF, D_0021E450, opacity), text, -1, 0x80000000LL, 1.0f, 1.0f);
}

