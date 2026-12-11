#include "common.h"

/* C adapted from rac3-decomp func_U_00385E40 */
typedef struct { s16 start, end, text[7]; } Type2;
typedef struct { u8 pad[0x74]; s32 time; u8 pad78[0x40]; u8 *subs; } Type1;
typedef struct { s32 w, h; } Type3;
extern Type1 D_0023BE00[];
extern u8 D_171D38[];
extern Type3 D_1D3F40[];
extern void func_L00_005C09D8(s32, s32, u64, u8 *, s32);
extern void func_L00_005C0BE0(s32, s32, u64, u8 *, s32);
extern void func_L00_005C0CF0(u16 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L00_005C0D38(u16 *, u64, u8 *, s32);
extern u32 func_0011AB04(u8 *);
extern void func_L00_005B23D8(s32, s32, s32, s32, s32, s32);

/* Draws the subtitle records active at the current time; a record without the '*' marker gets a panel. */
void func_L00_005B0670(void) {
    Type2 *end;
    Type2 *p;
    s32 idx;
    s32 ty;
    s32 t, s, e;

    if (!D_0023BE00[0].subs) return;
    idx = 0;
    if (D_171D38[0xBD] >= 2 && D_171D38[0xBD] < 6) idx = D_171D38[0xBD] - 1;

    end = (Type2 *)(D_0023BE00[0].subs + ((Type2 *)D_0023BE00[0].subs)->text[0]);
    p = (Type2 *)D_0023BE00[0].subs;
    ty = 0xD0;
    for (; p < end; p++) {
        s = p->start;
        t = D_0023BE00[0].time;
        if (t < s) continue;
        e = p->end;
        if (e < t) continue;
        if (!D_171D38[6] && D_0023BE00[0].subs[p->text[idx]] != '*') continue;
        if (D_0023BE00[0].subs[p->text[idx]] == '*') {
            s32 y = 0x40;
            s32 alpha = 0xB0000000;
            s32 now;
            if (D_0023BE00[0].subs[p->text[idx] + 1] != '*') y = D_1D3F40[0].h - 0xC8;
            else if (D_171D38[0xB3]) y = 0x18;
            now = D_0023BE00[0].time;
            if (p->end - now < 0x12)
                alpha = (s32)(p->end - (long)(now - 1)) << 27;
            else if (now - p->start < 0x12)
                alpha = (s32)(now - (long)(p->start - 1)) << 27;
            if ((D_0023BE00[0].subs + p->text[idx])[1] != '*') {
                func_L00_005C09D8(0x100, ty, alpha | 0xE0E0E0, (D_0023BE00[0].subs + p->text[idx]) + 1, -1);
                ty += 0x14;
            } else {
                func_L00_005C0BE0(0x20, y, alpha | 0xE0E0E0, (D_0023BE00[0].subs + p->text[idx]) + 2, -1);
            }
        } else {
            u16 win[16];
            s32 fade = 0x80;
            s32 color, hh, hw, w, n;
            s32 ext = D_1D3F40[0].h;
            n = D_171D38[0xB3] ? ext - 0x36 : ext - 0x64;
            if (e - t < 8) fade = (s32)(e - (long)(t - 1)) << 4;
            else if (t - s < 8) fade = (s32)(t - (long)(s - 1)) << 4;
            func_L00_005C0CF0(win, 0xC8, 0x1A4, 0x28, 0x1D8, 0x100, n, 0x12, 7);
            color = fade + (fade >> 1);
            color = color | (color << 8) | (color << 16) | (fade << 24);
            func_L00_005C0D38(win, color, D_0023BE00[0].subs + p->text[idx], -1);
            win[5] -= 4;
            hh = ((s16)win[7] >> 1) + 5;
            w = (s16)win[6] >> 1;
            hw = w + 10;
            if ((s16)win[5] + hh > D_1D3F40[0].h - 0x14)
                win[5] = D_1D3F40[0].h - (((s16)win[7] >> 1) + 0x19);
            win[9] &= ~4;
            if (func_0011AB04(D_0023BE00[0].subs + p->text[idx]) < 0x96) {
                func_L00_005B23D8((s16)win[5] - hh, (s16)win[5] + hh, 0x100 - hw, 0x100 + hw,
                              (fade >> 1) + (fade >> 2), 0x40404);
                func_L00_005C0D38(win, color, D_0023BE00[0].subs + p->text[idx], -1);
            }
            return;
        }
    }
}
