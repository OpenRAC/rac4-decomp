#include "common.h"
#include "names/game.h"

extern s32 D_0021DEC8;
extern s32 D_0021DEDC;
extern s32 D_0021DEE0;
extern s32 D_0021DEE4;
extern s32 D_0021DEE8;
extern s32 D_0021DEF0;
extern s32 D_0021DEF4;
extern s32 D_0021DEF8;
extern s32 D_0021DF20;
extern s32 D_0021DF24;
extern s32 D_0021DF28;
extern s32 D_0021DF2C;
extern s32 D_00221F78;
extern s32 D_00221F7C;
extern s32 D_00221F80;
extern s32 D_00328F00[];
extern s32 D_001DFCF0[];
extern u8 D_0020E300[];
extern u8 D_0020E400[];
extern u8 D_0020F400[];

s32 vram_reserve(s32 *, s32);
void func_00126E20(s32);
void func_004F9F28(u8 **, s32 *);
void func_004FA398(u8 **, s32 *);
void func_004FA838(u8 **, s32 *);

// Sets four fixed addresses, takes three 0x40000-byte blocks from 0x378000,
// fills a 256-entry table and runs three setup routines on their buffers.
void func_004F9D38(void) {
    s32 base;
    u8 *p;
    s32 n;
    s32 i;
    s32 v;
    s32 w;

    v = 0x3F8000;
    D_0021DEDC = v;
    D_0021DEE0 = 0x3FC000;
    D_0021DF2C = 0x3FE000;
    D_0021DEF8 = 0x400000;
    v = 0x378000;
    base = v;
    D_0021DEE8 = vram_reserve(&base, 0x40000);
    base = v;
    D_0021DEF0 = vram_reserve(&base, 0x40000);
    D_0021DEF4 = vram_reserve(&base, 0x40000);
    for (i = 0; i < 0x100; i++) {
        w = (i & 0xE7) | ((i & 8) << 1) | ((i & 0x10) >> 1);
        if (w < 0x80) {
            D_00328F00[i] = 0;
        } else {
            D_00328F00[i] = (w - 0x7F) << 24;
        }
    }
    func_00126E20(0);
    p = D_0020E300;
    D_0021DEE4 = D_001DFCF0[1];
    n = 0;
    func_004F9F28(&p, &n);
    D_0021DF20 = p - D_0020E300;
    D_00221F78 = n;
    p = D_0020E400;
    n = 0;
    func_004FA398(&p, &n);
    D_0021DF24 = p - D_0020E400;
    D_00221F7C = n;
    p = D_0020F400;
    n = 0;
    func_004FA838(&p, &n);
    D_0021DEC8 |= 1;
    D_0021DF28 = p - D_0020F400;
    D_00221F80 = n;
}
