#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x8];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s16 f18;
    u8 pad1A[0x1C4 - 0x1A];
    s32 f1C4;
    s32 pad1C8;
    s32 f1CC;
    s32 f1D0;
} Type1;

typedef struct {
    u8 pad0[0x1A4];
    u32 f1A4;
} Type2;

typedef struct { int value; int flag; } Entry;
typedef struct { int pad[2]; Entry entries[10]; int index; int pad5c; int count; int pad64[2]; unsigned char disabled; } Queue;

s32 D_0021E26C[1] = {0};
s32 D_0021E270 = 0;
s32 D_0021E274 = 0;
s32 D_0021E38C = 0;
f32 D_0021E398 = 1.0f;
extern Type1 D_001719C8;
extern u8 D_00171E6B[];
extern Type2 *D_0021DE54;
extern s32 D_0021DD08;
extern s32 D_0021DB58;
extern char D_00222240[];
extern char D_0021E390[];
extern Queue D_0023A900;

extern void func_00454B68(s32);
extern const char *func_0045E850(s32);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void text_window_init(void *, int, int, int, int, int, int, int, int);
extern void func_00456690(void *, s64, s32, s32, s64, f32, f32);
extern int func_0045C850(Queue *q, int value);
extern int popup_queue_show_next(char *p);

static inline void func_00438C68_stop(void)
{
    D_001719C8.f10 = 0;
    if (D_001719C8.f1CC < 0) {
        D_001719C8.f1D0 = 0;
        D_001719C8.f1CC = 7;
    }
}

static inline void func_00438C68_next(s32 state)
{
    D_0021E274 = 0;
    D_0021E270 = state;
}

/* Fades a banner in and out and steps a small state machine kept in D_0021E270. */
void func_00438C68(void)
{
    u8 buf[0x20];
    s32 color;

    if (D_0021E274 < 0x7D) {
        color = (D_0021E274 - 12) * 0xE0 / 50;
    } else {
        color = (0xEE - D_0021E274) * 0xE0 / 50;
    }
    if (color < 0) {
        color = 0;
    }
    D_0021E274++;
    if (color > 0xE0) {
        color = 0xE0;
    }
    color = 0x80000000 | (color << 16) | (color << 8) | color;
    func_00454B68(1);

    switch (D_0021E270) {
    case 0:
        D_0021E26C[0] = 1;
        if (D_001719C8.f1C4 != 2 || D_001719C8.f1CC >= 0) {
            D_0021E270 = 1;
        }
        break;
    case 1:
    case 2:
    case 3:
        D_0021E26C[0] = 1;
        if (D_001719C8.f1C4 == 2 && D_001719C8.f1CC < 0) {
            if (D_001719C8.f8 != 2
                || (D_001719C8.f14 != 0 && D_001719C8.f18 < -1 && D_001719C8.fC < 400)) {
                if (D_001719C8.f8 != 2) {
                    D_0021E270 = 2;
                } else if (D_001719C8.f18 != -4) {
                    D_0021E270 = 3;
                }
                func_00438C68_stop();
            } else {
                func_00438C68_stop();
                func_00438C68_next(4);
            }
        }
        if (D_0021E274 >= 0x4C && (D_0021DE54->f1A4 & 0xFFFF0FFF)) {
            func_00438C68_stop();
            func_00438C68_next(4);
        }
        if (D_0021E270 == 2) {
            func_00454B68(0);
            libc_sprintf(D_00222240, D_0021E390, func_0045E850(0x19E), func_0045E850(0x24F));
            text_window_init(buf, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, 0x10, 3);
            func_00456690(buf, 0x80B0B0B0LL, (s32)D_00222240, -1, 0x80000000LL, 1.0f, 1.0f);
        } else if (D_0021E270 == 3) {
            func_00454B68(0);
            libc_sprintf(D_00222240, D_0021E390, func_0045E850(0x199), func_0045E850(0x24F));
            text_window_init(buf, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, 0x10, 3);
            func_00456690(buf, 0x80B0B0B0LL, (s32)D_00222240, -1, 0x80000000LL, 1.0f, 1.0f);
        }
        break;
    case 4:
        if (D_0021DD08 == 1) {
            D_0021E270 = 7;
            break;
        }
        D_0021E26C[0] = 1;
        func_00454B68(0);
        text_window_init(buf, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0x168, 0x10, 3);
        func_00456690(buf, color, (s32)func_0045E850(0x243), -1, 0x80000000LL, 1.0f, 1.0f);
        func_00454B68(2);
        text_window_init(buf, 0, 0x1E0, 0xC, 0x1F4, 0x100, 0xC8, 0x10, 3);
        func_00456690(buf, color, (s32)func_0045E850(0x245), -1, 0x80000000LL, D_0021E398, D_0021E398);
        func_00454B68(0);
        if (D_001719C8.f18 == -1 && (D_0021DE54->f1A4 & 0xFFFF0FFF)) {
            D_0021E38C = 1;
        }
        if (D_0021E274 >= 0xFB) {
            if (D_0021E38C != 0) {
                func_00438C68_next(8);
            } else {
                func_00438C68_next(6);
            }
        }
        break;
    case 6:
        D_0021E26C[0] = 1;
        func_00454B68(2);
        text_window_init(buf, 0, 0x1E0, 0x20, 0x1E0, 0x100, 0xC8, 0x15, 3);
        func_00456690(buf, color, (s32)func_0045E850(0x1B75), -1, 0x80000000LL, 1.0f, 1.0f);
        func_00454B68(0);
        if (D_001719C8.f18 == -1 && (D_0021DE54->f1A4 & 0xFFFF0FFF)) {
            func_00438C68_next(7);
            D_0021E26C[0] = 0;
            break;
        }
        if (D_0021E274 >= 0xFB) {
            if (D_001719C8.f18 == -1) {
                D_0021DB58 = 0;
            } else {
                D_0021DB58 = 0x80;
            }
            D_0023A900.pad[0] = 1;
            if (D_00171E6B[0]) {
                func_0045C850(&D_0023A900, 0x17);
            } else {
                func_0045C850(&D_0023A900, 0x18);
            }
            popup_queue_show_next((char *)&D_0023A900);
            func_00438C68_next(7);
            D_0021E26C[0] = 0;
        }
        break;
    case 7:
        func_00438C68_next(8);
        break;
    case 8:
        D_0021E26C[0] = 0;
        if (D_001719C8.f1C4 == 2 && D_001719C8.f1CC < 0) {
            D_001719C8.f1D0 = 0;
            D_001719C8.f1CC = 0x18;
        }
        break;
    }
}
