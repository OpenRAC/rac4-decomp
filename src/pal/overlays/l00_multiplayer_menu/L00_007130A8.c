#include "common.h"
#include "pal/dialog_71d890.h"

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

struct Session { char pad[0x60]; u8 *f60; };

extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern const char *func_0045E850(s32);
extern s32 func_L00_0077C8F8(u8 *st, PalMenuRequestText *info, s32 *out);
extern int func_L00_0077CB80(void *, int, char *, int);
extern struct Context *D_00220DD4;
extern struct Session *D_002234A4;
extern s32 D_003B1738[];
extern s8 D_004B79D0[];
extern char D_00220C70[];
extern u8 D_00220AD0;
extern u8 D_00220AE0;
extern s32 D_00220AE4;
s32 D_00220BCC = 0;
s32 D_00220BD8 = 0;
s32 D_00220BDC = 0;
s32 D_00220BE0 = 0;
s32 D_00220BE4 = 0;

static inline u8 swap_00220AD0(u8 value)
{
    u8 old = D_00220AD0;
    D_00220AD0 = value;
    return old;
}

/* Sends a menu request built from D_003B1738, then a follow-up one, retrying each until it succeeds; a 0x10 dialog answer aborts with 0. */
s32 func_L00_007130A8(void)
{
    PalMenuRequestText info;
    u8 *flags = D_002234A4->f60;
    struct Context *ctx = D_00220DD4;
    s32 result = 1;
    s32 done;
    u8 saved;
    const char *title;
    const char *detail;

    info.kind = 8;
    info.f60 = 0x14;
    info.detail[0] = 0;
    func_0011D920((s8 *)info.text, D_004B79D0, D_003B1738[0], D_00220BCC);
    saved = swap_00220AD0(0);
    do {
        done = func_L00_0077C8F8(flags, &info, &D_00220BDC);
        if (done != 0)
            break;
        if (D_00220BDC != -1) {
            done = 1;
        } else {
            title = func_0045E850(0x2ED6);
            detail = func_0045E850(0x33FA);
            if (func_L00_0071D890(ctx, (s32)title, (s32)detail, 0x18, func_L00_0071DD50, 0, 0.6f, 0) == 0x10) {
                done = 1;
                result = 0;
            }
        }
    } while (done == 0);
    if (result) {
        flags[0x168] = 0;
        D_00220AE0 = 0;
        D_00220AE4 = 0;
        do {
            done = func_L00_0077CB80(flags, D_00220BDC, D_00220C70, 1);
            if (done != 0)
                break;
            title = func_0045E850(0x2ED6);
            detail = func_0045E850(0x3400);
            if (func_L00_0071D890(ctx, (s32)title, (s32)detail, 0x18, func_L00_0071DD50, 0, 0.6f, 0) == 0x10) {
                done = 1;
                result = 0;
            }
        } while (done == 0);
        if (result) {
            D_00220BE4 = -1;
            D_00220BE0 = D_00220BDC;
            D_00220BD8 = 1;
        }
    }
    D_00220AD0 = saved;
    return result;
}
