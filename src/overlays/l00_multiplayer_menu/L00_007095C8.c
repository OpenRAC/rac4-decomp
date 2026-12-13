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
extern void func_00454350(s32);
extern s32 func_00454780(char *, s32, f32);
extern s32 func_L00_007647B0(s32);

extern s32 D_0021DEC4;
extern f32 D_002203EC;
/* Weak: src/game/00501B28.c defines D_00220A30 in main; the weak definitions keep the retail gp-relative loads. */
u8 D_00220A30 __attribute__((weak)) = 0;
/* The strong definition is in L00_00713CB0.c. */
s32 D_00220A34 __attribute__((weak)) = 0;
extern ChatLine D_003F2358[];

// Word-wraps the message text into the ring of chat lines, one line per entry.
s32 func_L00_007095C8(void *arg0, ChatMessage *msg)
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

    func_0011AFC8(D_003F2358[D_00220A34].name, msg->name, 0xE);
    savedFont = D_0021DEC4;
    func_00454350(0);
    maxWidth = D_002203EC * 0.33f;
    dst = D_003F2358[D_00220A34].text;

    while (*src != 0) {
        wide = 0;
        *dst = *src;
        len = dst - D_003F2358[D_00220A34].text + 1;
        full = 0;
        if (len < 0x4F) {
            if (*src & 0x80) {
                src++;
                dst++;
                wide = 1;
                *dst = *src;
                len = dst - D_003F2358[D_00220A34].text + 1;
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
        width = func_00454780((char *)D_003F2358[D_00220A34].text, len, 1.0f);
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
            D_003F2358[D_00220A34].f00 = msg->f04;
            D_003F2358[D_00220A34].f04 = msg->f08;
            D_00220A34++;
            if (D_00220A34 == 0x40) {
                D_00220A34 = 0;
                D_00220A30 = 1;
            }
            func_0011A518(D_003F2358[D_00220A34].name, 0, 0xF);
            dst = D_003F2358[D_00220A34].text;
        } else {
            src++;
            dst++;
        }
    }

    if (dst != D_003F2358[D_00220A34].text) {
        *dst = 0;
        D_003F2358[D_00220A34].f00 = msg->f04;
        D_003F2358[D_00220A34].f04 = msg->f08;
        D_00220A34++;
        if (D_00220A34 == 0x40) {
            D_00220A34 = 0;
            D_00220A30 = 1;
        }
    }

    func_00454350(savedFont);
    func_L00_007647B0(0xC4);
    return 2;
}
