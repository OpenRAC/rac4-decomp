#include "common.h"
#include "pal/dialog_71d890.h"
extern s32 func_L00_00719EE8(void);
extern s32 func_L00_00719A28(void *, s32, s32, s32, PalDialogPredicate, s32, f32, s32);

typedef struct PalMenuRequestText {
    char text[0x40];
    char detail[0x20];
    s32 f60;
    s32 kind;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} PalMenuRequestText;

typedef struct PalPlayerSlot {
    s32 f0;
    u8 pad4[0x28];
} PalPlayerSlot;

struct Session { char pad[0x60]; u8 *f60; };

extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern const char *func_0045E038(s32);
extern s32 func_L00_00777520(u8 *st, PalMenuRequestText *info, s32 *out);
extern int func_L00_007777A8(void *, int, char *, int);
extern void func_L00_0070E978(s32 arg0);
extern struct Context *D_00220D14;
extern struct Session *D_002233A4;
extern PalPlayerSlot D_003B1738[];
extern s8 D_004B78D0[];
extern char D_00220BB0[];
extern u8 D_00220A20;
extern u8 D_00220A30;
extern s32 D_00220A34;
/* Keep the retail gp-relative loads. The strong definitions are in L00_007130A8.c. */
s32 D_00220B0C __attribute__((weak)) = 0;
s32 D_00220B18 __attribute__((weak)) = 0;
s32 D_00220B1C __attribute__((weak)) = 0;
s32 D_00220B20 __attribute__((weak)) = 0;
s32 D_00220B24 __attribute__((weak)) = 0;

static inline u8 swap_00220AD0(u8 value)
{
    u8 old = D_00220A20;
    D_00220A20 = value;
    return old;
}

/* Sends the request and follow-up of func_L00_007130A8, then calls func_L00_0070E978 for each player slot 1-4 whose id is not -1. */
s32 func_L00_0070E9C8(void)
{
    PalMenuRequestText info;
    u8 *flags = D_002233A4->f60;
    struct Context *ctx = D_00220D14;
    s32 result = 1;
    s32 done;
    u8 saved;
    const char *title;
    const char *detail;
    s32 i;

    info.kind = 8;
    info.f60 = 0x14;
    info.detail[0] = 0;
    func_0011D920((s8 *)info.text, D_004B78D0, D_003B1738[0].f0, D_00220B0C);
    saved = swap_00220AD0(0);
    do {
        done = func_L00_00777520(flags, &info, &D_00220B1C);
        if (done != 0)
            break;
        if (D_00220B1C != -1) {
            done = 1;
        } else {
            title = func_0045E038(0x2ED6);
            detail = func_0045E038(0x33FA);
            if (func_L00_00719A28(ctx, (s32)title, (s32)detail, 0x18, func_L00_00719EE8, 0, 0.6f, 0) == 0x10) {
                done = 1;
                result = 0;
            }
        }
    } while (done == 0);
    if (result) {
        flags[0x168] = 0;
        D_00220A30 = 0;
        D_00220A34 = 0;
        do {
            done = func_L00_007777A8(flags, D_00220B1C, D_00220BB0, 1);
            if (done != 0)
                break;
            title = func_0045E038(0x2ED6);
            detail = func_0045E038(0x33FB);
            if (func_L00_00719A28(ctx, (s32)title, (s32)detail, 0x18, func_L00_00719EE8, 0, 0.6f, 0) == 0x10) {
                done = 1;
                result = 0;
            }
        } while (done == 0);
        if (result) {
            D_00220B20 = D_00220B1C;
            D_00220B24 = -1;
            D_00220B18 = 1;
            for (i = 1; i < 5; i++) {
                if (D_003B1738[i].f0 != -1) {
                    func_L00_0070E978(D_003B1738[i].f0);
                }
            }
        }
    }
    D_00220A20 = saved;
    return result;
}
