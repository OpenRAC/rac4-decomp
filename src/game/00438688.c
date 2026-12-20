/* Adapted from VP's public PAL src/pal/game/00438C68.c at 6b1ce1f0; US references verified separately. */
#include "common.h"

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

s32 D_0021E1EC[1] = {0};
s32 D_0021E1F0 = 0;
s32 D_0021E1F4 = 0;
s32 D_0021E30C = 0;
f32 D_0021E318 = 1.0f;
extern Type1 D_00171948;
extern u8 D_00171DEB[];
extern Type2 *D_0021DDCC;
extern s32 D_0021DAD8;
extern char D_00222140[];
extern char D_0021E310[];
extern Queue D_0023A800;

extern void func_00454350(s32);
extern const char *func_0045E038(s32);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern void func_004576A0(void *, int, int, int, int, int, int, int, int);
extern void func_00455E78(void *, s64, s32, s32, s64, f32, f32);
extern int func_0045C850(Queue *q, int value);
extern int func_0045C990(char *p);

static inline void func_00438688_stop(void)
{
    D_00171948.f10 = 0;
    if (D_00171948.f1CC < 0) {
        D_00171948.f1D0 = 0;
        D_00171948.f1CC = 7;
    }
}

static inline void func_00438688_next(s32 state)
{
    D_0021E1F4 = 0;
    D_0021E1F0 = state;
}

/* Fades a banner in and out and steps a small state machine kept in D_0021E1F0. */
void func_00438688(void)
{
    u8 buf[0x20];
    s32 v;

    if (D_0021E1F4 < 0x96) {
        v = (D_0021E1F4 - 15) * 0xE0 / 60;
    } else {
        v = (0x11D - D_0021E1F4) * 0xE0 / 60;
    }
    if (v < 0) {
        v = 0;
    }
    D_0021E1F4++;
    if (v > 0xE0) {
        v = 0xE0;
    }
    v = 0x80000000 | (v << 16) | (v << 8) | v;
    func_00454350(1);

    switch (D_0021E1F0) {
    case 0:
        D_0021E1EC[0] = 1;
        if (D_00171948.f1C4 != 2 || D_00171948.f1CC >= 0) {
            D_0021E1F0 = 1;
        }
        break;
    case 1:
    case 2:
    case 3:
        D_0021E1EC[0] = 1;
        if (D_00171948.f1C4 == 2 && D_00171948.f1CC < 0) {
            if (D_00171948.f8 != 2
                || (D_00171948.f14 != 0 && D_00171948.f18 < -1 && D_00171948.fC < 400)) {
                if (D_00171948.f8 != 2) {
                    D_0021E1F0 = 2;
                } else if (D_00171948.f18 != -4) {
                    D_0021E1F0 = 3;
                }
                func_00438688_stop();
            } else {
                func_00438688_stop();
                func_00438688_next(4);
            }
        }
        if (D_0021E1F4 >= 0x5B && (D_0021DDCC->f1A4 & 0xFFFF0FFF)) {
            func_00438688_stop();
            func_00438688_next(4);
        }
        if (D_0021E1F0 == 2) {
            func_00454350(0);
            func_0011D920(D_00222140, D_0021E310, func_0045E038(0x19D), func_0045E038(0x24F));
            func_004576A0(buf, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, 0x10, 3);
            func_00455E78(buf, 0x80B0B0B0LL, (s32)D_00222140, -1, 0x80000000LL, 1.0f, 1.0f);
        } else if (D_0021E1F0 == 3) {
            func_00454350(0);
            func_0011D920(D_00222140, D_0021E310, func_0045E038(0x198), func_0045E038(0x24F));
            func_004576A0(buf, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, 0x10, 3);
            func_00455E78(buf, 0x80B0B0B0LL, (s32)D_00222140, -1, 0x80000000LL, 1.0f, 1.0f);
        }
        break;
    case 4:
        D_0021E1EC[0] = 1;
        func_00454350(0);
        func_004576A0(buf, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0x168, 0x10, 3);
        func_00455E78(buf, v, (s32)func_0045E038(0x242), -1, 0x80000000LL, 1.0f, 1.0f);
        func_00454350(2);
        func_004576A0(buf, 0, 0x1E0, 0xC, 0x1F4, 0x100, 0xC8, 0x10, 3);
        func_00455E78(buf, v, (s32)func_0045E038(0x1827), -1, 0x80000000LL, D_0021E318, D_0021E318);
        func_00454350(0);
        if (D_00171948.f18 == -1 && (D_0021DDCC->f1A4 & 0xFFFF0FFF)) {
            D_0021E30C = 1;
        }
        if (D_0021E1F4 >= 0x12D) {
            if (D_0021E30C != 0) {
                func_00438688_next(8);
            } else {
                func_00438688_next(6);
            }
        }
        break;
    case 6:
        D_0021E1EC[0] = 1;
        func_00454350(2);
        func_004576A0(buf, 0, 0x1E0, 0x20, 0x1E0, 0x100, 0xC8, 0x15, 3);
        func_00455E78(buf, v, (s32)func_0045E038(0x1B75), -1, 0x80000000LL, 1.0f, 1.0f);
        func_00454350(0);
        if (D_00171948.f18 == -1 && (D_0021DDCC->f1A4 & 0xFFFF0FFF)) {
            func_00438688_next(7);
            D_0021E1EC[0] = 0;
            break;
        }
        if (D_0021E1F4 >= 0x12D) {
            if (D_00171948.f18 == -1) {
                D_0021DAD8 = 0;
            } else {
                D_0021DAD8 = 0x80;
            }
            D_0023A800.pad[0] = 1;
            if (D_00171DEB[0]) {
                func_0045C850(&D_0023A800, 0x17);
            } else {
                func_0045C850(&D_0023A800, 0x18);
            }
            func_0045C990((char *)&D_0023A800);
            func_00438688_next(7);
            D_0021E1EC[0] = 0;
        }
        break;
    case 7:
        func_00438688_next(8);
        break;
    case 8:
        D_0021E1EC[0] = 0;
        if (D_00171948.f1C4 == 2 && D_00171948.f1CC < 0) {
            D_00171948.f1D0 = 0;
            D_00171948.f1CC = 0x18;
        }
        break;
    }
}
