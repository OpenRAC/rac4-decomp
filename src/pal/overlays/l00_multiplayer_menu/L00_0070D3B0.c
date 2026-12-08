#include "common.h"

typedef struct {
    s32 f00;
    s32 f04;
    u8 text[0x50];
    char name[0x10];
} ChatLine;

typedef struct {
    u8 pad00[4];
    s32 f04;
    s32 f08;
    char name[0xF];
    u8 text[1];
} ChatMessage;

extern char *func_0011AFC8(char *, const char *, u32);
extern void *func_0011A518(void *, s32, u32);
extern void func_00454B68(s32);
extern s32 func_00454F98(char *, s32, f32);
extern s32 func_L00_007697C0(s32);

extern s32 D_0021DF4C;
extern f32 D_002204A4;
/* Weak: src/game/00501B28.c defines D_00220AE0 in main; the weak definitions keep the retail gp-relative loads. */
u8 D_00220AE0 __attribute__((weak)) = 0;
/* The strong definition is in L00_00713CB0.c. */
s32 D_00220AE4 __attribute__((weak)) = 0;
extern ChatLine D_003F2358[];

// Word-wraps the message text into the ring of chat lines, one line per entry.
s32 func_L00_0070D3B0(void *arg0, ChatMessage *msg)
{
    u8 *src = msg->text;
    u8 *dst;
    u8 *breakSrc = NULL;
    u8 *breakDst = NULL;
    s32 savedFont;
    s32 maxWidth;
    s32 len;
    s32 wide;
    s32 full;
    s32 width;

    func_0011AFC8(D_003F2358[D_00220AE4].name, msg->name, 0xE);
    savedFont = D_0021DF4C;
    func_00454B68(0);
    maxWidth = D_002204A4 * 0.33f;
    dst = D_003F2358[D_00220AE4].text;

    while (*src != 0) {
        wide = 0;
        *dst = *src;
        len = dst - D_003F2358[D_00220AE4].text + 1;
        full = 0;
        if (len < 0x4F) {
            if (*src & 0x80) {
                src++;
                dst++;
                wide = 1;
                *dst = *src;
                len = dst - D_003F2358[D_00220AE4].text + 1;
            }
        } else if (*src & 0x80) {
            full = 1;
            wide = 1;
        }
        if (*dst == ' ' && !wide) {
            breakSrc = src;
            breakDst = dst;
            len--;
        }
        width = func_00454F98((char *)D_003F2358[D_00220AE4].text, len, 1.0f);
        if (len == 0x50 || width >= maxWidth || full) {
            if (breakSrc != NULL) {
                src = breakSrc + 1;
                breakSrc = NULL;
            } else if (wide) {
                breakDst = dst - 1;
                src--;
            } else {
                breakDst = dst;
            }
            *breakDst = 0;
            D_003F2358[D_00220AE4].f00 = msg->f04;
            D_003F2358[D_00220AE4].f04 = msg->f08;
            D_00220AE4++;
            if (D_00220AE4 == 0x40) {
                D_00220AE4 = 0;
                D_00220AE0 = 1;
            }
            func_0011A518(D_003F2358[D_00220AE4].name, 0, 0xF);
            dst = D_003F2358[D_00220AE4].text;
        } else {
            src++;
            dst++;
        }
    }

    if (dst != D_003F2358[D_00220AE4].text) {
        *dst = 0;
        D_003F2358[D_00220AE4].f00 = msg->f04;
        D_003F2358[D_00220AE4].f04 = msg->f08;
        D_00220AE4++;
        if (D_00220AE4 == 0x40) {
            D_00220AE4 = 0;
            D_00220AE0 = 1;
        }
    }

    func_00454B68(savedFont);
    func_L00_007697C0(0xC4);
    return 2;
}
