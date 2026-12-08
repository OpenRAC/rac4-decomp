/* cflags: @divpad -ffast-math */
#include "common.h"

typedef struct {
    u8 f0;
    u8 pad1[0xF];
    s32 f10;
    s32 f14;
    void (*f18)(s32);
    u8 f1C;
    u8 pad1D[0x13];
    u8 f30;
    u8 pad31[0x1CF];
} Type1;

typedef struct {
    f32 x;
    f32 y;
} Type2;

extern Type1 D_00307174[];
extern Type1 D_00307320[];
extern s32 *D_0021DE2C;
extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern Type2 D_003D1428[];
extern f32 D_003D1450[];
s32 D_0021F6F0__pal = 0;

extern void func_00497438(s32 i, s32 a, s32 b);
extern s32 func_004E21D8(u32 index, s32 param_a, s32 param_b);
extern s32 func_004E17B8(void);
extern s32 func_00505B20(void);
extern s32 func_00505AD8(s32 a);
extern s32 func_00505238(s32 handle, u32 value);
extern void func_0049E618(s32 arg0);
extern const char *func_0045E850(s32 id);
extern void func_0049E6B8(s32 arg0, s32 arg1);
extern s32 func_00497810(u32 index);
extern s32 func_005058E0(u32 id, f32 a, f32 b);
extern s32 func_005059D8(u32 id, f32 amount);
extern s32 func_00504740(s32 handle, float *a, float *b);
extern s32 func_005065F8(u32 id, s32 mask, s32 enabled);
extern s32 func_00504840(u32 a0, f32 a1, f32 a2, f32 a3, f32 a4);
extern s32 func_00504238(s32 handle, f32 a, f32 b);
extern void func_0049D308(s32 arg0, s32 arg1, s32 arg2);
extern void func_0049D170(s32 param_a, s32 param_b, s32 source);
extern void func_0049D1E8(s32 mode, s32 index);
extern void func_0049C400(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void func_0049E5B0(s32 context, s32 row);
extern void func_0049C328(s32 arg0, s32 arg1, s32 arg2);
extern void func_0049C200(s32 kind, s32 index);
extern void func_0049E478(s32 arg0);

/* Opens a message box for a context: sets its text and buttons, sizes and places the box, then lays out its buttons. */
void func_0049F4C8(s32 context, const char *text, void (*callback)(s32), s32 buttons, s32 unused, s32 flag, s32 force, f32 timeout) {
    s32 j;
    Type1 *box;
    s32 base;
    s32 saved;
    s32 slot;
    s32 i;
    s32 n;
    f32 sizex;
    f32 sizey;
    f32 half;
    f32 gap;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 clamp;
    f32 w;
    f32 bw;
    f32 bwidth;
    f32 bx0;
    f32 by0;
    f32 bx1;
    f32 width;
    f32 total;
    Type2 *pos;

    if (context == 4) {
        box = D_00307174;
        for (i = 0; i < *D_0021DE2C; i++) {
            func_00497438(i, 3, 4);
        }
    } else {
        box = D_00307320 + context;
        func_00497438(context, 3, 4);
        if (D_0021EE54 == 0 && D_0021EE58 == 1) {
            func_00497438(context == 0, 3, 4);
        }
    }
    if (box->f0 == 0 || force != 0) {
        func_004E21D8(0xB, 0, 0);
        func_004E17B8();
        func_004E17B8();
        saved = func_00505B20();
        func_00505AD8(context);
        box->f18 = callback;
        box->f1C = 0;
        box->f0 = 1;
        func_00505238((context << 6) + 0x130004, (u32)text);
        func_0049E618(context);
        switch (buttons) {
        case 0:
            break;
        case 1:
            box->f1C = 1;
            break;
        case 2:
        case 6:
            func_0049E6B8(context, (s32)func_0045E850(0x102D));
            break;
        case 3:
            func_0049E6B8(context, (s32)func_0045E850(0x14F1));
            func_0049E6B8(context, (s32)func_0045E850(0x14F0));
            break;
        case 5:
            func_0049E6B8(context, (s32)func_0045E850(0x1398));
            func_0049E6B8(context, (s32)func_0045E850(0x3466));
            func_0049E6B8(context, (s32)func_0045E850(0x3641));
            break;
        case 7:
            func_0049E6B8(context, (s32)func_0045E850(0x14F0));
            func_0049E6B8(context, (s32)func_0045E850(0x14F1));
            break;
        }
        base = context << 6;
        slot = func_00497810(context);
        func_005058E0(base + 0x130004, D_003D1450[slot], 1.0f);
        switch (D_0021F6F0__pal) {
        case 1:
            func_005059D8(base + 0x130004, 0.048076924f);
            break;
        case 0:
        default:
            func_005059D8(base + 0x130004, 0.036057692f);
            break;
        }
        D_0021F6F0__pal = 0;
        func_00504740(base + 0x130004, &sizex, &sizey);
        if (sizex < 0.3f) {
            clamp = 0.3f;
        } else {
            clamp = sizex;
        }
        sizex = clamp + 0.01f;
        if (0.0f < timeout) {
            sizey = timeout;
            if (buttons == 6) {
                func_005065F8(base + 0x130004, 0, 0);
            } else {
                func_005065F8(base + 0x130004, 1, 0);
            }
        } else {
            if (0.15f < sizey) {
                clamp = sizey;
            } else {
                clamp = 0.15f;
            }
            sizey = clamp;
            if (buttons == 6) {
                func_005065F8(base + 0x130004, 0, 1);
            } else {
                func_005065F8(base + 0x130004, 1, 1);
            }
        }
        half = 0.5f;
        pos = &D_003D1428[func_00497810(context)];
        gap = 0.0133333f;
        top = pos->y - sizey * half;
        top = top < 0.1f ? 0.1f : top;
        bottom = top + sizey;
        left = pos->x - sizex * half;
        right = pos->x + sizex * half;
        func_00504840(base + 0x130004, left, top, right, bottom);
        n = box->f10;
        if (n != 0) {
            if (buttons == 5) {
                width = right - left;
                y0 = bottom + gap;
                w = width - 0.01f;
                w = D_003D1450[slot] < w ? D_003D1450[slot] : w;
                box->f14 = 2;
                x0 = left;
                y1 = y0 + 0.05f;
                if (w + 0.01f < width) {
                    x0 = left + (width - (w + 0.01f)) * half;
                }
                x1 = x0 + w;
                for (i = n - 1; i >= 0; i--) {
                    func_00504840(base + 0x130005 + i * 2, x0, y0, x1, y1);
                    func_00504238(base + 0x130006 + i * 2, (x1 + x0) * 0.5f, (y1 + y0) * 0.5f);
                    y0 += gap + 0.05f;
                    y1 += gap + 0.05f;
                }
                bottom = y0 - gap;
            } else {
                total = (f32)(n - 1) * 0.01f;
                box->f14 = 0;
                bwidth = right - left;
                bx0 = left;
                by0 = bottom + gap + 0.03f;
                bw = (bwidth - total) / (f32)n;
                bw = bw < 0.2f ? bw : 0.2f;
                bottom = by0 + 0.05f;
                if (bw * (f32)n + total < bwidth) {
                    bx0 = left + (bwidth - (bw * (f32)n + total)) * half;
                }
                bx1 = bx0 + bw;
                for (j = 0; j < box->f10; j++) {
                    func_00504840(base + 0x130005 + j * 2, bx0, by0, bx1, bottom);
                    func_00504238(base + 0x130006 + j * 2, (bx1 + bx0) * half, (bottom + by0) * half);
                    bx0 += bw + 0.01f;
                    bx1 += bw + 0.01f;
                }
            }
        }
        left -= 0.01f;
        top -= gap;
        right += 0.01f;
        bottom += gap;
        func_00504840(base + 0x130003, left, top, right, bottom);
        func_0049D308(context, 1, base + 0x130002);
        func_0049D170(context, 1, base + 0x130003);
        func_0049D1E8(context, 1);
        if (box->f10 > 0) {
            func_0049C400(context, 3, base + 0x130002, base + 0x130003, 0);
            func_0049E5B0(context, box->f14);
            func_0049C328(context, 3, 1);
            func_0049C200(context, 3);
        }
        func_0049E478(context);
        func_00505AD8(saved);
    }
    box->f30 = flag;
}
